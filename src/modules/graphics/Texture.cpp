#include "Texture.h"

namespace nebula {
    namespace graphics {

Texture::Texture() : id(NULL) { }

Texture::Texture(const char* texturePath, TextureFilter filter) : id(NULL) {
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);	
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);

    int width {}, height {}, nrChannels {};
    unsigned char* data {};

    data::ImageFile* textImage = new data::ImageFile(texturePath);
    textImage->read(data, width, height, nrChannels);
    if (!data) {
        std::cout << "ERROR::TEXTURE::LOAD_TEXTURE " << texturePath << "\n";
    }

    this->width = width;
    this->height = height;

    GLenum internalFormat = GL_RGB;
    if (nrChannels == 4) {
        internalFormat = GL_RGBA;
    }

    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, internalFormat, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    delete textImage;
}

Texture::Texture(float r, float g, float b) : id(NULL) {
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);	
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    GLubyte colors[3] = {128, 128, 255};

    this->width = 1;
    this->height = 1;

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, colors);
    glGenerateMipmap(GL_TEXTURE_2D);
}

Texture::~Texture(){
}

int Texture::getId() {
    return id;
}

void Texture::bind() {
    glBindTexture(GL_TEXTURE_2D, id);
}
}// graphics
}// nebula
