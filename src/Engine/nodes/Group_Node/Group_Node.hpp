#pragma once

#include "Engine/nodes/Inode.hpp"
#include <memory>
#include <vector>
namespace oak {

class Group_Node : public INode {

  public:
    Group_Node();
    /**
     * @brief will run first by the engine for each node to set itself up. can
     * load a config, establish root children etc;
     *
     * @todo runs whenever the engine or composite node initializes a child the pre_run() method
     * should run check if having Inode run the pre_run() method in its constructor will work
     * (probably only to the newest child)
     */
    void pre_run() override;
    /**
     * @brief runs per frame and has delta_time passed through
     *
     * @param delta_time  a float used to limit simulation to the time before frames
     */
    void run(float delta_time) override;
    /**
     * @brief method to add a node to nodes vector
     *
     * In future this will load from a config / create its own children from specialized composites
     * It will likely be that specialized composites will be the preferred method of creation rather
     * than I/O using the pre_condition() method
     */
    void add_node(INode* node);

  private:
  protected:
    std::vector<std::unique_ptr<INode>> nodes;
};
} // namespace oak
