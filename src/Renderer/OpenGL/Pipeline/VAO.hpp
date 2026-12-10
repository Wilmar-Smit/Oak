#pragma once
#include <glbinding/gl/types.h>
#include <vector>
namespace oak {

struct attr_dsc {
    gl::GLint components;
    gl::GLenum type;
};

class VAO {

  private:
    gl::GLuint ID;
    static constexpr int GL_FLOAT_SIZE = sizeof(gl::GLfloat);
    gl::GLuint offset = 0;
    gl::GLuint location = 0;

  public:
    VAO(std::vector<attr_dsc>& dsc);
    ~VAO();
};
} // namespace oak
