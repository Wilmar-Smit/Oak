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
     *
     */
    virtual void pre_run() = 0;
    virtual void run(const Engine_Context& ctx) = 0;

  protected:
};
} // namespace oak
