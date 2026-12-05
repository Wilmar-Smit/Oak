#include "SDL_Event.hpp"
#include "Event.hpp"
#include <SDL3/SDL.h>

namespace oak {

SDL_Event_Adapter::SDL_Event_Adapter(SDL_Event event) : Event(Convert_Type(event)) {}

constexpr Event_Type SDL_Event_Adapter::Convert_Type(SDL_Event event) {

    switch (event.type) {
    case SDL_EVENT_QUIT:
        return Event_Type::CLOSE;

    default:
        return Event_Type::NOP;
    }
}
} // namespace oak
