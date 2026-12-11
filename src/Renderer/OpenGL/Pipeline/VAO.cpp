#include "Renderer/OpenGL/Pipeline/VAO.hpp"
#include "Renderer/OpenGL/GL_renderer.hpp"
#include "Renderer/OpenGL/Pipeline/GL_pipeline.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include <glbinding/gl/boolean.h>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/functions.h>
#include <glbinding/gl/types.h>
namespace oak {

VAO::VAO(const std::vector<Layout_dsc>& dsc) {
    gl::glCreateVertexArrays(1, &ID);
    gl::GLuint location = 0;
    gl::GLuint offset = 0;

    for (const auto& attribute : dsc) {
        gl::glEnableVertexArrayAttrib(ID, location);

        gl::glVertexArrayAttribFormat(ID, location, attribute.components, attribute.type,
                                      gl::GL_FALSE, offset);
        gl::glVertexArrayAttribBinding(ID, location, 0);

        offset += attribute.components * GL_Renderer::sizeOfGLType(attribute.type);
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

} // namespace oak
