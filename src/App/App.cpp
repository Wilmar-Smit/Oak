#include "App.hpp"
#include "Event/Event.hpp"
#include "Window/Iwindow.hpp"
#include <expected>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

namespace oak {

App::App() {}

expected<bool, string> App::init(Iwindow* window) {
    this->window = std::unique_ptr<Iwindow>(window);

    auto window_init = window->init_window();
    if (!window_init) {
        return std::unexpected(std::move(window_init.error()));
    }

    auto resource_init = window->init_resources();
    if (!resource_init) {
        return std::unexpected<std::string>(resource_init.error());
    }
    gpu_resources = std::move(*resource_init);
    return true;
}

expected<string, string> App::start_loop() {
    window->start();
    bool running = true;

    while (running) {
        std::unique_ptr<Event> event = window->PollEvents();
        if (event) {

            switch (event->type) {
            case oak::Event_Type::ESC:
            case oak::Event_Type::CLOSE: {
                running = false;
                break;
            }
            case oak::Event_Type::NOP: {
                break;
            }
            default: {
            }
            }
        }
        // game engine
        // Renderer
    }

    return "Exited Successfully";
}
} // namespace oak
