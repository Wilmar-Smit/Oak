#pragma once

#include "Renderer/OpenGL/Pipeline/GL_pipeline.hpp"
#include "Renderer/OpenGL/Pipeline/VBO.hpp"
#include "Renderer/Renderer.hpp"
#include <SDL3/SDL_video.h>
#include <memory>
#include <vector>
namespace oak {
class GL_Renderer : public Renderer {
  private:
    SDL_Window* window = nullptr;

    std::vector<std::unique_ptr<VBO>> buffers;
    std::vector<std::unique_ptr<GL_Pipeline>> pipelines;

  protected:
  public:
    GL_Renderer(SDL_Window* window);

    const Render_Id create_renderable(const Pipeline_Id& pipe, const void* data,
                                      size_t sizeBytes) override;

    void update_renderable(const Render_Id& renderable, const void* data,
                           size_t sizeBytes) override;

    const Pipeline_Id create_pipeline(const Pipeline_dsc& dsc) override;

    virtual void submit_test() override;
    virtual void draw_test() override;

    void draw() override;
};
} // namespace oak
