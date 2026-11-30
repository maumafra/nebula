#include "Renderer.h"
#include <cstdio>
#include <iostream>

namespace nebula {
    namespace graphics {

// TODO: one impl we may have to do, is stop clearing texture vectors,
// and make them with a fixed size. so the ifs would check on the profile
// to see how many textures we can have, and a count to how many textures 
// the batch has. this would be better than clearing them every batch

static const struct RendererProfile DEFAULT_PROFILE {
    10000,
    40000,
    60000,
    16,
    8,
    16
};

Renderer::Renderer() 
    : vertexCount(0), indexCount(0), vertices(nullptr), world(nullptr) {
}

Renderer::~Renderer() {
    delete[] vertices;
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
}

bool Renderer::init() {
    profile = DEFAULT_PROFILE;
    defaultNormalTex = new Texture(0.5f, 0.5f, 1.0f);

    vertices = new Vertex[profile.maxVertices];

    if (!setupBuffers()) {
        return false;
    }

    return true;
}

bool Renderer::setupBuffers() {
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, profile.maxVertices * sizeof(Vertex), nullptr, GL_STREAM_DRAW);

    std::vector<uint32_t> indices;
    indices.reserve(profile.maxIndices);

    uint32_t offset = 0;
    for (uint32_t i = 0; i < profile.maxQuads; i++) {
        indices.push_back(offset + 0);
        indices.push_back(offset + 1);
        indices.push_back(offset + 2);
        indices.push_back(offset + 2);
        indices.push_back(offset + 3);
        indices.push_back(offset + 0);
        offset += 4;
    }

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(uint32_t), indices.data(), GL_STATIC_DRAW);

    // Position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));

    // Color
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));

    // Texture Coord
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));

    // Texture Idx
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texIndex));

    // Is Text
    glEnableVertexAttribArray(4);
    glVertexAttribPointer(4, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, isText));

    // Rotation (in radians)
    glEnableVertexAttribArray(5);
    glVertexAttribPointer(5, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, rotation));

    for (int i = 0; i < profile.maxTextureSlots; i++) {
        glActiveTexture(GL_TEXTURE0 + i);
        glBindTexture(GL_TEXTURE_2D, 0);
    }
    glActiveTexture(GL_TEXTURE0);

    glBindVertexArray(0);
    return true;
}

bool Renderer::setupLightBuffers(Shader *lightShader) {
    lightSourcesUBO = new UBO(sizeof(LightSource) * profile.maxLights);
    lightSourcesUBO->bindBase(LightRenderTargetBindingPoints::LIGHTSOURCES);

    lightShader->bindUniformBlockToBidingPoint("LightSources", LightRenderTargetBindingPoints::LIGHTSOURCES);

    return true;
}

void Renderer::destroyLightBuffers() {
    if (lightSourcesUBO == nullptr) return;
    delete lightSourcesUBO;
}

void Renderer::setAmbientLight(float r, float g, float b) {
    ambientLight = glm::vec3(r, g, b);
}

void Renderer::begin(ecs::World* world, Camera* camera, Shader* shader, Font* defaultFont) {
    this->camera = camera;
    this->world = world;
    this->shader = shader;
    this->defaultFont = defaultFont;

    vertexCount = 0;
    indexCount = 0;
    
    //TODO: search/check if the textures and lightSources vectors should be cleared each frame.
    // i think that instead of populating them all again, we could try to reuse their elements.
    textures.clear();

    if (lightEnabled) {
        lightSources.clear();
        seekEligibleLights();
    }
}

void Renderer::end() {
    flush();
}

void Renderer::flush() {
    if (indexCount == 0) {
        return;
    }

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, profile.maxVertices * sizeof(Vertex), vertices, GL_STREAM_DRAW);

    shader->use();

    // bind textures
    for (int i = 0; i < textures.size(); i++) {
        glActiveTexture(GL_TEXTURE0 + i);
        textures[i]->bind();
    }
    glActiveTexture(GL_TEXTURE0);

    // texture uniforms
    for (uint32_t i = 0; i < textures.size(); i++) {
        shader->setInt("uTexture" + std::to_string(i), i);
    }

    // set shader
    shader->setMat4("uView", camera->getView());
    shader->setMat4("uProjection", camera->getProjection());

    // update light UBO
    if (lightEnabled) {
        // bind normals
        for (int i = 0; i < textures.size(); i++) {
            // offset it to the num of color texture slots
            int normalShaderIndex = i + profile.maxColorTextureSlots;
            glActiveTexture(GL_TEXTURE0 + normalShaderIndex);
            normals[i]->bind();
        }
        glActiveTexture(GL_TEXTURE0);
        // normals uniforms
        for (uint32_t i = 0; i < normals.size(); i++) {
            // offset it to the num of color texture slots
            int normalShaderIndex = i + profile.maxColorTextureSlots;
            shader->setInt("uTexture" + std::to_string(normalShaderIndex), normalShaderIndex);
        }

        shader->setFloat("uLightCount", static_cast<float>(lightSources.size()));
        shader->setVec3("uAmbientLight", ambientLight.r, ambientLight.g, ambientLight.b);

        lightSourcesUBO->bind();
        lightSourcesUBO->setData(sizeof(LightSource) * lightSources.size(), lightSources.data(), 0);
    }

    // draw
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);

    // reset this batch
    vertexCount = 0;
    indexCount = 0;
    textures.clear();
    normals.clear();
}

