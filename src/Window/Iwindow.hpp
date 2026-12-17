#pragma once

#include "Event/Event.hpp"
#include <expected>
#include <memory>
#include <string>
namespace oak {
enum class Input_Type;
class Renderer;

/**
 * @brief abstract class for windows
 */
class Iwindow {

  private:
  protected:
    int width = 1200;
    int height = 800;

  public:
    /**
     * @brief  creates the window within the expected provider
     */
    virtual std::expected<bool, std::string> init_window() = 0;
    /**
     * @brief creates the Renderer
     */
    virtual std::expected<std::unique_ptr<Renderer>, std::string> init_Renderer() = 0;
    /**
     * @brief destroys window (de-allocate memory)
     */
    virtual void stop() = 0;
    /**
     * Shows window for loop
     */
    virtual void start() = 0;
    /**
     * @brief Returns the current events from the window returned into Oaks adapter
     */
    virtual std::unique_ptr<Event> PollEvents() = 0;

    Iwindow() {};

    virtual ~Iwindow() {};

    void get_dim(int& width, int& height) {
        width = this->width;
        height = this->height;
    };
};
} // namespace oak
