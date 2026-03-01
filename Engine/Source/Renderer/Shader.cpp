// Renderer/Shader.cpp
#include "Renderer/Shader.h"
#include "Renderer/OpenGL/OpenGLShader.h"
#include <fstream>
#include <sstream>

namespace Engine {

    std::unique_ptr<Shader> Shader::Create(const std::string& name, const std::string& vertexSrc, const std::string& fragmentSrc) {
        return std::make_unique<OpenGLShader>(name, vertexSrc, fragmentSrc);
    }

    std::unique_ptr<Shader> Shader::CreateFromFile(const std::string& name, const std::string& vertexPath, const std::string& fragmentPath) {
        auto read = [](const std::string& path){ std::ifstream in(path); std::stringstream s; s << in.rdbuf(); return s.str(); };
        std::string vs = read(vertexPath);
        std::string fs = read(fragmentPath);
        return std::make_unique<OpenGLShader>(name, vs, fs);
    }

    void ShaderLibrary::Add(const std::string& name, std::unique_ptr<Shader> shader) {
        m_Shaders[name] = std::move(shader);
    }

    void ShaderLibrary::Add(std::unique_ptr<Shader> shader) {
        m_Shaders[shader->GetName()] = std::move(shader);
    }

    Shader* ShaderLibrary::Load(const std::string& name, const std::string& vertexPath, const std::string& fragmentPath) {
        auto shader = Shader::CreateFromFile(name, vertexPath, fragmentPath);
        Shader* ptr = shader.get();
        Add(name, std::move(shader));
        return ptr;
    }

    Shader* ShaderLibrary::Get(const std::string& name) {
        return m_Shaders.count(name) ? m_Shaders[name].get() : nullptr;
    }

    bool ShaderLibrary::Exists(const std::string& name) const {
        return m_Shaders.find(name) != m_Shaders.end();
    }

}
