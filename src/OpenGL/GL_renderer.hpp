#pragma once

#include "Engine/data_packet/Data_Packet.hpp"
#include "OpenGL/Pipeline/VBO.hpp"
#include "Pipeline/GL_pipeline.hpp"
#include "Renderer/Renderer.hpp"
#include <SDL3/SDL_video.h>
#include <expected>
#include <memory>
#include <string>
#include <vector>
namespace oak::GL {

/**
 * @brief Renderer for opengl matching the spec of Renderer
 *
 * @todo add logging for draw calls etc
 * @todo make it more strict in checking pipeline following
 */
class GL_Renderer : public Renderer {

  public:
    explicit GL_Renderer(SDL_Window* window);

    std::expected<const std::shared_ptr<Render_Id>, std::string>
    create_renderable(const Pipeline_Id& pipe, Render_Data& data) override;

    void update_renderable(const std::shared_ptr<Render_Id>& renderable,
                           Render_Data& data) override;

    void delete_renderable(std::shared_ptr<Render_Id>& renderable) override;

    std::expected<bool, std::string> set_renderable_uniform(std::shared_ptr<Render_Id> r_id,
                                                            Render_Data& data) override;

    std::expected<bool, std::string> set_pipeline_uniform(std::shared_ptr<Pipeline_Id> p_id,
                                                          Render_Data& data) override;

    std::expected<const Pipeline_Id, std::string> create_pipeline(const Pipeline_dsc& dsc) override;

    void submit_test() override;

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

  private:
    SDL_Window* window = nullptr;

    /**
     * @brief stores VBO pointers in 2D arrays dimension 1 = pipeline index, dimension 2 = list of
     * vbos. Cache locality is improved
     *
     */
    std::vector<std::vector<std::unique_ptr<VBO>>> buffers;

    std::vector<std::unique_ptr<GL_Pipeline>> pipelines;

    std::expected<VBO*, std::string> get_VBO(std::shared_ptr<Render_Id>& r_id);

  protected:
};
} // namespace oak::GL
