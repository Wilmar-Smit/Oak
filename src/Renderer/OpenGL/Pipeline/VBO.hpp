#pragma once

#include <glbinding/gl/types.h>
#include <vector>
namespace oak {

class VBO {

  public:
    VBO(const std::vector<float>& data);
    ~VBO();

    /**
     * @brief deleted due to copy problems
     */
    VBO(const VBO&) = delete;
    /**
     * @brief deleted due to copy problems
     */
    VBO& operator=(const VBO&) = delete;

    VBO(VBO&& other) noexcept;
    VBO& operator=(VBO&& other) noexcept;

  private:
    static constexpr int GL_FLOAT_SIZE = sizeof(gl::GLfloat);
    gl::GLuint ID;
    std::vector<gl::GLfloat> data;
};
} // namespace oak
