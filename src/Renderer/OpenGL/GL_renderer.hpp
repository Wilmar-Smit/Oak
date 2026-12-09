#pragma once

#include "Renderer/Renderer.hpp"
#include <SDL3/SDL_video.h>
namespace oak {
class GL_Renderer : public Renderer {
  private:
    SDL_Window* window = nullptr;

  public:
    GL_Renderer(SDL_Window* window);

    virtual void Draw_test();

  protected:
    virtual void Draw();
};
} // namespace oak
