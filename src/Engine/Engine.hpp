#pragma once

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
 */

class Engine {
    Engine();

    /**
     * runs through each node
     */
    void run(double delta_time);
};

} // namespace oak
