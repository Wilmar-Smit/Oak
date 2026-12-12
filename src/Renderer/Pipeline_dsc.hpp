#pragma once

#include <filesystem>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/types.h>
#include <vector>
namespace oak {

enum class Cull_Mode { FRONT, BACK, NONE };
enum class Draw_Topology { TRIANGLE, LINE, POINT };
enum class Shader_Stage { FRAGMENT, VERTEX };

/**
 * @brief Describes the formatting for a VAO
 */
struct Layout_dsc {

    gl::GLint components;
    gl::GLenum type = gl::GLenum::GL_FLOAT;
};
/**
 * @brief Describes shader stage and location
 * @warning filepath already has path "assets" attached
 */
struct Shader_dsc {
    Shader_Stage stage;
    std::filesystem::path filepath;
};

/**
 * @brief describes the rendering pipeline used for the pipeline
 */
struct Pipeline_dsc {
    std::vector<Layout_dsc> layout_dsc;

    Shader_dsc vertex;
    Shader_dsc fragement;

    Cull_Mode cull_mode = Cull_Mode::NONE;
    Draw_Topology draw_topology = Draw_Topology::TRIANGLE;

    bool depthTest = true;
    bool blending = false;
};
} // namespace oak
