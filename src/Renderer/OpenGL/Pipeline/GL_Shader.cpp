#include "GL_Shader.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include <expected>
#include <filesystem>
#include <format>
#include <fstream>
#include <glbinding/gl/boolean.h>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/functions.h>
#include <glbinding/gl/types.h>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace oak {

std::expected<std::unique_ptr<GL_Shader>, std::string>
GL_Shader::create_shader(const Shader_dsc& vertex, const Shader_dsc& fragment) {
    try {
        return std::make_unique<GL_Shader>(vertex, fragment);

    } catch (std::runtime_error err) {
        return std::unexpected(err.what());
    }
}

std::expected<std::string, std::string> GL_Shader::read_asset(const std::filesystem::path& path) {
    std::filesystem::path assetPath("assets");
    std::ifstream file(assetPath / path);

    if (!file.is_open()) {
        return std::unexpected<std::string>(
            std::format("Failed to open file {}  ", path.generic_string()));
    }

    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

static gl::GLenum toGLStage(Shader_Stage stage) {
    switch (stage) {
    case Shader_Stage::VERTEX:
        return gl::GL_VERTEX_SHADER;
    case Shader_Stage::FRAGMENT:
        return gl::GL_FRAGMENT_SHADER;
    }
    return gl::GL_NONE;
}

std::expected<gl::GLuint, std::string> GL_Shader::parse_shader(const Shader_dsc& shader_dsc) {
    auto src = read_asset(shader_dsc.filepath);

    if (!src.has_value()) {
        return std::unexpected(src.error());
    }

    const char* ptr = src.value().c_str();

    gl::GLuint shader = gl::glCreateShader(toGLStage(shader_dsc.stage));
    gl::glShaderSource(shader, 1, &ptr, nullptr);
    gl::glCompileShader(shader);

    gl::GLint ok = 0;
    gl::glGetShaderiv(shader, gl::GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[512];
        gl::glGetShaderInfoLog(shader, 512, nullptr, log);
        std::cerr << "Shader compile error (" << shader_dsc.filepath << "):\n" << log << '\n';
    }

    gl::glAttachShader(programID, shader);

    return shader;
}

GL_Shader::GL_Shader(const Shader_dsc& vertex, const Shader_dsc& fragment) {
    programID = gl::glCreateProgram();
    std::vector<gl::GLuint> shaders;

    auto vertexShader = parse_shader(vertex);
    auto fragmentShader = parse_shader(fragment);

    if (!vertexShader.has_value()) {
        throw std::runtime_error(vertexShader.error());
    }
    if (!fragmentShader.has_value()) {
        throw std::runtime_error(fragmentShader.error());
    }

    shaders.push_back(*vertexShader);
    shaders.push_back(*fragmentShader);

    gl::glLinkProgram(programID);

    gl::GLint linked = 0;
    gl::glGetProgramiv(programID, gl::GL_LINK_STATUS, &linked);
    if (!linked) {
        char log[512];
        gl::glGetProgramInfoLog(programID, 512, nullptr, log);
        std::cerr << "Shader link error:\n" << log << '\n';
    }

    for (gl::GLuint s : shaders) {
        gl::glDetachShader(programID, s);
        gl::glDeleteShader(s);
    }
}

GL_Shader::~GL_Shader() {
    if (programID != 0) {
        gl::glDeleteProgram(programID);
    }
}

GL_Shader::GL_Shader(GL_Shader&& other) noexcept : programID(other.programID) {
    other.programID = 0;
}

GL_Shader& GL_Shader::operator=(GL_Shader&& other) noexcept {
    if (this != &other) {
        if (programID != 0) {
            gl::glDeleteProgram(programID);
        }
        programID = other.programID;
        other.programID = 0;
    }
    return *this;
}

void GL_Shader::bind() const { gl::glUseProgram(programID); }

} // namespace oak
