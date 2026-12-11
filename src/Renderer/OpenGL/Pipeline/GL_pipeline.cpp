#include "GL_pipeline.hpp"
#include "Renderer/OpenGL/Pipeline/VAO.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include <algorithm>
#include <memory>

namespace oak {

GL_Pipeline::GL_Pipeline(const Pipeline_dsc& dsc)
    : pipeline_dsc(dsc), vao(std::make_unique<VAO>(dsc.layout_dsc)) {}

} // namespace oak
