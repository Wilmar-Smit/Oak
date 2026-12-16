#pragma once

#include "OpenGL/Pipeline/UBO.hpp"
#include "Renderer/Renderer.hpp"
#include <cstddef>
#include <glbinding/gl/types.h>
#include <memory>

namespace oak::GL {

class VBO {
  public:
    /**
     * @brief takes in any data works with any type as long as the type is passed in
     */
    VBO(std::shared_ptr<Render_Id> r_id, const void* data, size_t sizeBytes);

    void update(const void* data, size_t sizeBytes);

    void set_uniform(std::unique_ptr<UBO> ubo);

    void bind_uniform() const;

    ~VBO();

    gl::GLuint getID() const { return ID; }
    size_t getSizeBytes() const { return size_Bytes; }

    const std::shared_ptr<Render_Id> getRenderID() const { return r_id; }

    void updateRenderID(const std::shared_ptr<Render_Id>& new_id) {
        if (r_id && new_id) {
            *r_id = *new_id;
        }
    }

    VBO(const VBO&) = delete;
    VBO& operator=(const VBO&) = delete;

    VBO(VBO&& other) noexcept;
    VBO& operator=(VBO&& other) noexcept;

  private:
    gl::GLuint ID = 0;
    std::shared_ptr<Render_Id> r_id;
    size_t size_Bytes;

    /**
     * @brief only bound if the vbo actually has a uniform
     */
    std::unique_ptr<UBO> buffer_uniform = nullptr;
};

} // namespace oak::GL
