#pragma once

#include <filesystem>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/types.h>
#include <vector>
namespace oak {

/**
 * @brief Describes the formatting for a VAO
 */
struct Layout_dsc {

    gl::GLint components;
    gl::GLenum type = gl::GLenum::GL_FLOAT;
};
struct Shader_dsc {
    gl::GLenum stage;
    std::filesystem::path filepath;
};

enum class Cull_Mode { FRONT, BACK, NONE };
enum class Draw_Topology { TRIANGLE, LINE, POINT };

struct Pipeline_dsc {
    std::vector<Layout_dsc> layout_dsc;
    std::vector<Shader_dsc> shader_dsc;

    Cull_Mode cull_mode = Cull_Mode::NONE;
    Draw_Topology draw_topology = Draw_Topology::TRIANGLE;

    bool depthTest = true;
    bool blending = true;
};
} // namespace oak
