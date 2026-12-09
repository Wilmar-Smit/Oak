#pragma once
#include "Renderer/Renderer.hpp"
#include "Window/Iwindow.hpp"
#include <expected>
#include <memory>
#include <string>
using std::expected;
using std::string;
namespace oak {

/**
 * @brief Manages resources between window, engine and renderer
 */
class App final {
  private:
    // std::unique_ptr<ResourceManager> gpu_resources;
    std::unique_ptr<Iwindow> window;
    std::unique_ptr<Renderer> renderer;

    /**
     * @brief Inializes App based on the window manager provided
     *
     */
    expected<bool, string> init_window(Iwindow* window);

    /**
     * @brief Init Renderer using the window
     */
    expected<bool, string> init_Renderer();

  public:
    explicit App();

    /**
     * @brief here game loop is started with engine and renderer this is the actual engine loop
     * @note This will likely just port over events to the engine using some query function
     * @returns True for everything finished as expected string for errors (error message is string
     * )
     */
    expected<string, string> start_loop();

    /**
     * @brief a configured start using SDL that will be setup again soon
     */
    int SDL_GL_Start();
};
} // namespace oak