void Renderer::drawQuad(
    const glm::vec2 &position,
    const glm::vec2 &size,
    const glm::vec4 &color,
    float rotation,
    Texture *texture,
    bool isText,
    Texture *normal
) {
    if (indexCount >= profile.maxIndices) {
        flush();
    }

    float textureIndex = -1.0f;

    if (texture) {
        // check if texture is already in batch
        for (uint32_t i = 0; i < textures.size(); i++) {
            if (textures[i] == texture) {
                textureIndex = (float)i;
                break;
            }
        }

        uint32_t maxSlots = lightEnabled ? profile.maxColorTextureSlots : profile.maxTextureSlots;

        // if not, add it
        if (textureIndex == -1.0f) {
            if (textures.size() >= maxSlots) {
                flush();
            }
            textureIndex = (float)textures.size();
            textures.emplace_back(texture);

            if (lightEnabled) {
                // if there is a normal texture, we store it
                if (normal) {
                    normals.emplace_back(normal);
                } else {
                    normals.emplace_back(defaultNormalTex);
                }
            }
        }
    }

    // quad vertices
    glm::vec3 positions[4] = {
        { 0.0f,   0.0f,    0.0f },  // top-left
        { 1.0f,   0.0f,    0.0f },  // top-right  
        { 1.0f,   1.0f,    0.0f },  // bottom-right
        { 0.0f,   1.0f,    0.0f }   // bottom-left
    };

    glm::vec2 texCoords[4] = {
        { 0.0f, 0.0f },
        { 1.0f, 0.0f },
        { 1.0f, 1.0f },
        { 0.0f, 1.0f }
    };

    float radians = rotation;

    glm::mat4 transform = glm::mat4(1.0f);
    transform = glm::translate(transform, glm::vec3(position.x, position.y, 0.0f));
    if (rotation != 0) {
        radians = glm::radians(rotation);

        transform = glm::translate(transform, glm::vec3(size.x * 0.5f, size.y * 0.5f, 0.0f));
        transform = glm::rotate(transform, radians, glm::vec3(0.0f, 0.0f, 1.0f));
        transform = glm::translate(transform, glm::vec3(-size.x * 0.5f, -size.y * 0.5f, 0.0f));
    }
    transform = glm::scale(transform, glm::vec3(size.x, size.y, 1.0f));

    // add vertices to the batch
    for (int i = 0; i < 4; i++) {
        glm::vec4 transformedPos = transform * glm::vec4(positions[i], 1.0f);
        vertices[vertexCount].position = glm::vec3(transformedPos);
        vertices[vertexCount].color = color;
        vertices[vertexCount].texCoord = texCoords[i];
        vertices[vertexCount].texIndex = textureIndex;
        vertices[vertexCount].isText = isText ? 1.0f : 0.0f;
        vertices[vertexCount].rotation = radians;
        vertexCount++;
    }

    indexCount += 6;
}

void Renderer::drawText(const std::string& text, Font* font, const glm::vec2& position, const glm::vec4& color, const glm::vec2& scale, const float rotation) {
    if (!font) return;

    float x = position.x;
    float y = position.y;
    float capitalLetterHeight = font->getCharacter('N').size.y;

    for (const char& c : text) {
        const Character& ch = font->getCharacter(c);
        
        if (c == '\n') {
            x = position.x;
            y += font->getHeight() * scale.y;
            continue;
        }

        //float xpos = x + ch.bearing.x * scale.x;
        //float ypos = y - (ch.bearing.y) * scale.y;

        float w = ch.size.x * scale.x;
        float h = ch.size.y * scale.y;

        float xpos = x + ch.bearing.x * scale.x;
        float ypos = y + ((capitalLetterHeight - ch.bearing.y) * scale.y);

        // render glyph
        drawQuad(
            glm::vec2(xpos, ypos),
            glm::vec2(w, h),
            color,
            0, // rotation, use 0 because it is not working properly for text
            ch.texture,
            true
        );

        x += (ch.advance >> 6) * scale.x;
    }
}

