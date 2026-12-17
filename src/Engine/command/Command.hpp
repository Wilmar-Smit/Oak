#pragma once

namespace oak {

enum class Command_Type { MAIN, THREADED_SIDE_EFFECT, THREADED_NO_SIDE_EFFECT };
enum class Undo_Type { UNDOABLE, NOT_UNDOABLE };
/**
 * @brief everything is a command sent to a queue by nodes where they carry out a specific operation
 * further specializations will be made for ease of use
 */
class Command {
  public:
    Command(Command_Type type, Undo_Type undoable = Undo_Type::NOT_UNDOABLE)
        : command_type(type), undoable(undoable) {}

    virtual ~Command();
    virtual void execute_thread() = 0;

    virtual void undo() { /**noop */ };
    virtual void execute_main() = 0;

  public:
    const Command_Type command_type;
    const Undo_Type undoable;
};

/**
 * @brief Multi_threaded command with no side effects after execute thus execute_main() will **not**
 * be executed,
 */
class Thread_Command : public Command {
  public:
    Thread_Command(Undo_Type undoable = Undo_Type::NOT_UNDOABLE)
        : Command(Command_Type::THREADED_NO_SIDE_EFFECT, undoable) {}
    virtual ~Thread_Command() {};
    void execute_thread() override = 0;
    void execute_main() override { /**noop */ };
};

/**
 * @brief Multi_threaded command with side effects after execute thus execute_main() **will**
 * be executed
 */
class Thread_Command_Side_Effect : public Command {
  public:
    Thread_Command_Side_Effect(Undo_Type undoable = Undo_Type::NOT_UNDOABLE)
        : Command(Command_Type::THREADED_SIDE_EFFECT, undoable) {}
    virtual ~Thread_Command_Side_Effect() {};

    void execute_thread() override = 0;
    void execute_main() override = 0;
};
} // namespace oak
