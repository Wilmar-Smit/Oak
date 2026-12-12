#include "App.hpp"
#include "Renderer/Renderer.hpp"
#include "Window/Event/Event.hpp"
#include "Window/GL_Window.hpp"
#include "Window/Iwindow.hpp"
#include <expected>
#include <iostream>
#include <memory>

namespace oak {

App::App() {}

expected<bool, string> App::init_window(Iwindow* window) {
    this->window = std::unique_ptr<Iwindow>(window);
    return this->window->init_window();
}

expected<bool, string> App::init_Renderer() {
    auto render_init = window->init_Renderer();

    if (!render_init.has_value()) {
        return std::unexpected(render_init.error());
    }

    this->renderer = std::move(*render_init);
    return true;
}

expected<string, string> App::start_loop() {
    window->start();

    running = true;
    std::unique_ptr<Event> event;
    renderer->submit_test();
    while (running) {

        handle_Events(event);
        // game engine

        // Renderer
        renderer->render();
    }

    return "Exited Successfully";
}

void App::handle_Events(std::unique_ptr<Event>& event) {
    do {
        event = window->PollEvents();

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
    } while (event);
}

int App::SDL_GL_Start() {

    auto initLog = this->init_window(new GL_Window{});

    if (!initLog.has_value()) {
        std::cout << std::format("Oak window init error {}", initLog.error());
        return -1;
    }

    auto init_Renderer = this->init_Renderer();
    if (!init_Renderer.has_value()) {
        std::cout << std::format("Oak init renderer error {} ", init_Renderer.error());
        return -1;
    }

    auto runLog = this->start_loop();

    if (!runLog.has_value()) {
        std::cout << std::format("Oak Runtime ran into error {}", runLog.error());
        return -1;
    }

    std::cout << std::format("Oak Finished runtime finished {}", *runLog);

    return 0;
}

} // namespace oak
