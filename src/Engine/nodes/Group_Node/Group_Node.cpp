#include "Group_Node.hpp"
#include "Engine/nodes/Inode.hpp"
#include <memory>

namespace oak {

void Group_Node::pre_run() {
    // will likely be a stub for now
};
void Group_Node::run(float delta_time) {
    for (const auto& node : nodes) {
        node->run(delta_time);
    }
}

void Group_Node::add_node(INode* node) { this->nodes.push_back(std::unique_ptr<INode>(node)); }
} // namespace oak
