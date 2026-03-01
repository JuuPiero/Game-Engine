// Renderer/OpenGL/OpenGLRendererAPI.h
#pragma once
#include "Renderer/RendererAPI.h"

namespace Engine {

    class OpenGLRendererAPI : public RendererAPI {
    public:
        void Init() override;
        void Shutdown() override;

        void SetClearColor(const float color[4]) override;
        void Clear() override;

        void DrawIndexed(uint32_t count, uint32_t startIndex = 0, int32_t vertexOffset = 0) override;
        void DrawArrays(uint32_t count, uint32_t first = 0) override;

        void SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) override;
    };

}
