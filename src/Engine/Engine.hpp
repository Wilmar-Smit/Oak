#pragma once

#include "Engine/Resources/Pipeline_Manager/Pipeline_Manager.hpp"
#include "Engine/nodes/Group_Node/Group_Node.hpp"
#include "Renderer/Renderer.hpp"
#include <memory>
namespace oak {

/**
 * @brief builds and manages the tree hierarchy.
 *
 * Node s communicate through the engine in order to create renderables and pipelines
 * Node s can have a pre-step which could define pipeline and renderable setups
 * Node s can have a run-step to which delta time is passed through for per frame actions
 *
 * Command s are how any action done on the cpu are executed such that they can be deferred to
 * multiple threads. These are pre-made commands such as translation, rotation etc these queues are
 * then executed by separate threads.
 *
 * data_packet are structs of co_ords that output to the format expected by the renderer being
 * the void* of data and size_bytes and the type of data exported (API agnostic)
 * logically stores the data usable for the developer and then packs it as expected in APIs
 *
 * data_packets will have a static member function that will combine n many data_packet arrays into
 * contiguous memory xyz xyz + rgb rgb = xyz rgb xyz rgb. for now can only have them of same memory
 * they will be template strucs
 *
 *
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

    /**
     * @brief a method to add a renderable to the renderer
     */

    /**
     * @brief a method to update a vbo memory
     */

    /**
     * @brief a method to remvoe a renderable from the rendernig pool
     */

  private:
    std::unique_ptr<Group_Node> root = nullptr;
    std::shared_ptr<Renderer> renderer = nullptr;

    std::unique_ptr<Pipeline_Manager> pipeline_manager;
};

} // namespace oak
