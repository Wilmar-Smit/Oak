#pragma once

#include "Renderer/OpenGL/Pipeline/GL_pipeline.hpp"
#include "Renderer/OpenGL/Pipeline/VBO.hpp"
#include "Renderer/Renderer.hpp"
#include <SDL3/SDL_video.h>
#include <cstddef>
#include <memory>
#include <vector>
namespace oak::GL {

/**
 * @brief Renderer for opengl matching the spec of Renderer
 *
 *
 */
class GL_Renderer : public Renderer {
  private:
    SDL_Window* window = nullptr;

    /**
     * @brief stores VBO pointers in 2D arrays dimension 1 = pipeline index, dimension 2 = list of
     * vbos. Cache locality is improved
     *
     */
    std::vector<std::vector<std::unique_ptr<VBO>>> buffers;
    /**
     * @brief stores pipelines in a vector for drawing, no current plans in having pipelines removed
     */
    std::vector<std::unique_ptr<GL_Pipeline>> pipelines;

  protected:
  public:
    explicit GL_Renderer(SDL_Window* window);

    /**
     * @brief creates a renderable item for refering to
     */
    std::expected<const Render_Id, std::string>
    create_renderable(const Pipeline_Id& pipe, const void* data, size_t sizeBytes) override;

    std::expected<const Render_Id, std::string> create_renderable(const Pipeline_Id& pipe,
                                                                  Render_Data& data) override {
        return create_renderable(pipe, data.data.get(), data.size_bytes);
    };

    /**
     * @brief used to update data in a VBO
     */
    void update_renderable(const Render_Id& renderable, const void* data,
                           size_t sizeBytes) override;

    void update_renderable(const Render_Id& renderable, Render_Data& data) override {
        update_renderable(renderable, data.data.get(), data.size_bytes);
    };

    /**
     * @brief creates a new pipeline based on a descriptor
     *
     * @note pipelines have so many options builder pattern would be of use
     */
    std::expected<const Pipeline_Id, std::string> create_pipeline(const Pipeline_dsc& dsc) override;

    void submit_test() override;

    /**
     * @brief renders through buffers finding their pipeline and drawing from their pipeline
     *
     *
     */
    void render() override;

    static constexpr gl::GLuint sizeOfGLType(gl::GLenum type) {
        switch (type) {
        case gl::GL_FLOAT:
            return sizeof(gl::GLfloat);
        case gl::GL_INT:
            return sizeof(gl::GLint);
        case gl::GL_UNSIGNED_INT:
            return sizeof(gl::GLuint);
        case gl::GL_SHORT:
            return sizeof(gl::GLshort);
        case gl::GL_UNSIGNED_SHORT:
            return sizeof(gl::GLushort);
        case gl::GL_BYTE:
            return sizeof(gl::GLbyte);
        case gl::GL_UNSIGNED_BYTE:
            return sizeof(gl::GLubyte);
        case gl::GL_DOUBLE:
            return sizeof(gl::GLdouble);
        default:
            return 0;
        }
    }
};
} // namespace oak::GL
