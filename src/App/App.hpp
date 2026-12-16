#pragma once
#include "Engine/Engine.hpp"
#include "Renderer/Renderer.hpp"
#include "Window/Event/Event.hpp"
#include "Window/Iwindow.hpp"
#include <chrono>
#include <cstddef>
#include <expected>
#include <memory>
#include <string>
using std::expected;
using std::string;
using Clock = std::chrono::steady_clock;
namespace oak {

/**
 * @brief Manages resources between window, engine and renderer
 */
class App final {
  private:
    // std::unique_ptr<ResourceManager> gpu_resources;
    std::unique_ptr<Iwindow> window;
    std::unique_ptr<Engine> engine;
    std::shared_ptr<Renderer> renderer;
    bool running = false;

    /**
     * @brief Inializes App based on the window manager provided
     *
     */
    expected<bool, string> init_window(Iwindow* window);

    /**
     * @brief Init Renderer using the window
     */
    expected<bool, string> init_Renderer();

    /**
     * @brief Init Engine using initialised renderer
     */
    expected<bool, string> init_Engine();

    /**
     * @brief handles app related events, passes game related events to engine
     * @note event is a reference passed through. Automatically will pass events through to
     * engine
     */
    void handle_Events(std::unique_ptr<Event>& event);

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

    /**
     * @returns delta time
     */
    float fps(bool print);
    size_t elapsed_frames = 0;
    size_t frames_before_report = 180;
    double accumulated_time = 0.0;
    std::chrono::time_point<Clock> last_time = Clock::now();
    std::chrono::time_point<Clock> current_time;
};
} // namespace oak
