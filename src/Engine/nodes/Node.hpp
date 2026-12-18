#pragma once

#include <memory>
#include <vector>
namespace oak {
struct Engine_Context;

/**
 * @brief The great node parent does nothing but provide the methods
 */
class Node {
  private:
  public:
    Node() = default;
    virtual ~Node() = default;
    /**
     * @brief used specifically to initialize render_ids and pipeline_ids and other data
     */
    virtual void setup(Engine_Context& ctx);
    /**
     * @brief called for own functionality
     */
    virtual void update_self(Engine_Context& ctx);

    /**
     * @brief updates self and all children nodes
     */
    void update(Engine_Context& ctx);
    /**
     * @brief insert a node into nodes relinquish ownership of this node
     */
    void insert(Node* node);
    /**
     * @brief insert a node into nodes owner ship may be kept through the shared ptr
     */
    void insert(std::shared_ptr<Node> node);

  protected:
    std::vector<std::shared_ptr<Node>> nodes;
};
} // namespace oak
