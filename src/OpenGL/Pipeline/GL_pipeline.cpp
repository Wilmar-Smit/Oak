#include "GL_pipeline.hpp"
#include "OpenGL/Pipeline/GL_Shader.hpp"
#include "OpenGL/Pipeline/VAO.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include <expected>
#include <glbinding/gl/functions.h>
#include <memory>
#include <stdexcept>

namespace oak::GL {

std::expected<std::unique_ptr<GL_Pipeline>, std::string>
GL_Pipeline::create_Pipeline(const Pipeline_dsc& dsc) {

    try {
        return std::make_unique<GL_Pipeline>(dsc);

    } catch (std::runtime_error err) {
        return std::unexpected(err.what());
    }
}

GL_Pipeline::GL_Pipeline(const Pipeline_dsc& dsc)
    : pipeline_dsc(dsc), vao(std::make_unique<VAO>(dsc.layout_dsc)) {

    auto shader_log = (GL_Shader::create_shader(dsc.vertex, dsc.fragement));
    if (!shader_log.has_value()) {
        throw std::runtime_error(shader_log.error());
    }

    this->shader = std::move(*shader_log);
}

void GL_Pipeline::draw(const std::unique_ptr<VBO>& vbo) {
    gl::GLsizei vertexCount = static_cast<gl::GLsizei>(vbo->getSizeBytes() / vao->getStride());
    if (vertexCount == 0) {
        return;
    }

    vbo->bind_uniform();

    this->vao->bindVBO(vbo->getID());

    gl::glDrawArrays(GL_Pipeline::toGLTopology(this->pipeline_dsc.draw_topology), 0, vertexCount);
}

void GL_Pipeline::bind() {
    if (this->pipeline_dsc.cull_mode == oak::Cull_Mode::NONE) {
        gl::glDisable(gl::GL_CULL_FACE);
    } else {
        gl::glEnable(gl::GL_CULL_FACE);
        gl::glCullFace(toGLCull(this->pipeline_dsc.cull_mode));
    }

    this->shader->bind();
    this->bind_uniform();

    this->vao->bind();
}

void GL_Pipeline::set_uniform(std::unique_ptr<UBO> ubo) {
    this->pipeline_uniforms = std::move(ubo);
}

void GL_Pipeline::bind_uniform() const {
    if (this->pipeline_uniforms)
        this->pipeline_uniforms->bind();
}
} // namespace oak::GL
