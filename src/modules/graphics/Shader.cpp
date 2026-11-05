#include "Shader.h"

namespace nebula {
    namespace graphics {

Shader::Shader(const char* vertexCode, const char* fragmentCode)
        : id(NULL) {

    unsigned int vertex {}, fragment {};
    int success {};
    char infoLog[512] {};

    vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vertexCode, NULL);
    glCompileShader(vertex);
    glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertex, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED" << infoLog << "\n";
    }

    fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fragmentCode, NULL);
    glCompileShader(fragment);
    glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragment, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED" << infoLog << "\n";
    }

    id = glCreateProgram();
    glAttachShader(id, vertex);
    glAttachShader(id, fragment);
    glLinkProgram(id);
    glGetShaderiv(id, GL_LINK_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(id, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINK_FAILED" << infoLog << "\n";
    }
    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

Shader::~Shader() {
    glDeleteProgram(id);
}

void Shader::use() {
    glUseProgram(id);
}

uint32_t Shader::getId() {
    return id;
}

uint32_t Shader::getUniformBlockIndex(const std::string &name) {
    GLuint result = glGetUniformBlockIndex(id, name.c_str());

    if (result == GL_INVALID_INDEX) {
        std::cerr << "ERROR::SHADER::PROGRAM::GET_UNIFORM_BLOCK_INDEX_FAILED." << std::endl;
    }

    return result;
}

void Shader::bindUniformBlockToBidingPoint(const std::string &name, const uint32_t bindingPoint) {
    const uint32_t blockIndex = getUniformBlockIndex(name);

    if (blockIndex == GL_INVALID_INDEX) {
        std::cerr << "ERROR::SHADER::PROGRAM::BIND_UNIFORM_BLOCK_FAILED." << std::endl;
    }

    glUniformBlockBinding(id, blockIndex, bindingPoint);
}

void Shader::setBool(const std::string &name, bool value) {
    glUniform1i(glGetUniformLocation(id, name.c_str()), value);
}

void Shader::setInt(const std::string &name, int value) {
    glUniform1i(glGetUniformLocation(id, name.c_str()), value);
}

void Shader::setUInt32(const std::string &name, uint32_t value) {
    glUniform1ui(glGetUniformLocation(id, name.c_str()), value);
}

void Shader::setFloat(const std::string &name, float value) {
    glUniform1f(glGetUniformLocation(id, name.c_str()), value);
}

void Shader::setVec2(const std::string &name, float x, float y) const { 
    glUniform2f(glGetUniformLocation(id, name.c_str()), x, y); 
}

void Shader::setVec3(const std::string &name, float x, float y, float z) const { 
    glUniform3f(glGetUniformLocation(id, name.c_str()), x, y, z); 
}

void Shader::setVec4(const std::string &name, float x, float y, float z, float w) const { 
    glUniform4f(glGetUniformLocation(id, name.c_str()), x, y, z, w); 
}

void Shader::setMat2(const std::string &name, const glm::mat2 &mat) const {
    glUniformMatrix2fv(glGetUniformLocation(id, name.c_str()), 1, GL_FALSE, &mat[0][0]);
}

void Shader::setMat3(const std::string &name, const glm::mat3 &mat) const {
    glUniformMatrix3fv(glGetUniformLocation(id, name.c_str()), 1, GL_FALSE, &mat[0][0]);
}

void Shader::setMat4(const std::string &name, const glm::mat4 &mat) const {
    glUniformMatrix4fv(glGetUniformLocation(id, name.c_str()), 1, GL_FALSE, &mat[0][0]);
}

void Shader::setUInt32Array(const std::string &name, const uint32_t* data, const int size) const {
    glUniform1uiv(glGetUniformLocation(id, name.c_str()), size, data);
}

} // graphics
} // nebula
