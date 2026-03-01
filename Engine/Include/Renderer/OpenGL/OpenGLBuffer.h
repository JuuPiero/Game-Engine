// Renderer/OpenGL/OpenGLBuffer.h
#pragma once
#include "Renderer/Buffer.h"

namespace Engine {

    class OpenGLVertexBuffer : public VertexBuffer {
    public:
        OpenGLVertexBuffer(uint32_t size, const void* data = nullptr);
        ~OpenGLVertexBuffer();

        void Bind() const override;
        void Unbind() const override;

        void SetData(const void* data, uint32_t size, uint32_t offset = 0) override;
        void Resize(uint32_t newSize) override;

        uint32_t GetSize() const override { return m_Size; }
        uint32_t GetHandle() const override { return m_RendererID; }

    private:
        uint32_t m_RendererID = 0;
        uint32_t m_Size = 0;
    };

    class OpenGLIndexBuffer : public IndexBuffer {
    public:
        OpenGLIndexBuffer(const uint32_t* indices, uint32_t count);
        ~OpenGLIndexBuffer();

        void Bind() const override;
        void Unbind() const override;

        void SetData(const void* data, uint32_t count) override;
        uint32_t GetCount() const override { return m_Count; }

    private:
        uint32_t m_RendererID = 0;
        uint32_t m_Count = 0;
    };

}
