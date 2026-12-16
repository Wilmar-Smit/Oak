#include "Engine/Engine.hpp"
#include "Renderer/Renderer.hpp"
#include <memory>
namespace oak {

Engine::Engine(std::shared_ptr<Renderer> renderer) : renderer(renderer) {}

void Engine::run(float dt) {

    if (this->root) {
        root->run(dt);
    }
}
} // namespace oak
