#pragma once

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

    ~VBO();

    VBO(const VBO&) = delete;
    VBO& operator=(const VBO&) = delete;

    VBO(VBO&& other) noexcept;
    VBO& operator=(VBO&& other) noexcept;

    gl::GLuint getID() const { return ID; }
    size_t getSizeBytes() const { return size_Bytes; }

    const std::shared_ptr<Render_Id> getRenderID() const { return r_id; }

    void updateRenderID(const std::shared_ptr<Render_Id>& new_id) {
        if (r_id && new_id) {
            *r_id = *new_id;
        }
    }

  private:
    gl::GLuint ID = 0;
    std::shared_ptr<Render_Id> r_id;
    size_t size_Bytes;
};

} // namespace oak::GL
