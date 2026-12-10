#pragma once

#include "Renderer/OpenGL/Pipeline/VAO.hpp"
#include <glbinding/gl/boolean.h>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/functions.h>
namespace oak {

VAO::VAO(std::vector<attr_dsc>& dsc) {
    gl::glCreateVertexArrays(1, &ID);
    gl::GLuint location = 0;
    gl::GLuint offset = 0;

    for (auto attribute : dsc) {
        gl::glEnableVertexArrayAttrib(ID, location);

        gl::glVertexArrayAttribFormat(ID, location, attribute.components, attribute.type,
                                      gl::GL_FALSE, offset);
        gl::glVertexArrayAttribBinding(ID, location, 0);

        offset += attribute.components * sizeOfGLType(attribute.type);
        ++location;
    }
}

void VAO::bind() { gl::glBindVertexArray(ID); }
} // namespace oak
