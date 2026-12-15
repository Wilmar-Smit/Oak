#pragma once

#include "Event.hpp"

union SDL_Event;

namespace oak {
/**
 * @brief Event wrapper for converting SDL to Oak events
 */
class SDL_Event_Adapter : public Event {
  public:
    explicit SDL_Event_Adapter(SDL_Event event);

  private:
    static constexpr Event_Type Convert_Type(SDL_Event event);
    static constexpr Event_Type Convert_Input_Type(SDL_Event event);
};

} // namespace oak
