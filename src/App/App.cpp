#include "App.hpp"
#include "Engine/Engine.hpp"
#include "Engine/nodes/Shape_Node/Rot_triangle.hpp"
#include "OpenGL/GL_Window.hpp"
#include "Window/Event/Event.hpp"
#include "Window/Iwindow.hpp"
#include <chrono>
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

    if (window == nullptr) {
        return std::unexpected("Render initiated before window");
    }

    auto render_init = window->init_Renderer();

    if (!render_init.has_value()) {
        return std::unexpected(render_init.error());
    }

    this->renderer = std::move(*render_init);
    return true;
}

expected<bool, string> App::init_Engine() {

    if (renderer == nullptr) {
        return std::unexpected("Engine initiated before Renderer");
    }

    this->engine = std::make_unique<Engine>(renderer);

    return true;
}

expected<string, string> App::start_loop() {
    std::unique_ptr<Event> event;
    this->last_time = Clock::now();
    float delta_time = 0;

    window->start();
    running = true;

    this->engine->set_root(new Rotating_Triangle());

    while (running) {
        engine->run_render_commands();
        delta_time = fps(true);

        handle_Events(event);
        // game engine
        engine->run(delta_time);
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
    auto initLog = this->init_window(new GL::GL_Window{});

    if (!initLog.has_value()) {
        std::cout << std::format("Oak window init error {}", initLog.error());
        return -1;
    }

    auto init_Renderer = this->init_Renderer();
    if (!init_Renderer.has_value()) {
        std::cout << std::format("Oak init renderer error {} ", init_Renderer.error());
        return -1;
    }

    auto init_engine = this->init_Engine();
    if (!init_engine) {
        std::cout << std::format("Oak init Engine error {} ", init_engine.error());
    }

    auto runLog = this->start_loop();

    if (!runLog.has_value()) {
        std::cout << std::format("Oak Runtime ran into error {}", runLog.error());
        return -1;
    }

    std::cout << std::format("Oak Finished runtime finished {}", *runLog);

    return 0;
}

float App::fps(bool print) {
    current_time = Clock::now();
    double dt = std::chrono::duration<double>(current_time - last_time).count();
    last_time = current_time;

    accumulated_time += dt;
    elapsed_frames++;

    if (print && elapsed_frames >= frames_before_report) {
        double fps = static_cast<double>(elapsed_frames) / accumulated_time;
        std::cout << "FPS: " << fps << " (" << (accumulated_time / elapsed_frames) * 1000.0
                  << " ms)\n";
        elapsed_frames = 0;
        accumulated_time = 0.0;
        last_time = Clock::now();
    }

    return dt;
}

} // namespace oak
