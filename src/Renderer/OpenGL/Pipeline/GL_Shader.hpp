#pragma once

#include "Renderer/Pipeline_dsc.hpp"
#include <expected>
#include <glbinding/gl/types.h>
#include <string>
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
    static std::expected<std::unique_ptr<GL_Shader>, std::string>
    create_shader(const Shader_dsc& vertex, const Shader_dsc& fragment);

    explicit GL_Shader(const Shader_dsc& vertex, const Shader_dsc& fragment);

    ~GL_Shader();

    GL_Shader(const GL_Shader&) = delete;
    GL_Shader& operator=(const GL_Shader&) = delete;

    GL_Shader(GL_Shader&& other) noexcept;
    GL_Shader& operator=(GL_Shader&& other) noexcept;

    void bind() const;
    gl::GLuint getID() const { return programID; }

  private:
    gl::GLuint programID = 0;

    std::expected<gl::GLuint, std::string> parse_shader(const Shader_dsc& shader_dsc);
    std::expected<std::string, std::string> read_asset(const std::filesystem::path& path);
};

} // namespace oak
