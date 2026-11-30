#pragma once

#include <vector>
#include <array>
#include <iostream>

#include "../ecs/World.hpp"
#include "../ecs/Components.hpp"
#include "Camera.h"
#include "Shader.h"
#include "Texture.h"
#include "Font.hpp"
#include "UBO.hpp"

namespace nebula {
    namespace graphics {

struct Vertex {
    glm::vec3 position;
    glm::vec4 color;
    glm::vec2 texCoord;
    float texIndex;
    float isText;
    float rotation;
};

// alternating vec3 with float to ensure no space is wasted inside std140 layout
// float -> 1 scalar unit
// vec3 -> size of 4 scalar unit, which means that it lefts 1 scalar unit as waste
struct LightSource {
    glm::vec3 position;
    float radius;
    glm::vec3 color;
    float intensity;
};

struct RendererProfile {
    uint32_t maxQuads;
    uint32_t maxVertices;
    uint32_t maxIndices;
    uint32_t maxTextureSlots;
    uint32_t maxColorTextureSlots;
    uint32_t maxLights;
};

enum RenderTarget {
    DEFAULT,
    LIGHT
};

enum LightRenderTargetBindingPoints {
    LIGHTSOURCES = 0,
    UNKNOWN
};

//static const RendererProfile DEFAULT_PROFILE;

class Renderer {
public:
    Renderer();
    ~Renderer();

    bool init();
    void begin(ecs::World* world, Camera* camera, Shader* shader, Font* defaultFont);
    void end();
    void flush();

    void drawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color, float rotation, Texture* texture = nullptr, bool isText = false, Texture *normal = nullptr);

    void drawText(const std::string& text, Font* font, const glm::vec2& position, const glm::vec4& color, const glm::vec2& scale, const float rotation);

    void drawEntity(ecs::EntityId entity);

    void setRenderTarget(RenderTarget target);

    bool setupLightBuffers(Shader *lightShader);
    void destroyLightBuffers();
    void setAmbientLight(float r, float g, float b);

private:
    bool setupBuffers();

    void seekEligibleLights();

    RendererProfile profile{};

    GLuint vao;
    GLuint vbo;
    GLuint ebo;

    bool lightEnabled = false;
    UBO* lightSourcesUBO;
    std::vector<LightSource> lightSources;
    glm::vec3 ambientLight = glm::vec3(0.3);

    Vertex* vertices;
    uint32_t vertexCount;
    uint32_t indexCount;

    std::vector<Texture*> textures;
    std::vector<Texture*> normals;
    Texture *defaultNormalTex;

    Shader* shader;

    ecs::World* world; // TODO remove this to use ModuleRegistry

    Camera* camera;

    Font* defaultFont;
};
} // graphics
} // nebula
