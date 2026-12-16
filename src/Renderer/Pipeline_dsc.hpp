#pragma once

#include <filesystem>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/types.h>
#include <vector>
namespace oak {

enum class Cull_Mode { FRONT, BACK, NONE };
enum class Draw_Topology { TRIANGLE, LINE, POINT };
enum class Shader_Stage { FRAGMENT, VERTEX };
enum class Uniform_Type { MAT3F, MAT4F, VEC2F, VEC3F, FLOAT };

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
 * @brief Describes uniforms used in this pipeline
 *
 * data should be loaded into the pipeline itself at creation time then can be updated using the
 * provided Uniform_id given
 */
struct Uniform_dsc {
    Uniform_Type u_type;
    gl::GLuint shader_location;
    std::string uniform_label;
};

/**
 * @brief describes the rendering pipeline used for the pipeline
 */
struct Pipeline_dsc {
    /**
     * @brief describes the layout of data expected in this pipeline
     */
    std::vector<Layout_dsc> layout_dsc;

    /**
     * @brief describes the vertex shader
     */
    Shader_dsc vertex;

    /**
     * @brief describes the fragment shader
     */
    Shader_dsc fragement;

    /**
     * @brief uniforms to be loaded once per pipeline
     * @example camera uniforms
     */
    std::vector<Uniform_dsc> pipeline_uniforms = {};
    /**
     * @brief uniforms to be loaded once per object
     * @example transform uniforms
     */
    std::vector<Uniform_dsc> VBO_uniforms = {};

    Cull_Mode cull_mode = Cull_Mode::NONE;
    Draw_Topology draw_topology = Draw_Topology::TRIANGLE;

    /**
     * @todo update to actually do something
     */
    bool depthTest = true;
    /**
     * @todo update to actually do something
     */
    bool blending = false;
};
} // namespace oak
