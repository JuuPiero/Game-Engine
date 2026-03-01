// Renderer/Renderer.cpp
#include "Renderer/Renderer.h"
#include "Renderer/RendererAPI.h"
#include "Renderer/OpenGL/OpenGLRendererAPI.h"

namespace Engine {

    // Define static members
    std::unique_ptr<RendererAPI> Renderer::s_API = nullptr;
    glm::mat4 Renderer::s_ViewProjection = glm::mat4(1.0f);
    Renderer::Statistics Renderer::s_Stats;

    void Renderer::Init() {
        if (!s_API) {
            // Default to OpenGL
            RendererAPI::SetAPI(RendererAPIType::OpenGL);
            s_API = std::make_unique<OpenGLRendererAPI>();
        }
        s_API->Init();
    }

    void Renderer::Shutdown() {
        if (s_API) s_API->Shutdown();
        s_API.reset();
    }

    void Renderer::BeginScene(const glm::mat4& viewProjection) {
        s_ViewProjection = viewProjection;
    }

    void Renderer::EndScene() {
        // Nothing for now
    }

    void Renderer::Submit(std::unique_ptr<VertexArray> vertexArray, std::unique_ptr<Shader> shader, const glm::mat4& transform) {
        shader->Bind();
        vertexArray->Bind();

        // Set common uniforms if present
        shader->SetMat4("u_ViewProjection", s_ViewProjection);
        shader->SetMat4("u_Transform", transform);

        IndexBuffer* ib = vertexArray->GetIndexBuffer();
        if (ib) {
            s_API->DrawIndexed(ib->GetCount());
            s_Stats.DrawCalls++;
            s_Stats.VertexCount += ib->GetCount();
            s_Stats.TriangleCount += ib->GetCount() / 3;
        } else {
            // fallback draw arrays (unknown count)
            s_API->DrawArrays(3);
            s_Stats.DrawCalls++;
            s_Stats.VertexCount += 3;
            s_Stats.TriangleCount += 1;
        }
    }

    void Renderer::DrawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color) {
        // Minimal helper: user should supply proper buffers/shaders; here we do nothing
    }

    void Renderer::DrawQuad(const glm::vec2& position, const glm::vec2& size, Texture2D* texture) {
        (void)position; (void)size; (void)texture;
    }

}
