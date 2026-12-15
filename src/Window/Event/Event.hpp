#pragma once

namespace oak {

enum class Event_Type { CLOSE, NOP, ESC };

/**
 * @brief an event wrapper for OAK
 */
class Event {

  public:
    explicit Event(Event_Type type);
    virtual ~Event() = default;

    const Event_Type type = Event_Type::NOP;
};
} // namespace oak
