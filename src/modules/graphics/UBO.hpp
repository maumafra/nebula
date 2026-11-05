#pragma once

#include <glad/glad.h>
#include <cstdint>
#include <cstring>

namespace nebula {

namespace graphics {

// Uniform Buffer Object
class UBO {
public:
    UBO(size_t bufferSize);
    ~UBO();

    void bind();
    void bindBase(uint32_t bindingPoint);
    void setData(size_t dataSize, void *data, size_t offset);

    uint32_t getId();
    void destroy();

private:
    uint32_t id{};

    size_t bufferSize;
    bool isCreated;
};

} // namespace graphics
} // namespace nebula
