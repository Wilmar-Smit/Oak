#pragma once
#include <glbinding/gl/enum.h>
#include <glbinding/gl/types.h>
#include <vector>
namespace oak {

/**
 * @brief Describes the formatting for a VAO
 */
struct attr_dsc {

    gl::GLint components;
    gl::GLenum type = gl::GLenum::GL_FLOAT;
};

class VAO {

  private:
    gl::GLuint ID;
    static constexpr int GL_FLOAT_SIZE = sizeof(gl::GLfloat);

    std::vector<attr_dsc> attributes;
    gl::GLsizei stride = 0;

    constexpr gl::GLuint sizeOfGLType(gl::GLenum type) {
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

  public:
    VAO(const std::vector<attr_dsc>& dsc);
    ~VAO();
    void bind();
    void bindVBO(gl::GLuint VBO_ID);

    VAO(const VAO&) = delete;
    VAO& operator=(const VAO&) = delete;

    VAO(VAO&& other) noexcept;
    VAO& operator=(VAO&& other) noexcept;
};
} // namespace oak
