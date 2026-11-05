#include "UBO.hpp"

namespace nebula {

namespace graphics {

UBO::UBO(size_t bufferSize) {
    glGenBuffers(1, &id);
    glBindBuffer(GL_UNIFORM_BUFFER, id);
    // creates a data store
    glBufferData(GL_UNIFORM_BUFFER, bufferSize, nullptr, GL_STREAM_DRAW);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

UBO::~UBO(){
    destroy();
}

// this is used before any buffer manipulation, as we set the target of the uniform buffer
// to our buffer
void UBO::bind() {
    glBindBuffer(GL_UNIFORM_BUFFER, id);
}

// this is used to set our uniform buffer to a specific biding point
void UBO::bindBase(uint32_t bindingPoint) {
    glBindBufferBase(GL_UNIFORM_BUFFER, bindingPoint, id);
}

// TODO: Later check persistent mapping, so the buffer does not need to be mapped/unmapped every
// update. The catch with persistent mapping is that we need to take care of synchronization ourselves.
void UBO::setData(size_t dataSize, void *data, size_t offset) {
    //GLvoid *pointer = glMapBuffer(GL_UNIFORM_BUFFER, GL_WRITE_ONLY);
    //memcpy(pointer, data, dataSize);
    //glUnmapBuffer(GL_UNIFORM_BUFFER);

    // updates a data store
    glBufferSubData(
        GL_UNIFORM_BUFFER,
        offset,
        dataSize,
        data
    );
}

void UBO::destroy() {
    glDeleteBuffers(1, &id);
}

uint32_t UBO::getId() {
    return id;
}



} // namespace graphics
} // namespace nebula
