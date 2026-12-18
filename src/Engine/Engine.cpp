#include "Engine/Engine.hpp"
#include "Engine/nodes/Camera_Node/camera.hpp"
#include "Engine/nodes/Node.hpp"
#include "Engine/nodes/Shape_Node/Rot_triangle.hpp"
#include "Renderer/Renderer.hpp"
#include <memory>
namespace oak {

Engine::Engine(std::shared_ptr<Renderer> renderer)
    : root(std::make_shared<Node>()), renderer(renderer) {}

void Engine::init_nodes() {
    this->root->insert(std::make_shared<Rotating_Triangle>());
    this->root->insert(std::make_shared<Camera>());
}

void Engine::setup() { this->root->setup(this->engine_context); }

void Engine::run(float dt) {
    this->engine_context.delta_time = dt;
    if (this->root) {
        root->update(engine_context);
    }
}

void Engine::run_render_commands() {
    std::shared_ptr<Render_Command> rc;
    while (engine_context.render_queue.try_dequeue(rc)) {
        if (rc) {
            rc->execute(*this->renderer);
        }
    }
}

std::shared_ptr<Node> Engine::access_root() { return root; };

} // namespace oak
