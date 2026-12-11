#pragma once

#include "Renderer/Pipeline_dsc.hpp"
#include <glbinding/gl/types.h>
#include <vector>

namespace oak {

/**
 * @brief a class to handle shaders
 *
 * @note migrate to requesting a specific vertex and fragment shader, due to using IO this needs to
 * be moved to using `std::expected` and  `exeptions` will be largely re-written for actual
 * usability
 *
 */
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
