#include "GL_renderer.hpp"
#include <SDL3/SDL.h>
#include <glbinding/gl/functions.h>
namespace oak {

GL_Renderer::GL_Renderer(SDL_Window* window) : window(window) {}

void GL_Renderer::Draw_test() {}
void GL_Renderer::Draw() { SDL_GL_SwapWindow(window); }
void GL_Renderer::Submit() {}
} // namespace oak
