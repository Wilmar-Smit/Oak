#pragma once

namespace oak {
class Renderer;

/**
 * @brief render command specifically created for node communications to the renderer.
 *
 * All commands are executed on the main thread (original OpenGL API constraint)
 *
 * @note a great pattern would be making a  Command to create transforms used on a specific
 * Render_Command to which the threaded data is submmitted to gpu
 *
 * @todo add a command for creating pipelines, for creating renderables, updating renderables, and
 * updating uniforms
 */
class Render_Command {
  public:
    Render_Command() = default;
    virtual ~Render_Command() = default;

    virtual void execute(Renderer& renderer) = 0;
};
} // namespace oak
