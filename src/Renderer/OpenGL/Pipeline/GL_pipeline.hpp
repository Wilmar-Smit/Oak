#pragma once

#include <glbinding/gl/enum.h>
#include <glbinding/gl/types.h>
namespace oak {

/**
 * @brief strict formatting for data reuse across multiple VBOs.
 */
class GL_Pipeline {
  public:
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
};
} // namespace oak
