#pragma once

#include "Event/Event.hpp"
#include "Renderer/ResourceManager/ResourceManager.hpp"
#include <expected>
#include <memory>
#include <string>
namespace oak {
enum class Input_Type;
class ResourceManager;

class Iwindow {

  private:
  public:
    /**
     * @brief  creates the window within the expected provider
     */
    virtual std::expected<bool, std::string> init_window() = 0;
    /**
     * @brief creates the GPU resources (WEGPU)
     */
    virtual std::expected<std::unique_ptr<ResourceManager>, std::string> init_resources() = 0;
    /**
     * @breif destroys window (de-allocate memory)
     */
    virtual void stop() = 0;
    /**
     * Shows window for loop
     */
    virtual void start() = 0;
    /**
     * Returns the current events from the window returned into Oaks adapter
     */
    virtual std::unique_ptr<Event> PollEvents() = 0;

    Iwindow() {};

    virtual ~Iwindow() {};
};
} // namespace oak
