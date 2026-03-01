// Renderer/Renderer.h
#pragma once
#include "Renderer/Buffer.h"
#include "Renderer/Shader.h"
#include "Renderer/Texture.h"
#include "Renderer/RendererAPI.h"

#include <memory>

namespace Engine {

    struct RenderCommand {
        std::unique_ptr<VertexArray> VertexArray;
        std::unique_ptr<Shader> Shader;
        uint32_t IndexCount;
        // Có thể thêm state khác
    };

    class Renderer {
    public:
        static void Init();
        static void Shutdown();
        
        static void BeginScene(const glm::mat4& viewProjection);
        static void EndScene();
        
        static void Submit(std::unique_ptr<VertexArray> vertexArray, 
                           std::unique_ptr<Shader> shader,
                           const glm::mat4& transform = glm::mat4(1.0f));
        
        static void DrawQuad(const glm::vec2& position, const glm::vec2& size, 
                             const glm::vec4& color);
        
        static void DrawQuad(const glm::vec2& position, const glm::vec2& size,
                             Texture2D* texture);
        
        // Statistics
        struct Statistics {
            uint32_t DrawCalls = 0;
            uint32_t VertexCount = 0;
            uint32_t TriangleCount = 0;
            
            void Reset() { DrawCalls = VertexCount = TriangleCount = 0; }
        };
        
        static const Statistics& GetStats() { return s_Stats; }
        static void ResetStats() { s_Stats.Reset(); }
        
    private:
        static std::unique_ptr<RendererAPI> s_API;
        static glm::mat4 s_ViewProjection;
        static Statistics s_Stats;
    };
}