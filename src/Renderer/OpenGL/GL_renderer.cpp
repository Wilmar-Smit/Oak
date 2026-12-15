#include "GL_renderer.hpp"
#include "Renderer/OpenGL/Pipeline/GL_pipeline.hpp"
#include "Renderer/OpenGL/Pipeline/VBO.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include "Renderer/Renderer.hpp"
#include <SDL3/SDL.h>
#include <cstddef>
#include <expected>
#include <glbinding/gl/bitfield.h>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/functions.h>
#include <glbinding/glbinding.h>
#include <iostream>
#include <memory>
#include <vector>
namespace oak {

GL_Renderer::GL_Renderer(SDL_Window* window) : window(window) {
    glbinding::initialize(SDL_GL_GetProcAddress);
    gl::glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
    gl::glFrontFace(gl::GLenum::GL_CCW);
}

std::expected<const Render_Id, std::string>
GL_Renderer::create_renderable(const Pipeline_Id& pipe, const void* data, size_t sizeBytes) {

    if (pipe.index >= buffers.size()) {
        return std::unexpected(std::format("Invalid pipeline index: {}", pipe.index));
    }

    auto& pipe_buffers = buffers[pipe.index];

    Render_Id r_id = {
        .pipeline_index = pipe.index,
        .buffer_index = pipe_buffers.size(),
    };

    pipe_buffers.push_back(std::make_unique<VBO>(r_id, data, sizeBytes));

    return r_id;
}

void GL_Renderer::update_renderable(const Render_Id& renderable, const void* data,
                                    size_t sizeBytes) {
    if (renderable.pipeline_index >= pipelines.size() ||
        renderable.buffer_index >= buffers[renderable.pipeline_index].size()) {
        return;
    }

    auto& vbo = buffers[renderable.pipeline_index][renderable.buffer_index];

    if (!vbo) {
        return;
    }

    vbo->update(data, sizeBytes);
}

std::expected<const Pipeline_Id, std::string>
GL_Renderer::create_pipeline(const Pipeline_dsc& dsc) {

    Pipeline_Id p_id = {.index = pipelines.size()};

    auto pipeline = GL_Pipeline::create_Pipeline(dsc);

    if (!pipeline) {
        return std::unexpected(pipeline.error());
    }

    pipelines.push_back(std::move(*pipeline));
    buffers.emplace_back();

    return p_id;
}

void GL_Renderer::render() {
    gl::glClear(gl::GL_COLOR_BUFFER_BIT | gl::GL_DEPTH_BUFFER_BIT);

    for (size_t pipe_idx = 0; pipe_idx < pipelines.size(); ++pipe_idx) {
        const auto& vbos = buffers[pipe_idx];
        const auto& pipeline = pipelines[pipe_idx];

        for (const auto& vbo : vbos) {
            pipeline->draw(vbo);
        }
    }

    SDL_GL_SwapWindow(window);
}
#include "Engine/data_packet/Data_Packet.hpp"

void GL_Renderer::submit_test() {
    Layout_dsc xy = {.components = 2};
    Layout_dsc rgb = {.components = 3};

    Shader_dsc vert = {.stage = Shader_Stage::VERTEX, .filepath = "shader.vert.glsl"};
    Shader_dsc frag = {.stage = Shader_Stage::FRAGMENT, .filepath = "shader.frag.glsl"};

    Pipeline_dsc dsc = {.layout_dsc = {xy, rgb},
                        .vertex = vert,
                        .fragement = frag,
                        .cull_mode = Cull_Mode::BACK,
                        .draw_topology = Draw_Topology::TRIANGLE};

    auto pipe = create_pipeline(dsc);

    if (!pipe) {
        std::cerr << "Pipe creation has failed " << pipe.error() << std::endl;
        return;
    }

    oak::Data_Packet<float> xy_packet(
        {
            -0.5f, -0.5f, // Bottom-left
            0.5f, -0.5f,  // Bottom-right
            0.0f, 0.5f    // Top
        },
        xy.components);

    oak::Data_Packet<float> rgb_packet(
        {
            1.0f, 0.0f, 0.0f, // Red
            0.0f, 1.0f, 0.0f, // Green
            0.0f, 0.0f, 1.0f  // Blue
        },
        rgb.components);

    auto render_data = oak::Data_Packet<float>::combine({&xy_packet, &rgb_packet});

    if (!render_data) {
        std::cerr << "Renderable creation has failed " << render_data.error();
        return;
    }

    auto renderable = create_renderable(*pipe, *render_data);

    if (!renderable) {
        std::cerr << "Renderable creation has failed " << renderable.error();
        return;
    }
}

} // namespace oak
