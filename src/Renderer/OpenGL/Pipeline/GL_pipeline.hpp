#pragma once

#include "Renderer/OpenGL/Pipeline/GL_Shader.hpp"
#include "Renderer/OpenGL/Pipeline/VAO.hpp"
#include "Renderer/OpenGL/Pipeline/VBO.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include <expected>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/types.h>
#include <memory>
#include <string>
namespace oak {

/**
 * @brief strict formatting for data reuse across multiple VBO s
 */
class GL_Pipeline {
  public:
    static std::expected<std::unique_ptr<GL_Pipeline>, std::string>
    create_Pipeline(const Pipeline_dsc& dsc);

    explicit GL_Pipeline(const Pipeline_dsc& dsc);

    /**
     * @brief draws the vbo object (could also just use the vbo ID)
     *
     * @note add methods for triangle, line, point, wireframe, triangle_wireframe etc
     */
    void draw(const std::unique_ptr<VBO>& vbo);

  private:
  protected:
    const Pipeline_dsc pipeline_dsc;
    const std::unique_ptr<VAO> vao;
    std::unique_ptr<GL_Shader> shader;
};
} // namespace oak
