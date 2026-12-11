#include "GL_Shader.hpp"
#include "Renderer/Pipeline_dsc.hpp"
#include <fstream>
#include <glbinding/gl/boolean.h>
#include <glbinding/gl/enum.h>
#include <glbinding/gl/functions.h>
#include <iostream>
#include <sstream>

namespace oak {

static std::string readFile(const std::filesystem::path& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "ERROR: Could not open shader at: " << std::filesystem::absolute(path) << '\n';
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

GL_Shader::GL_Shader(const std::vector<Shader_dsc>& stages) {
    programID = gl::glCreateProgram();
    std::vector<gl::GLuint> shaders;

    for (const auto& dsc : stages) {
        std::string src = readFile(dsc.filepath);
        const char* ptr = src.c_str();

        gl::GLuint shader = gl::glCreateShader(toGLStage(dsc.stage));
        gl::glShaderSource(shader, 1, &ptr, nullptr);
        gl::glCompileShader(shader);

        gl::GLint ok = 0;
        gl::glGetShaderiv(shader, gl::GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char log[512];
            gl::glGetShaderInfoLog(shader, 512, nullptr, log);
            std::cerr << "Shader compile error (" << dsc.filepath << "):\n" << log << '\n';
        }

        gl::glAttachShader(programID, shader);
        shaders.push_back(shader);
    }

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
