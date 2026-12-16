#include "VBO.hpp"
#include "OpenGL/Pipeline/UBO.hpp"
#include "Renderer/Renderer.hpp"
#include <glbinding/gl/bitfield.h>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/functions.h>
#include <memory>

namespace oak::GL {

VBO::VBO(std::shared_ptr<Render_Id> r_id, const void* data, size_t sizeBytes)
    : r_id(r_id), size_Bytes(sizeBytes) {
    gl::glCreateBuffers(1, &ID);
    gl::glNamedBufferStorage(ID, sizeBytes, data, gl::BufferStorageMask::GL_DYNAMIC_STORAGE_BIT);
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

void VBO::update(const void* data, size_t sizeBytes) {
    if (sizeBytes != this->size_Bytes) {
        if (this->ID != 0) {
            gl::glDeleteBuffers(1, &this->ID);
        }

        gl::glCreateBuffers(1, &this->ID);
        gl::glNamedBufferStorage(this->ID, sizeBytes, data,
                                 gl::BufferStorageMask::GL_DYNAMIC_STORAGE_BIT);

        this->size_Bytes = sizeBytes;
        return;
    }

    gl::glNamedBufferSubData(this->ID, 0, sizeBytes, data);
}

void VBO::set_uniform(std::unique_ptr<UBO> ubo) { this->buffer_uniform = std::move(ubo); }

void VBO::bind_uniform() const {
    if (this->buffer_uniform) {
        this->buffer_uniform->bind();
    }
}
} // namespace oak::GL
