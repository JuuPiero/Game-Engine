#pragma once
#include "Renderer/Texture.h"
#include <glm/glm.hpp>
#include <cstdint>
#include <string>

namespace Engine {

    // Small, non-batched 2D renderer: one draw call per quad/circle. Good enough for
    // editor viewports and simple scenes; a batched renderer can replace this later
    // without changing the public API.
    class Renderer2D {
    public:
        static void Init();
        static void Shutdown();

        static void BeginScene(const glm::mat4& viewProjection);
        static void EndScene();

        static void DrawQuad(const glm::mat4& transform, const glm::vec4& color);
        static void DrawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color);
        static void DrawQuad(const glm::mat4& transform, const glm::vec4& tintColor, Texture2D* texture);

        static void DrawCircle(const glm::mat4& transform, const glm::vec4& color, float thickness = 1.0f, float fade = 0.005f);

        // Small path->Texture2D cache so components can reference textures by asset
        // path without each caller managing its own load/lifetime.
        static Texture2D* GetOrLoadTexture(const std::string& path);

        struct Statistics {
            uint32_t DrawCalls = 0;
            void Reset() { DrawCalls = 0; }
        };
        static const Statistics& GetStats();
        static void ResetStats();
    };

}
