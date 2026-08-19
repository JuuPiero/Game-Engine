// Renderer/RendererAPI.h
#pragma once
#include <cstdint>
namespace Engine {

    enum class RendererAPIType {
        None = 0,
        OpenGL,
        Vulkan,
        DirectX11,
        DirectX12
    };

    class RendererAPI {
    public:
        virtual ~RendererAPI() = default;
        
        // Init/Shutdown
        virtual void Init() = 0;
        virtual void Shutdown() = 0;
        
        // Clear operations
        virtual void SetClearColor(const float color[4]) = 0;
        virtual void Clear() = 0;
        
        // Drawing
        virtual void DrawIndexed(uint32_t count, uint32_t startIndex = 0, int32_t vertexOffset = 0) = 0;
        virtual void DrawArrays(uint32_t count, uint32_t first = 0) = 0;
        
        // Viewport
        virtual void SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) = 0;
        
        // Factory methods - tạo resource tương ứng với API
        inline static RendererAPIType GetCurrentAPI() { return s_CurrentAPI; }
        inline static void SetAPI(RendererAPIType api) { s_CurrentAPI = api; }
        
    private:
        static RendererAPIType s_CurrentAPI;
    };
}