#include "App.hpp"
#include "Window/Event/Event.hpp"
#include "Window/Iwindow.hpp"
#include "Window/Oak_Window.hpp"
#include <expected>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

namespace oak {

App::App() {}

expected<bool, string> App::init(Iwindow* window) {}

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

int App::SDL_Start() {

    auto initLog = this->init(new Window{});

    if (!initLog.has_value()) {
        std::cout << std::format("Oak initation into error {}", initLog.error());
        return -1;
    }

    auto runLog = this->start_loop();

    if (!runLog.has_value()) {
        std::cout << std::format("Oak Runtime ran into error {}", runLog.error());
    }

    std::cout << std::format("Oak Finished runtime finished {}", *runLog);

    return 0;
}

} // namespace oak
