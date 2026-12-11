#pragma once
#include "Renderer/Pipeline_dsc.hpp"
#include <glbinding/gl/enum.h>
#include <glbinding/gl/types.h>
#include <vector>
namespace oak {

class VAO {

  private:
    gl::GLuint ID;
    static constexpr int GL_FLOAT_SIZE = sizeof(gl::GLfloat);

    std::vector<Layout_dsc> attributes;
    gl::GLsizei stride = 0;

  public:
    explicit VAO(const std::vector<Layout_dsc>& dsc);
    ~VAO();
    void bind();
    void bindVBO(gl::GLuint VBO_ID);
    gl::GLsizei getStride() const { return stride; };

    VAO(const VAO&) = delete;
    VAO& operator=(const VAO&) = delete;

    VAO(VAO&& other) noexcept;
    VAO& operator=(VAO&& other) noexcept;
};
} // namespace oak
