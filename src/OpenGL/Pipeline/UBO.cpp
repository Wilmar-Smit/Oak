#include "UBO.hpp"
#include <glbinding/gl/enum.h>
#include <glbinding/gl/functions.h>
namespace oak::GL {

UBO::UBO(const Render_Data& data, size_t bind_location)
    : size_Bytes(data.size_bytes), bind_location(bind_location) {
    this->UBO_ID = 0;
    gl::glCreateBuffers(1, &UBO_ID);
    gl::glNamedBufferData(UBO_ID, static_cast<gl::GLsizeiptr>(data.size_bytes), data.data.get(),
                          gl::GL_DYNAMIC_DRAW);
}

UBO::~UBO() { gl::glDeleteBuffers(1, &UBO_ID); }

void UBO::update(const Render_Data& data) {
    if (!data.data || data.size_bytes > this->size_Bytes) {
        return;
    }
    gl::glNamedBufferSubData(UBO_ID, 0, static_cast<gl::GLsizeiptr>(data.size_bytes),
                             data.data.get());
}

void UBO::bind() { gl::glBindBufferBase(gl::GL_UNIFORM_BUFFER, this->bind_location, this->UBO_ID); }
} // namespace oak::GL
