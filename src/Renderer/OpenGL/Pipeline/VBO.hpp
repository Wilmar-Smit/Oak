#pragma once

#include <cstddef>
#include <glbinding/gl/types.h>
#include <span>
#include <vector>

namespace oak {

class VBO {
  public:
    VBO(const void* data, gl::GLsizeiptr sizeBytes);

    template <typename T>
    VBO(std::span<const T> vertices)
        : VBO(vertices.data(), static_cast<gl::GLsizeiptr>(vertices.size_bytes())) {}

    template <typename T>
    VBO(const std::vector<T>& vertices) : VBO(std::span<const T>(vertices)) {}

    ~VBO();

    VBO(const VBO&) = delete;
    VBO& operator=(const VBO&) = delete;

    VBO(VBO&& other) noexcept;
    VBO& operator=(VBO&& other) noexcept;

    gl::GLuint getID() const { return ID; }

  private:
    gl::GLuint ID = 0;
};

} // namespace oak
