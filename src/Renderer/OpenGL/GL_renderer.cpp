#include "GL_renderer.hpp"
#include "Renderer/OpenGL/Pipeline/GL_pipeline.hpp"
#include "Renderer/OpenGL/Pipeline/VBO.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include "Renderer/Renderer.hpp"
#include <SDL3/SDL.h>
#include <glbinding/gl/functions.h>
#include <memory>
namespace oak {

GL_Renderer::GL_Renderer(SDL_Window* window) : window(window) {}

const Render_Id GL_Renderer::create_renderable(const Pipeline_Id& pipe, const void* data,
                                               size_t sizeBytes) {

    Render_Id r_id = {
        .pipeline_index = pipe.index,
        .buffer_index = buffers.size(),
    };
    buffers.push_back(std::make_unique<VBO>(data, sizeBytes));
    return r_id;
}

void GL_Renderer::update_renderable(const Render_Id& renderable, const void* data,
                                    size_t sizeBytes) {}

const Pipeline_Id GL_Renderer::create_pipeline(const Pipeline_dsc& dsc) {

    Pipeline_Id p_id = {.index = pipelines.size()};

    pipelines.push_back(std::make_unique<GL_Pipeline>(dsc));

    return p_id;

} // namespace oak

void GL_Renderer::draw() { SDL_GL_SwapWindow(window); }

} // namespace oak
