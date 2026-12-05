#pragma once

namespace oak {
/**
 * An input Wrapper that I can use to map Window events to my own
 */

enum class Event_Type { CLOSE, NOP, ESC };

class Event {

  public:
    Event(Event_Type type);
    virtual ~Event() = default;

    const Event_Type type = Event_Type::NOP;
};
} // namespace oak
