#include "VBO.hpp"
#include "Renderer/Renderer.hpp"
#include <glbinding/gl/bitfield.h>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/functions.h>

namespace oak {

VBO::VBO(Render_Id r_id, const void* data, size_t sizeBytes) : r_id(r_id), size_Bytes(sizeBytes) {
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
