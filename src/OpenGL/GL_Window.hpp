#pragma once
#include "Renderer/Renderer.hpp"
#include "SDL3/SDL_video.h"
#include "Window/Iwindow.hpp"
namespace oak::GL {

/**
 * @brief Window manager for OpenGL using SDL3
 *
 * @
 */
class GL_Window : public Iwindow {
  public:
    /**
     * @brief  creates the window within the expected provider
     */
    std::expected<bool, std::string> init_window() override;
    /**
     * @brief creates the GPU resources GL
     */
    std::expected<std::unique_ptr<Renderer>, std::string> init_Renderer() override;
    /**
     * @brief destroys window (de-allocate memory)
     */
    void stop() override;
    /**
     * @brief Shows window for loop
     */
    void start() override;
    /**
     * @brief Returns the current events from the window returned into Oaks adapter
     */
    std::unique_ptr<oak::Event> PollEvents() override;

    ~GL_Window() override { GL_Window::stop(); }

  private:
    SDL_Window* window = nullptr;
    SDL_GLContext gl_context = nullptr;
};
} // namespace oak::GL
