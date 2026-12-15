#pragma once

#include "Renderer/Renderer.hpp"
#include <cstddef>
#include <glbinding/gl/types.h>
#include <span>
#include <vector>

namespace oak::GL {

class VBO {
  public:
    /**
     * @brief takes in any data works with any type as long as the type is passed in
     */
    VBO(Render_Id r_id, const void* data, size_t sizeBytes);

    void update(const void* data, size_t sizeBytes);

    template <typename T>
    VBO(Render_Id r_id, std::span<const T> vertices)
        : VBO(r_id, vertices.data(), static_cast<gl::GLsizeiptr>(vertices.size_bytes())) {}

    template <typename T>
    VBO(Render_Id r_id, const std::vector<T>& vertices) : VBO(r_id, std::span<const T>(vertices)) {}

    ~VBO();

    VBO(const VBO&) = delete;
    VBO& operator=(const VBO&) = delete;

    VBO(VBO&& other) noexcept;
    VBO& operator=(VBO&& other) noexcept;

    gl::GLuint getID() const { return ID; }
    size_t getSizeBytes() const { return size_Bytes; }
    const Render_Id getRenderID() const { return r_id; }

  private:
    gl::GLuint ID = 0;
    Render_Id r_id;
    size_t size_Bytes;
};

} // namespace oak::GL
