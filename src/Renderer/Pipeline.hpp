#pragma once

#include "Renderer/Pipeline_dsc.hpp"
namespace oak {

/**
 * @brief strict formatting for format reuse across multiple VBOs.
 */
class Pipeline {
  private:
  public:
    Pipeline(Pipeline_dsc& dsc) : pipeline(dsc) {};
    virtual ~Pipeline() {};
    virtual void Submit(const void* data, const size_t& bytes) = 0;
    virtual void Draw() = 0;

  protected:
    Pipeline_dsc pipeline;
};
} // namespace oak
