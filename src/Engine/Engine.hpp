#pragma once

#include "Engine/Render_Command/Render_Command.hpp"
#include "Engine/Resources/Pipeline_Manager/Pipeline_Manager.hpp"
#include "Engine/nodes/Group_Node/Group_Node.hpp"
#include "Renderer/Renderer.hpp"
#include "readerwriterqueue.h"
#include <memory>

using Render_Queue = moodycamel::ReaderWriterQueue<std::unique_ptr<oak::Render_Command>>;

namespace oak {

struct Engine_Context {
    float delta_time;
    Render_Queue renderQueue{1024};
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

  private:
    std::unique_ptr<Group_Node> root = nullptr;
    std::shared_ptr<Renderer> renderer = nullptr;
    std::unique_ptr<Pipeline_Manager> pipeline_manager;

    Engine_Context engine_context;
};

} // namespace oak
