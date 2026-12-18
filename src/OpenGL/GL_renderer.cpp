#include "GL_renderer.hpp"
#include "Engine/data_packet/Data_Packet.hpp"
#include "OpenGL/Pipeline/GL_pipeline.hpp"
#include "OpenGL/Pipeline/UBO.hpp"
#include "OpenGL/Pipeline/VBO.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include "Renderer/Renderer.hpp"
#include <SDL3/SDL.h>
#include <cstddef>
#include <expected>
#include <glbinding/gl/bitfield.h>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/functions.h>
#include <glbinding/glbinding.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <memory>
namespace oak::GL {

GL_Renderer::GL_Renderer(SDL_Window* window) : window(window) {
    glbinding::initialize(SDL_GL_GetProcAddress);
    gl::glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
    gl::glFrontFace(gl::GLenum::GL_CCW);
}

std::expected<const std::shared_ptr<Render_Id>, std::string>
GL_Renderer::create_renderable(const Pipeline_Id& pipe, Render_Data& data) {
    if (pipe.index >= buffers.size()) {
        return std::unexpected(std::format("Invalid pipeline index: {}", pipe.index));
    }

    auto& pipe_buffers = buffers[pipe.index];

    std::shared_ptr<Render_Id> r_id = std::make_shared<Render_Id>(Render_Id{
        .pipeline_index = pipe.index,
        .buffer_index = pipe_buffers.size(),
    });

    pipe_buffers.push_back(std::make_unique<VBO>(r_id, data.data.get(), data.size_bytes));

    return r_id;
};

void GL_Renderer::update_renderable(const std::shared_ptr<Render_Id>& renderable,
                                    Render_Data& data) {
    if (renderable->pipeline_index >= pipelines.size() ||
        renderable->buffer_index >= buffers[renderable->pipeline_index].size()) {
        return;
    }

    auto& vbo = buffers[renderable->pipeline_index][renderable->buffer_index];

    if (!vbo) {
        return;
    }

    vbo->update(data.data.get(), data.size_bytes);
};

void GL_Renderer::delete_renderable(std::shared_ptr<Render_Id>& renderable) {
    if (!renderable) {
        return;
    }

    if (renderable->pipeline_index >= pipelines.size() ||
        renderable->buffer_index >= buffers[renderable->pipeline_index].size()) {
        return;
    }

    auto& buffer_arr = buffers[renderable->pipeline_index];
    auto& last_vbo = buffer_arr[buffer_arr.size() - 1];
    auto& del_vbo = buffer_arr[renderable->buffer_index];

    if (last_vbo != nullptr && last_vbo != del_vbo) {
        last_vbo->updateRenderID(renderable);
        del_vbo = std::move(last_vbo);
    }

    buffer_arr.pop_back();

    renderable->pipeline_index = static_cast<size_t>(-1);
    renderable->buffer_index = static_cast<size_t>(-1);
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
        pipeline->bind();

        for (const auto& vbo : vbos) {
            pipeline->draw(vbo);
        }
    }

    SDL_GL_SwapWindow(window);
}
// Add at top of GL_renderer.cpp:
// #include <glm/glm.hpp>
// #include <glm/gtc/matrix_transform.hpp>

struct alignas(16) CameraUBO {
    glm::mat4 view_proj;
};

struct alignas(16) ObjectUBO {
    glm::mat4 model;
};

std::expected<bool, std::string>
GL_Renderer::set_renderable_uniform(std::shared_ptr<Render_Id> r_id, Render_Data& data) {

    auto VBO = get_VBO(r_id);
    if (!VBO) {
        return std::unexpected(VBO.error());
    }

    VBO.value()->set_uniform(std::unique_ptr<UBO>(new UBO(data, 1)));
    return true;
}

std::expected<bool, std::string> GL_Renderer::set_pipeline_uniform(Pipeline_Id p_id,
                                                                   Render_Data& data) {

    if (p_id.index >= pipelines.size()) {
        return std::unexpected("Invalid Pipeline ID");
    }

    auto& pipeline = this->pipelines[p_id.index];
    pipeline->set_uniform(std::unique_ptr<UBO>(new UBO(data, 0)));

    return true;
}

std::expected<VBO*, std::string> GL_Renderer::get_VBO(std::shared_ptr<Render_Id>& r_id) {
    if (r_id->pipeline_index >= pipelines.size() ||
        r_id->buffer_index >= buffers[r_id->pipeline_index].size()) {
        return std::unexpected("Invalid Render ID for Renderable");
    }

    return buffers[r_id->pipeline_index][r_id->buffer_index].get();
}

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

    int width = 800, height = 600;

    SDL_GetWindowSize(window, &width, &height);
    float aspect = (height > 0) ? (static_cast<float>(width) / static_cast<float>(height)) : 1.0f;

    glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
    glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 0.0f, 2.5f), glm::vec3(0.0f, 0.0f, 0.0f),
                                 glm::vec3(0.0f, 1.0f, 0.0f));

    CameraUBO cam_ubo{.view_proj = projection * view};
    Render_Data cam_data{.data = std::make_unique<std::byte[]>(sizeof(CameraUBO)),
                         .size_bytes = sizeof(CameraUBO)};
    std::memcpy(cam_data.data.get(), &cam_ubo, sizeof(CameraUBO));

    if (auto res = set_pipeline_uniform(*pipe, cam_data); !res) {
        std::cerr << "Pipeline uniform failed: " << res.error() << std::endl;
        return;
    }

    Data_Packet<float> xy_packet(
        {
            -0.5f, -0.5f, // Bottom-left
            0.5f, -0.5f,  // Bottom-right
            0.0f, 0.5f    // Top
        },
        xy.components);

    Data_Packet<float> rgb_packet(
        {
            1.0f, 0.0f, 0.0f, // Red
            0.0f, 1.0f, 0.0f, // Green
            0.0f, 0.0f, 1.0f  // Blue
        },
        rgb.components);

    auto render_data = Data_Packet<float>::combine({&xy_packet, &rgb_packet});
    if (!render_data) {
        std::cerr << "Renderable creation has failed " << render_data.error();
        return;
    }

    auto renderable = create_renderable(*pipe, *render_data);
    if (!renderable) {
        std::cerr << "Renderable creation has failed " << renderable.error();
        return;
    }

    glm::mat4 model =
        glm::rotate(glm::mat4(1.0f), glm::radians(180.0f), glm::vec3(0.0f, 0.0f, 1.0f));

    ObjectUBO obj_ubo{.model = model};

    Render_Data obj_data{.data = std::make_unique<std::byte[]>(sizeof(ObjectUBO)),
                         .size_bytes = sizeof(ObjectUBO)};
    std::memcpy(obj_data.data.get(), &obj_ubo, sizeof(ObjectUBO));

    if (auto res = set_renderable_uniform(*renderable, obj_data); !res) {
        std::cerr << "Renderable uniform failed: " << res.error() << std::endl;
        return;
    }
}

} // namespace oak::GL