void Renderer::drawEntity(ecs::EntityId entity) {
    if (!world->hasComponent<Position>(entity)) {
        return;
    }

    Position *pos = world->getComponent<Position>(entity);
    Scale *scale = world->getComponent<Scale>(entity);
    Color *color = world->getComponent<Color>(entity);
    Rotation *rotation = world->getComponent<Rotation>(entity);

    float scaleX = 1.0f, scaleY = 1.0f;

    if (scale) {
        scaleX = scale->x;
        scaleY = scale->y;
    }

    float r = 1.0f, g = 1.0f, b = 1.0f, a = 1.0f;

    if (color) {
        r = color->r;
        g = color->g;
        b = color->b;
        a = color->a;
    }

    float rotationValue = 0.0f;

    if (rotation) {
        rotationValue = rotation->value;
    }

    if (world->hasComponent<Sprite>(entity)) {
        Sprite *sprite = world->getComponent<Sprite>(entity);
        drawQuad(
            glm::vec2(pos->x, pos->y),
            glm::vec2(
                sprite->texture->width * scaleX,
                sprite->texture->height * scaleY
            ),
            glm::vec4(r, g, b, a),
            rotationValue,
            sprite->texture,
            false,
            sprite->normal
        );
    }
    if (world->hasComponent<Quad>(entity)) {
        Quad *quad = world->getComponent<Quad>(entity);
        drawQuad(
            glm::vec2(pos->x, pos->y),
            glm::vec2(
                quad->width * scaleX,
                quad->height * scaleY
            ),
            glm::vec4(r, g, b, a),
            rotationValue
        );
    }
    if (world->hasComponent<Text>(entity)) {
        Text *text = world->getComponent<Text>(entity);
        if (text->font == nullptr) {
            text->font = defaultFont;
        }
        drawText(
            text->value,
            text->font,
            glm::vec2(pos->x, pos->y),
            glm::vec4(r, g, b, a),
            glm::vec2(scaleX, scaleY),
            rotationValue
        );
    }
}

void Renderer::setRenderTarget(RenderTarget target) {
    switch (target) {
    case RenderTarget::DEFAULT:
        lightEnabled = false;
        return;
    case RenderTarget::LIGHT:
        lightEnabled = true;
        return;
    default:
        break;
    }
    
    //if (lightEnabled) {
    //    MAX_TEXTURE_COLOR_SLOTS = MAX_TEXTURE_SLOTS/2;
    //} else {
    //    MAX_TEXTURE_COLOR_SLOTS = MAX_TEXTURE_SLOTS;
    //}
}

// TODO: I think that i could send all light sources to the shader and verify those things there,
// however, that would lead to verifying all lightsources on each draw call, which could be worse
void Renderer::seekEligibleLights() {
    glm::vec2 camPos = camera->getPosition();
    camPos *= - 1; // camera coordinates needs to be inversed
    glm::vec2 extent = camera->getSize();
    // extent.x = width
    // extent.y = height

    for (auto entity : world->getEntitiesWith<Position, Light>()) {
        Position *ePos = world->getComponent<Position>(entity);
        Light *eLight = world->getComponent<Light>(entity);

        if (!eLight->enabled) continue;

        if (ePos->x + eLight->radius < camPos.x) continue;
        if (ePos->x - eLight->radius > camPos.x + extent.x) continue;

        if (ePos->y + eLight->radius < camPos.y) continue;
        if (ePos->y - eLight->radius > camPos.y + extent.y) continue;

        glm::vec4 color(1.0f);

        if (world->hasComponent<Color>(entity)) {
            Color *eColor = world->getComponent<Color>(entity);

            if (eColor->usage == ColorUsage::ALL || ColorUsage::LIGHT) {
                color = glm::vec4(eColor->r, eColor->g, eColor->b, eColor->a);
            }
        }

        LightSource lightSource{};
        lightSource.position = glm::vec3(ePos->x + eLight->x, ePos->y + eLight->y, eLight->height);
        lightSource.color = color;
        lightSource.intensity = eLight->intensity;
        lightSource.radius = eLight->radius;

        // std::cout << "[DEBUG] " << "e: " << entity << color.r << color.g << color.b << color.a << std::endl;
        // std::cout << "[DEBUG] " << "e: " << entity << lightSource.intensity << std::endl;

        lightSources.emplace_back(lightSource);
    }
}

} // graphics
} // nebula