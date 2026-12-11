#pragma once

#include "Renderer/Pipeline_dsc.hpp"
#include <glbinding/gl/types.h>
#include <vector>

namespace oak {

class GL_Shader {
  public:
    explicit GL_Shader(const std::vector<Shader_dsc>& stages);
    ~GL_Shader();

    GL_Shader(const GL_Shader&) = delete;
    GL_Shader& operator=(const GL_Shader&) = delete;

    GL_Shader(GL_Shader&& other) noexcept;
    GL_Shader& operator=(GL_Shader&& other) noexcept;

    void bind() const;
    gl::GLuint getID() const { return programID; }

  private:
    gl::GLuint programID = 0;
};

} // namespace oak
