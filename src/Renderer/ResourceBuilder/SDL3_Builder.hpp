#pragma once

#include "Renderer/ResourceBuilder/WgpuBuilder.hpp"
struct SDL_Window;
namespace oak {

class SDL3_Builder : public oak::WgpuBuilder {
  protected:
    wgpu::Surface createSurface(wgpu::Instance instance) override;
    SDL_Window* window = nullptr; // not owned

  public:
    explicit SDL3_Builder(SDL_Window* window);
    ~SDL3_Builder() override {};
};
}; // namespace oak
