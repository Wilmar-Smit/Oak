#pragma once

namespace oak {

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
    virtual void run(float delta_time) = 0;

  protected:
};
} // namespace oak
