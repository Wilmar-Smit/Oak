#pragma once

#include "OpenGL/Pipeline/GL_Shader.hpp"
#include "OpenGL/Pipeline/UBO.hpp"
#include "OpenGL/Pipeline/VAO.hpp"
#include "OpenGL/Pipeline/VBO.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include <expected>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/types.h>
#include <memory>
#include <string>
namespace oak::GL {

/**
 * @brief strict formatting for data reuse across multiple VBO s
 * @todo add a builder pattern constructor class or factory class for pipelines that can can manage
 * creations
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

    void bind();

    static constexpr gl::GLenum toGLStage(Shader_Stage stage) {
        switch (stage) {
        case Shader_Stage::VERTEX:
            return gl::GL_VERTEX_SHADER;
        case Shader_Stage::FRAGMENT:
            return gl::GL_FRAGMENT_SHADER;
        }
        return gl::GL_NONE;
    }

    static constexpr gl::GLenum toGLTopology(const Draw_Topology& top) {
        switch (top) {
        case oak::Draw_Topology::TRIANGLE:
            return gl::GL_TRIANGLES;
        case oak::Draw_Topology::LINE:
            return gl::GL_LINES;
        case oak::Draw_Topology::POINT:
            return gl::GL_POINTS;
        default:
            return gl::GL_TRIANGLES;
        }
    }

    static constexpr gl::GLenum toGLCull(Cull_Mode cull) {
        switch (cull) {
        case oak::Cull_Mode::FRONT:
            return gl::GL_FRONT;
        case oak::Cull_Mode::BACK:
            return gl::GL_BACK;
        case oak::Cull_Mode::NONE:
        default:
            return gl::GL_NONE;
        }
    }

  private:
  protected:
    const Pipeline_dsc pipeline_dsc;
    const std::unique_ptr<VAO> vao;
    std::unique_ptr<GL_Shader> shader;
};
} // namespace oak::GL
