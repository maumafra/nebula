#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>
#include <glm/glm.hpp>

#include "data/TextFile.h"

#include <string>
#include <iostream>
#include <cstdint>

namespace nebula {

namespace graphics {

class Shader {
public:
    Shader(const char* vertexPath, const char* fragmentPath);
    ~Shader();

    void use();
    uint32_t getId();

    uint32_t getUniformBlockIndex(const std::string &name);
    void bindUniformBlockToBidingPoint(const std::string &name, const uint32_t bindingPoint);
    
    void setBool(const std::string &name, bool value);
    void setInt(const std::string &name, int value);
    void setUInt32(const std::string &name, uint32_t value);
    void setFloat(const std::string &name, float value);
    void setVec2(const std::string &name, float x, float y) const;
    void setVec3(const std::string &name, float x, float y, float z) const;
    void setVec4(const std::string &name, float x, float y, float z, float w) const;
    void setMat2(const std::string &name, const glm::mat2 &mat) const;
    void setMat3(const std::string &name, const glm::mat3 &mat) const;
    void setMat4(const std::string &name, const glm::mat4 &mat) const;
    void setUInt32Array(const std::string &name, const uint32_t* data, const int size) const;
private:
    uint32_t id;
};
}
}

#endif