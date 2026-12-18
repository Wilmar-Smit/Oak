#include "Rot_triangle.hpp"
#include "Engine/Engine.hpp"
#include "Engine/Render_Command/Pipeline/create_pipeline.hpp"
#include "Engine/Render_Command/Pipeline/create_renderable.hpp"

#include "Engine/Render_Command/Pipeline/set_uniform.hpp"
#include "Engine/Render_Command/Render_Command.hpp"
#include "Engine/data_packet/Data_Packet.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include <glm/ext/matrix_transform.hpp>
#include <iostream>
#include <memory>
namespace oak {

Rotating_Triangle::Rotating_Triangle()
    : XY(2), RGB(3), r_id(std::make_shared<Render_Id>()), p_id(std::make_shared<Pipeline_Id>()),
      render_data(std::make_shared<Render_Data>()), uniform_data(std::make_shared<Render_Data>()) {

    glm::mat4 model = glm::rotate(glm::mat4(1.0f), glm::radians(0.0f), glm::vec3(0.0f, 0.0f, 1.0f));

    this->model_mat = model;

    ObjectUBO obj_ubo{.model = model};

    Render_Data obj_data{.data = std::make_unique<std::byte[]>(sizeof(ObjectUBO)),
                         .size_bytes = sizeof(ObjectUBO)};
    std::memcpy(obj_data.data.get(), &obj_ubo, sizeof(ObjectUBO));

    *this->uniform_data = obj_data;
}
Rotating_Triangle::~Rotating_Triangle() {}

void Rotating_Triangle::pre_run(Engine_Context& ctx) {
    Layout_dsc xy = {.components = 2};
    Layout_dsc rgb = {.components = 3};

    Shader_dsc vert = {.stage = Shader_Stage::VERTEX, .filepath = "rot.vert.glsl"};
    Shader_dsc frag = {.stage = Shader_Stage::FRAGMENT, .filepath = "shader.frag.glsl"};

    Pipeline_dsc dsc = {.layout_dsc = {xy, rgb},
                        .vertex = vert,
                        .fragement = frag,
                        .cull_mode = Cull_Mode::BACK,
                        .draw_topology = Draw_Topology::TRIANGLE};

    std::shared_ptr<Render_Command> pipe_cmd = std::make_shared<Create_Pipeline>(this->p_id, dsc);

    ctx.render_queue.enqueue(pipe_cmd);

    this->XY = Data_Packet<float>(
        {
            -0.5f, -0.5f, // Bottom-left
            0.5f, -0.5f,  // Bottom-right
            0.0f, 0.5f    // Top
        },
        xy.components);

    this->RGB = Data_Packet<float>(
        {
            1.0f, 0.0f, 0.0f, // Red
            0.0f, 1.0f, 0.0f, // Green
            0.0f, 0.0f, 1.0f  // Blue
        },
        rgb.components);
    auto data_log = Data_Packet<float>::combine({&this->XY, &this->RGB});

    if (!data_log) {
        std::cout << data_log.error() << std::endl;
        return;
    }
    *this->render_data = *data_log;

    std::shared_ptr<Render_Command> render_cmd =
        std::make_shared<Create_Renderable>(this->p_id, this->r_id, this->render_data);

    ctx.render_queue.enqueue(render_cmd);

    std::shared_ptr<Render_Command> uniform_cmd =
        std::make_shared<Set_Uniform>(this->r_id, this->uniform_data);

    ctx.render_queue.enqueue(uniform_cmd);
}

void Rotating_Triangle::run(Engine_Context& ctx) {
    glm::mat4 model = glm::rotate(glm::mat4(1.0f), glm::radians(++this->rotation_val),
                                  glm::vec3(0.0f, 0.0f, 1.0f));

    this->model_mat = model;

    ObjectUBO obj_ubo{.model = model};

    Render_Data obj_data{.data = std::make_unique<std::byte[]>(sizeof(ObjectUBO)),
                         .size_bytes = sizeof(ObjectUBO)};
    std::memcpy(obj_data.data.get(), &obj_ubo, sizeof(ObjectUBO));

    *this->uniform_data = obj_data;

    std::shared_ptr<Render_Command> uniform_cmd =
        std::make_shared<Set_Uniform>(this->r_id, this->uniform_data);

    ctx.render_queue.enqueue(uniform_cmd);
};

} // namespace oak
