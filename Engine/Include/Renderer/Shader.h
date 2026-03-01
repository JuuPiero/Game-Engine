// Renderer/Shader.h
#pragma once
#include <string>
#include <unordered_map>
#include <glm/glm.hpp>
#include <memory>

namespace Engine {

    class Shader {
    public:
        virtual ~Shader() = default;
        
        virtual void Bind() const = 0;
        virtual void Unbind() const = 0;
        
        // Uniform setters
        virtual void SetInt(const std::string& name, int value) = 0;
        virtual void SetFloat(const std::string& name, float value) = 0;
        virtual void SetFloat2(const std::string& name, const glm::vec2& value) = 0;
        virtual void SetFloat3(const std::string& name, const glm::vec3& value) = 0;
        virtual void SetFloat4(const std::string& name, const glm::vec4& value) = 0;
        virtual void SetMat3(const std::string& name, const glm::mat3& value) = 0;
        virtual void SetMat4(const std::string& name, const glm::mat4& value) = 0;
        
        virtual const std::string& GetName() const = 0;
        
        // Factory - support multiple input types
        static std::unique_ptr<Shader> Create(const std::string& name, 
                                               const std::string& vertexSrc, 
                                               const std::string& fragmentSrc);
        
        static std::unique_ptr<Shader> CreateFromFile(const std::string& name,
                                                       const std::string& vertexPath,
                                                       const std::string& fragmentPath);
    };

    // Shader library - quản lý shader toàn hệ thống
    class ShaderLibrary {
    public:
        void Add(const std::string& name, std::unique_ptr<Shader> shader);
        void Add(std::unique_ptr<Shader> shader);
        
        Shader* Load(const std::string& name, const std::string& vertexPath, 
                     const std::string& fragmentPath);
        
        Shader* Get(const std::string& name);
        bool Exists(const std::string& name) const;
        
    private:
        std::unordered_map<std::string, std::unique_ptr<Shader>> m_Shaders;
    };
}