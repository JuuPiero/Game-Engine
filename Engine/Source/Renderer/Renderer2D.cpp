#include "Renderer/Renderer2D.h"
#include "Renderer/Buffer.h"
#include "Renderer/Shader.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glad/gl.h>
#include <memory>
#include <unordered_map>

namespace Engine {

    struct Renderer2DData {
        std::unique_ptr<VertexArray> QuadVertexArray;
        std::unique_ptr<Shader> FlatColorShader;
        std::unique_ptr<Shader> CircleShader;
        std::unique_ptr<Shader> TexturedShader;
        std::unordered_map<std::string, std::unique_ptr<Texture2D>> TextureCache;
        Renderer2D::Statistics Stats;
    };

    static Renderer2DData* s_Data = nullptr;

    void Renderer2D::Init() {
        if (s_Data) return;
        s_Data = new Renderer2DData();

        float vertices[] = {
            -0.5f, -0.5f, 0.0f,
             0.5f, -0.5f, 0.0f,
             0.5f,  0.5f, 0.0f,
            -0.5f,  0.5f, 0.0f
        };
        uint32_t indices[] = { 0, 1, 2, 2, 3, 0 };

        auto vertexBuffer = VertexBuffer::Create(sizeof(vertices), vertices);
        auto indexBuffer = IndexBuffer::Create(indices, 6);

        s_Data->QuadVertexArray = VertexArray::Create();
        s_Data->QuadVertexArray->AddVertexBuffer(std::move(vertexBuffer));
        s_Data->QuadVertexArray->SetIndexBuffer(std::move(indexBuffer));

        const std::string flatVertexSrc = R"(
            #version 330 core
            layout(location = 0) in vec3 aPos;
            uniform mat4 u_ViewProjection;
            uniform mat4 u_Transform;
            void main() {
                gl_Position = u_ViewProjection * u_Transform * vec4(aPos, 1.0);
            }
        )";
        const std::string flatFragmentSrc = R"(
            #version 330 core
            out vec4 FragColor;
            uniform vec4 u_Color;
            void main() {
                FragColor = u_Color;
            }
        )";
        s_Data->FlatColorShader = Shader::Create("FlatColor", flatVertexSrc, flatFragmentSrc);

        const std::string circleVertexSrc = R"(
            #version 330 core
            layout(location = 0) in vec3 aPos;
            uniform mat4 u_ViewProjection;
            uniform mat4 u_Transform;
            out vec2 v_LocalPosition;
            void main() {
                v_LocalPosition = aPos.xy * 2.0;
                gl_Position = u_ViewProjection * u_Transform * vec4(aPos, 1.0);
            }
        )";
        const std::string circleFragmentSrc = R"(
            #version 330 core
            in vec2 v_LocalPosition;
            out vec4 FragColor;
            uniform vec4 u_Color;
            uniform float u_Thickness;
            uniform float u_Fade;
            void main() {
                float dist = 1.0 - length(v_LocalPosition);
                float alpha = smoothstep(0.0, u_Fade, dist);
                alpha *= smoothstep(u_Thickness + u_Fade, u_Thickness, dist);
                if (alpha <= 0.0) discard;
                FragColor = vec4(u_Color.rgb, u_Color.a * alpha);
            }
        )";
        s_Data->CircleShader = Shader::Create("Circle", circleVertexSrc, circleFragmentSrc);

        // UVs are derived from the quad's own position (range -0.5..0.5) instead of a
        // second vertex attribute, since OpenGLVertexArray only wires up attribute 0.
        const std::string texVertexSrc = R"(
            #version 330 core
            layout(location = 0) in vec3 aPos;
            uniform mat4 u_ViewProjection;
            uniform mat4 u_Transform;
            out vec2 v_TexCoord;
            void main() {
                v_TexCoord = aPos.xy + vec2(0.5, 0.5);
                gl_Position = u_ViewProjection * u_Transform * vec4(aPos, 1.0);
            }
        )";
        const std::string texFragmentSrc = R"(
            #version 330 core
            in vec2 v_TexCoord;
            out vec4 FragColor;
            uniform sampler2D u_Texture;
            uniform vec4 u_Color;
            void main() {
                FragColor = texture(u_Texture, v_TexCoord) * u_Color;
            }
        )";
        s_Data->TexturedShader = Shader::Create("TexturedQuad", texVertexSrc, texFragmentSrc);
    }

    void Renderer2D::Shutdown() {
        delete s_Data;
        s_Data = nullptr;
    }

    void Renderer2D::BeginScene(const glm::mat4& viewProjection) {
        s_Data->FlatColorShader->Bind();
        s_Data->FlatColorShader->SetMat4("u_ViewProjection", viewProjection);

        s_Data->CircleShader->Bind();
        s_Data->CircleShader->SetMat4("u_ViewProjection", viewProjection);

        s_Data->TexturedShader->Bind();
        s_Data->TexturedShader->SetMat4("u_ViewProjection", viewProjection);
    }

    void Renderer2D::EndScene() {
    }

    void Renderer2D::DrawQuad(const glm::mat4& transform, const glm::vec4& color) {
        s_Data->FlatColorShader->Bind();
        s_Data->FlatColorShader->SetMat4("u_Transform", transform);
        s_Data->FlatColorShader->SetFloat4("u_Color", color);

        s_Data->QuadVertexArray->Bind();
        glDrawElements(GL_TRIANGLES, (GLsizei)s_Data->QuadVertexArray->GetIndexBuffer()->GetCount(), GL_UNSIGNED_INT, nullptr);
        s_Data->Stats.DrawCalls++;
    }

    void Renderer2D::DrawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color) {
        glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(position, 0.0f)) *
            glm::scale(glm::mat4(1.0f), glm::vec3(size, 1.0f));
        DrawQuad(transform, color);
    }

    void Renderer2D::DrawQuad(const glm::mat4& transform, const glm::vec4& tintColor, Texture2D* texture) {
        if (!texture) {
            DrawQuad(transform, tintColor);
            return;
        }

        s_Data->TexturedShader->Bind();
        s_Data->TexturedShader->SetMat4("u_Transform", transform);
        s_Data->TexturedShader->SetFloat4("u_Color", tintColor);
        s_Data->TexturedShader->SetInt("u_Texture", 0);
        texture->Bind(0);

        s_Data->QuadVertexArray->Bind();
        glDrawElements(GL_TRIANGLES, (GLsizei)s_Data->QuadVertexArray->GetIndexBuffer()->GetCount(), GL_UNSIGNED_INT, nullptr);
        s_Data->Stats.DrawCalls++;
    }

    Texture2D* Renderer2D::GetOrLoadTexture(const std::string& path) {
        auto it = s_Data->TextureCache.find(path);
        if (it != s_Data->TextureCache.end()) return it->second.get();

        auto texture = Texture2D::Create(path);
        Texture2D* raw = texture.get();
        s_Data->TextureCache[path] = std::move(texture);
        return raw;
    }

    void Renderer2D::DrawCircle(const glm::mat4& transform, const glm::vec4& color, float thickness, float fade) {
        s_Data->CircleShader->Bind();
        s_Data->CircleShader->SetMat4("u_Transform", transform);
        s_Data->CircleShader->SetFloat4("u_Color", color);
        s_Data->CircleShader->SetFloat("u_Thickness", thickness);
        s_Data->CircleShader->SetFloat("u_Fade", fade);

        s_Data->QuadVertexArray->Bind();
        glDrawElements(GL_TRIANGLES, (GLsizei)s_Data->QuadVertexArray->GetIndexBuffer()->GetCount(), GL_UNSIGNED_INT, nullptr);
        s_Data->Stats.DrawCalls++;
    }

    const Renderer2D::Statistics& Renderer2D::GetStats() {
        static Statistics empty;
        return s_Data ? s_Data->Stats : empty;
    }

    void Renderer2D::ResetStats() {
        if (s_Data) s_Data->Stats.Reset();
    }

}
