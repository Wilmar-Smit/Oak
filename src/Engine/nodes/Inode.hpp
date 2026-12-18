#pragma once

#include <memory>
#include <vector>
namespace oak {
struct Engine_Context;

/**
 * @brief The great node parent does nothing but provide the methods
 */
class INode {
  private:
  public:
    INode() {};
    virtual ~INode() = default;
    /**
     * @brief used specifically to initialize render_ids and pipeline_ids and other data
     */
    virtual void setup(Engine_Context& ctx) = 0;
    /**
     * @brief called per frame
     */
    virtual void update_self(Engine_Context& ctx) = 0;

    void update(Engine_Context& ctx) {

        update_self(ctx);

        for (auto& node : nodes) {
            node->update(ctx);
        }
    }

  protected:
    std::vector<std::shared_ptr<INode>> nodes;
};
} // namespace oak
