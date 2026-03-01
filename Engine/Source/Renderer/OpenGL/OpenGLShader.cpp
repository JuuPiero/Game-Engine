// Renderer/OpenGL/OpenGLShader.cpp
#include "Renderer/OpenGL/OpenGLShader.h"
#include <glad/gl.h>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

namespace Engine {

    static uint32_t CompileShader(uint32_t type, const std::string& source) {
        uint32_t shader = glCreateShader(type);
        const char* src = source.c_str();
        glShaderSource(shader, 1, &src, nullptr);
        glCompileShader(shader);
        int success = 0;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            char infoLog[1024];
            glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
            std::cerr << "Shader compilation error: " << infoLog << std::endl;
        }
        return shader;
    }

    OpenGLShader::OpenGLShader(const std::string& name, const std::string& vertexSrc, const std::string& fragmentSrc)
        : m_Name(name) {
        uint32_t vs = CompileShader(GL_VERTEX_SHADER, vertexSrc);
        uint32_t fs = CompileShader(GL_FRAGMENT_SHADER, fragmentSrc);

        m_RendererID = glCreateProgram();
        glAttachShader(m_RendererID, vs);
        glAttachShader(m_RendererID, fs);
        glLinkProgram(m_RendererID);

        int linked = 0;
        glGetProgramiv(m_RendererID, GL_LINK_STATUS, &linked);
        if (!linked) {
            char infoLog[1024];
            glGetProgramInfoLog(m_RendererID, 1024, nullptr, infoLog);
            std::cerr << "Shader link error: " << infoLog << std::endl;
        }

        glDeleteShader(vs);
        glDeleteShader(fs);
    }

    OpenGLShader::~OpenGLShader() {
        glDeleteProgram(m_RendererID);
    }

    void OpenGLShader::Bind() const { glUseProgram(m_RendererID); }
    void OpenGLShader::Unbind() const { glUseProgram(0); }

    void OpenGLShader::SetInt(const std::string& name, int value) {
        glUniform1i(glGetUniformLocation(m_RendererID, name.c_str()), value);
    }

    void OpenGLShader::SetFloat(const std::string& name, float value) {
        glUniform1f(glGetUniformLocation(m_RendererID, name.c_str()), value);
    }

    void OpenGLShader::SetFloat2(const std::string& name, const glm::vec2& value) {
        glUniform2fv(glGetUniformLocation(m_RendererID, name.c_str()), 1, glm::value_ptr(value));
    }

    void OpenGLShader::SetFloat3(const std::string& name, const glm::vec3& value) {
        glUniform3fv(glGetUniformLocation(m_RendererID, name.c_str()), 1, glm::value_ptr(value));
    }

    void OpenGLShader::SetFloat4(const std::string& name, const glm::vec4& value) {
        glUniform4fv(glGetUniformLocation(m_RendererID, name.c_str()), 1, glm::value_ptr(value));
    }

    void OpenGLShader::SetMat3(const std::string& name, const glm::mat3& value) {
        glUniformMatrix3fv(glGetUniformLocation(m_RendererID, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
    }

    void OpenGLShader::SetMat4(const std::string& name, const glm::mat4& value) {
        glUniformMatrix4fv(glGetUniformLocation(m_RendererID, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
    }

}
