#include "Node.hpp"
#include <memory>
namespace oak {

void Node::setup(Engine_Context& ctx) {
    for (auto& node : nodes) {
        node->setup(ctx);
    }
};

void Node::update_self(Engine_Context& ctx) { /**noop */ };

void Node::update(Engine_Context& ctx) {

    update_self(ctx);

    for (auto& node : nodes) {
        node->update(ctx);
    }
}

void Node::insert(Node* node) { this->nodes.push_back(std::shared_ptr<Node>(node)); };

void Node::insert(std::shared_ptr<Node> node) { this->nodes.push_back(node); };
} // namespace oak
