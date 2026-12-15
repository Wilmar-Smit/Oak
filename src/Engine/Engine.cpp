#include "Engine/Engine.hpp"
#include "Renderer/Renderer.hpp"
#include <memory>
namespace oak {

Engine::Engine(std::shared_ptr<Renderer> renderer) : renderer(renderer) {}
} // namespace oak
