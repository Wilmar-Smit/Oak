#include "Engine/Engine.hpp"
#include "Renderer/Renderer.hpp"
#include <memory>
namespace oak {

Engine::Engine(std::shared_ptr<Renderer> renderer) : renderer(renderer) {}

void Engine::run(float dt) {

    this->engine_context.delta_time = dt;
    if (this->root) {
        root->update(engine_context);
    }
}
} // namespace oak
