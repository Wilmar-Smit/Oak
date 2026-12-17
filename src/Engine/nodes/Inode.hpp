#pragma once

namespace oak {
struct Engine_Context;

/**
 * @brief The great node parent does nothing but provide the methods
 */
class INode {
  private:
  public:
    INode() {};
    virtual ~INode();
    /**
     * @brief used specifically to initialize render_ids and pipeline_ids and other data
     */
    virtual void pre_run(const Engine_Context& ctx) = 0;
    /**
     * @brief called per frame
     */
    virtual void run(const Engine_Context& ctx) = 0;

  protected:
};
} // namespace oak
