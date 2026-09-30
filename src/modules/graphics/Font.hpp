#pragma once

#include "Texture.h"

#include <glm/glm.hpp>

#include <string>
#include <unordered_map>

namespace nebula {
    namespace graphics {

struct Character {
    Texture *texture;
    glm::ivec2 size;
    glm::ivec2 bearing;
    uint32_t advance;
};

class Font {
public:
    Font();
    Font(const std::string &path, uint32_t fontSize);
    Font(unsigned char* fontData, unsigned int fontDataSize, uint32_t fontSize);
    ~Font();

    bool load(const std::string &path, uint32_t fontSize);

    bool loadFromMemory(unsigned char* fontData, unsigned int fontDataSize, uint32_t fontSize);

    const Character &getCharacter(char c) const;

    uint32_t getHeight() const;

    uint32_t getWidth(std::string text);
private:
    std::unordered_map<char, Character> characters;
    uint32_t lineHeight;
};

} // graphics
} // nebula
