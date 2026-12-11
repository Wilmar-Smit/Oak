#pragma once

#include "Renderer/OpenGL/Pipeline/GL_Shader.hpp"
#include "Renderer/OpenGL/Pipeline/VAO.hpp"
#include "Renderer/OpenGL/Pipeline/VBO.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include <glbinding/gl/enum.h>
#include <glbinding/gl/types.h>
#include <memory>
namespace oak {

/**
 * @brief strict formatting for data reuse across multiple VBOs.
 */
class GL_Pipeline {
  public:
    GL_Pipeline(const Pipeline_dsc& dsc);

    void draw(const std::unique_ptr<VBO>& vbo);

    static constexpr gl::GLuint sizeOfGLType(gl::GLenum type) {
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

  private:
  protected:
    const Pipeline_dsc pipeline_dsc;
    const std::unique_ptr<VAO> vao;
    const std::unique_ptr<GL_Shader> shader;
};
} // namespace oak
