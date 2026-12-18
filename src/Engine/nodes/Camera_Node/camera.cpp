#include "camera.hpp"
#include "Engine/Engine.hpp"
#include "Engine/Render_Command/Pipeline/set_uniform.hpp"
#include "Engine/data_packet/Data_Packet.hpp"
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <memory>
namespace oak {
Camera::Camera() {

    int width = 1200;
    int height = 800;

    float aspect = (height > 0) ? (static_cast<float>(width) / static_cast<float>(height)) : 1.0f;

    glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
    glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 0.0f, 2.5f), glm::vec3(0.0f, 0.0f, 0.0f),
                                 glm::vec3(0.0f, 1.0f, 0.0f));

    this->camera = CameraUBO{.view_proj = projection * view};

    this->uniform_data = std::make_shared<Render_Data>(Render_Data::create(this->camera));
};
Camera::~Camera() {};

void Camera::setup(Engine_Context& ctx) {
    auto& manager = ctx.pipeline_manager;

    for (auto it = manager.begin(); it != manager.end(); ++it) {
        auto& pipe = it->second;
        auto cmd = std::make_shared<Set_Uniform>(pipe, uniform_data);
        ctx.render_queue.enqueue(cmd);
    }
};

void Camera::update_self(Engine_Context& ctx) {};
}; // namespace oak
