#include "Group_Node.hpp"
#include "Engine/Engine.hpp"
#include "Engine/nodes/Inode.hpp"
#include <memory>

namespace oak {

void Group_Node::pre_run() {
    // will likely be a stub for now
};
void Group_Node::run(const Engine_Context& ctx) {
    for (const auto& node : nodes) {
        node->run(ctx);
    }
}

void Group_Node::add_node(INode* node) { this->nodes.push_back(std::unique_ptr<INode>(node)); }
} // namespace oak
