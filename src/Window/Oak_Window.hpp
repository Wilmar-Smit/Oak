#pragma once

#include "Event/Event.hpp"
#include "Window/Iwindow.hpp"
#include <memory>

struct SDL_Window;
namespace oak {

class Window : public oak::Iwindow {

  private:
    SDL_Window* window = nullptr;

  public:
    std::expected<bool, std::string> init_window() override;
    std::expected<std::unique_ptr<ResourceManager>, std::string> init_resources() override;
    void start() override;
    void stop() override;
    std::unique_ptr<Event> PollEvents() override;
    Window();
    ~Window() override;
};
} // namespace oak
