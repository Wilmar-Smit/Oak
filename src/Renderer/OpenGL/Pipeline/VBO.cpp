#include "VBO.hpp"
#include <glbinding/gl/enum.h>
#include <glbinding/gl/functions.h>
#include <vector>

namespace oak {

VBO::VBO(const std::vector<float>& data) {

    gl::glGenBuffers(1, &ID);
    gl::glBindBuffer(gl::GL_ARRAY_BUFFER, ID);
    gl::glBufferData(gl::GLenum::GL_ARRAY_BUFFER, data.size() * GL_FLOAT_SIZE, data.data(),
                     gl::GL_STATIC_DRAW);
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
