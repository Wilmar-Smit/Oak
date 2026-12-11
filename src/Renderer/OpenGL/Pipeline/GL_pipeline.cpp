#include "GL_pipeline.hpp"
#include "Renderer/OpenGL/Pipeline/GL_Shader.hpp"
#include "Renderer/OpenGL/Pipeline/VAO.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include <glbinding/gl/functions.h>
#include <memory>

namespace oak {

GL_Pipeline::GL_Pipeline(const Pipeline_dsc& dsc)
    : pipeline_dsc(dsc), vao(std::make_unique<VAO>(dsc.layout_dsc)),
      shader(std::make_unique<GL_Shader>(dsc.shader_dsc)) {}

void GL_Pipeline::draw(const std::unique_ptr<VBO>& vbo) {
    gl::GLsizei vertexCount = static_cast<gl::GLsizei>(vbo->getSizeBytes() / vao->getStride());
    if (vertexCount == 0) {
        return;
    }

    this->shader->bind();
    this->vao->bind();
    this->vao->bindVBO(vbo->getID());

    gl::glDrawArrays(gl::GL_TRIANGLES, 0, vertexCount);
}
} // namespace oak
