#include "Renderer/OpenGL/Pipeline/VAO.hpp"
#include <glbinding/gl/boolean.h>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/functions.h>
#include <glbinding/gl/types.h>
namespace oak {

VAO::VAO(const std::vector<attr_dsc>& dsc) {
    gl::glCreateVertexArrays(1, &ID);
    gl::GLuint location = 0;
    gl::GLuint offset = 0;

    for (const auto& attribute : dsc) {
        gl::glEnableVertexArrayAttrib(ID, location);

        gl::glVertexArrayAttribFormat(ID, location, attribute.components, attribute.type,
                                      gl::GL_FALSE, offset);
        gl::glVertexArrayAttribBinding(ID, location, 0);

        offset += attribute.components * sizeOfGLType(attribute.type);
        ++location;
    }
    this->stride = static_cast<gl::GLsizei>(offset);
}

void VAO::bind() { gl::glBindVertexArray(ID); }

void VAO::bindVBO(gl::GLuint VBO_ID) {
    gl::glVertexArrayVertexBuffer(ID, 0, VBO_ID, 0, this->stride);
}

VAO::~VAO() {
    if (ID != 0) {
        gl::glDeleteVertexArrays(1, &ID);
    }
}

VAO::VAO(VAO&& other) noexcept : ID(other.ID), stride(other.stride) {
    other.ID = 0;
    other.stride = 0;
}

VAO& VAO::operator=(VAO&& other) noexcept {
    if (this != &other) {
        if (ID != 0) {
            gl::glDeleteVertexArrays(1, &ID);
        }
        ID = other.ID;
        stride = other.stride;
        other.ID = 0;
        other.stride = 0;
    }
    return *this;
}

constexpr gl::GLuint VAO::sizeOfGLType(gl::GLenum type) {
    switch (type) {
    case gl::GL_FLOAT:
        return sizeof(gl::GLfloat);
    case gl::GL_INT:
        return sizeof(gl::GLint);
    case gl::GL_UNSIGNED_INT:
        return sizeof(gl::GLuint);
    case gl::GL_SHORT:
        return sizeof(gl::GLshort);
    case gl::GL_UNSIGNED_SHORT:
        return sizeof(gl::GLushort);
    case gl::GL_BYTE:
        return sizeof(gl::GLbyte);
    case gl::GL_UNSIGNED_BYTE:
        return sizeof(gl::GLubyte);
    case gl::GL_DOUBLE:
        return sizeof(gl::GLdouble);
    default:
        return 0;
    }
}
} // namespace oak
