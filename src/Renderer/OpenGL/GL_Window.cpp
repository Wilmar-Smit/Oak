#include "GL_Window.hpp"
#include "Renderer/OpenGL/GL_renderer.hpp"
#include "Renderer/Renderer.hpp"
#include "SDL3/SDL_video.h"
#include "Window/Event/Event.hpp"
#include "Window/Event/SDL_Event.hpp"
#include "Window/Iwindow.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_hints.h>
#include <expected>
#include <glbinding/gl46core/gl.h>
#include <glbinding/glbinding.h>
#include <iostream>
#include <memory>
namespace oak::GL {

void GL_Window::stop() {
    if (this->gl_context) {
        SDL_GL_DestroyContext(this->gl_context);
        this->gl_context = nullptr;
    }

    if (this->window) {
        SDL_DestroyWindow(this->window);
        this->window = nullptr;
    }
}

void GL_Window::start() {}

std::expected<bool, std::string> GL_Window::init_window() {

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "wayland,x11");

    this->window = SDL_CreateWindow("Oak", this->width, this->height,
                                    SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

    if (!this->window) {
        return std::unexpected("Failed to create opengl window");
    }

    this->gl_context = SDL_GL_CreateContext(this->window);
    if (!this->gl_context) {
        SDL_DestroyWindow(this->window);
        this->window = nullptr;
        return std::unexpected(std::string("Failed to create OpenGL context: ") + SDL_GetError());
    }

    if (!SDL_GL_MakeCurrent(this->window, this->gl_context)) {
        SDL_GL_DestroyContext(this->gl_context);
        SDL_DestroyWindow(this->window);
        this->gl_context = nullptr;
        this->window = nullptr;
        return std::unexpected(std::string("Failed to make OpenGL context current: ") +
                               SDL_GetError());
    }

    // vsync
    if (!SDL_GL_SetSwapInterval(1)) {
        std::cerr << "Warning: VSync failed: " << SDL_GetError() << '\n';
    }

    SDL_DisplayID display = SDL_GetDisplayForWindow(this->window);
    const SDL_DisplayMode* mode = SDL_GetCurrentDisplayMode(display);
    if (mode) {
        std::cout << "Display refresh rate: " << mode->refresh_rate << " Hz\n";
    }

    std::cout << "Video driver: " << SDL_GetCurrentVideoDriver() << '\n';
    return true;
}

std::expected<std::unique_ptr<Renderer>, std::string> GL_Window::init_Renderer() {
    return std::unique_ptr<Renderer>(new GL_Renderer(this->window));
}

std::unique_ptr<oak::Event> GL_Window::PollEvents() {
    SDL_Event event;
    if (!SDL_PollEvent(&event)) {
        return nullptr;
    }

    if (event.type == SDL_EVENT_WINDOW_RESIZED) {

        int pixel_width = 0;
        int pixel_height = 0;
        SDL_GetWindowSizeInPixels(this->window, &pixel_width, &pixel_height);

        this->width = pixel_width;
        this->height = pixel_height;

        gl::glViewport(0, 0, pixel_width, pixel_height);
    }

    return std::make_unique<oak::SDL_Event_Adapter>(event);
}

} // namespace oak::GL
