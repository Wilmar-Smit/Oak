#pragma once

#include "Engine/Render_Command/Render_Command.hpp"
#include "Engine/Resources/Pipeline_Manager/Pipeline_Manager.hpp"
#include "Engine/nodes/Node.hpp"
#include "Renderer/Renderer.hpp"
#include "readerwriterqueue.h"
#include <memory>
#include <queue>

namespace oak {
using Render_Queue = moodycamel::ReaderWriterQueue<std::shared_ptr<Render_Command>>;
using Init_Queue = std::queue<std::shared_ptr<Node>>;

struct Engine_Context {
    float delta_time;
    Pipeline_Manager pipeline_manager;
    Render_Queue render_queue{1024};
    Init_Queue init_queue{};
};

/**
 * @brief builds and manages the tree hierarchy.
 * @todo get a communication line through from nodes to engine
 * option 1 pass a queue down from engine to nodes using a struct also containing dt
 * option 2 pass a non-owning reference from engine to nodes at run to queue renders
 *
 * both will likely use a special command object called a render command that stores data to do
 * something with the renderer, requiring the engine to pass through a reference of the renderer to
 * the command to execute the add / update / remove  call.
 *
 */
class Engine {
  public:
    /**
     * @brief should use a json struct to initialize itself
     */
    Engine(std::shared_ptr<Renderer> renderer);

    /**
     * @brief runs through all nodes starting at root
     */
    void run(float delta_time);

    void run_render_commands();

    void init_nodes();

    void setup();

    std::shared_ptr<Node> access_root();

  private:
    std::shared_ptr<Node> root = std::shared_ptr<Node>{};
    std::shared_ptr<Renderer> renderer = nullptr;
    Engine_Context engine_context;
};

} // namespace oak
