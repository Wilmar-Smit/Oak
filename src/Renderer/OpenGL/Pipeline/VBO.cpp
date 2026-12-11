#include "VBO.hpp"
#include <glbinding/gl/bitfield.h>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/functions.h>
#include <vector>

namespace oak {

VBO::VBO(const void* data, gl::GLsizeiptr sizeBytes) {
    gl::glCreateBuffers(1, &ID);
    gl::glNamedBufferStorage(ID, sizeBytes, data, gl::BufferStorageMask::GL_NONE_BIT);
}

VBO::~VBO() {
    if (ID != 0) {
        gl::glDeleteBuffers(1, &ID);
    }
}

VBO::VBO(VBO&& other) noexcept : ID(other.ID) { other.ID = 0; }

VBO& VBO::operator=(VBO&& other) noexcept {
    if (this != &other) {
        if (ID != 0) {
            gl::glDeleteBuffers(1, &ID);
        }
        ID = other.ID;
        other.ID = 0;
    }
    return *this;
}
} // namespace oak
