#pragma once

#include "Renderer/Renderer.hpp"
#include <SDL3/SDL_video.h>
namespace oak {
class GL_Renderer : public Renderer {
  private:
    SDL_Window* window = nullptr;

  protected:
  public:
    GL_Renderer(SDL_Window* window);

    virtual void Draw_test();

    virtual void Draw();

    virtual void Submit();
};
} // namespace oak
