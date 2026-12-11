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
} // namespace oak
