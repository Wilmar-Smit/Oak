#pragma once

#include "Event/Event.hpp"
#include "Window/Iwindow.hpp"
#include <SDL3/SDL.h>
#include <event2/event_struct.h>
#include <memory>

namespace oak {

class Window : oak::Iwindow {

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
