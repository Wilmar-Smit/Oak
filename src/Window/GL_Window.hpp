#pragma once
#include "Renderer/Renderer.hpp"
#include "SDL3/SDL_video.h"
#include "Window/Iwindow.hpp"
namespace oak {

class GL_Window : public Iwindow {
  public:
    /**
     * @brief  creates the window within the expected provider
     */
    virtual std::expected<bool, std::string> init_window();
    /**
     * @brief creates the GPU resources GL
     */
    virtual std::expected<std::unique_ptr<Renderer>, std::string> init_Renderer();
    /**
     * @brief destroys window (de-allocate memory)
     */
    virtual void stop();
    /**
     * @brief Shows window for loop
     */
    virtual void start();
    /**
     * @brief Returns the current events from the window returned into Oaks adapter
     */
    virtual std::unique_ptr<oak::Event> PollEvents();

  private:
    SDL_Window* window = nullptr;
    SDL_GLContext gl_context = nullptr;
};
} // namespace oak
