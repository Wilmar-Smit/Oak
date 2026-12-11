#include "GL_renderer.hpp"
#include "Renderer/OpenGL/Pipeline/GL_pipeline.hpp"
#include "Renderer/OpenGL/Pipeline/VBO.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include "Renderer/Renderer.hpp"
#include <SDL3/SDL.h>
#include <glbinding/gl/bitfield.h>
#include <glbinding/gl/functions.h>
#include <glbinding/glbinding.h>
#include <iostream>
#include <memory>
#include <vector>
namespace oak {

GL_Renderer::GL_Renderer(SDL_Window* window) : window(window) {
    glbinding::initialize(SDL_GL_GetProcAddress);

    gl::glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
}

const Render_Id GL_Renderer::create_renderable(const Pipeline_Id& pipe, const void* data,
                                               size_t sizeBytes) {

    Render_Id r_id = {
        .pipeline_index = pipe.index,
        .buffer_index = buffers.size(),
    };
    buffers.push_back(std::make_unique<VBO>(r_id, data, sizeBytes));
    return r_id;
}

void GL_Renderer::update_renderable(const Render_Id& renderable, const void* data,
                                    size_t sizeBytes) {}

const Pipeline_Id GL_Renderer::create_pipeline(const Pipeline_dsc& dsc) {

    Pipeline_Id p_id = {.index = pipelines.size()};

    pipelines.push_back(std::make_unique<GL_Pipeline>(dsc));

    return p_id;
}

void GL_Renderer::render() {
    try {
        gl::glClear(gl::GL_COLOR_BUFFER_BIT | gl::GL_DEPTH_BUFFER_BIT);

        for (const auto& buffer : buffers) {
            auto& pipeline = pipelines[buffer->getRenderID().pipeline_index];
            pipeline->draw(buffer);
        }
    } catch (...) {
        std::cout << "Exception thrown" << std::endl;
    }
}
void GL_Renderer::submit_test() {
    Layout_dsc xy = {.components = 2};
    Layout_dsc rgb = {.components = 3};

    Shader_dsc vert = {.stage = Shader_Stage::VERTEX, .filepath = "assets/shader.vert.glsl"};
    Shader_dsc frag = {.stage = Shader_Stage::FRAGMENT, .filepath = "assets/shader.frag.glsl"};

    Pipeline_dsc dsc = {.layout_dsc = {xy, rgb}, .shader_dsc = {vert, frag}};
    auto pipe = create_pipeline(dsc);

    // Interleaved [x, y, r, g, b] for 3 vertices (CCW winding)
    std::vector<float> vertices = {
        // x,     y,     r,    g,    b
        -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, // Bottom-left (Red)
        0.5f,  -0.5f, 0.0f, 1.0f, 0.0f, // Bottom-right (Green)
        0.0f,  0.5f,  0.0f, 0.0f, 1.0f  // Top (Blue)
    };

    create_renderable(pipe, vertices.data(), vertices.size() * sizeof(float));
}

} // namespace oak
