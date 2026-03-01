// Renderer/OpenGL/OpenGLVertexArray.h
#pragma once
#include "Renderer/Buffer.h"

namespace Engine {

    class OpenGLVertexArray : public VertexArray {
    public:
        OpenGLVertexArray();
        ~OpenGLVertexArray();

        void Bind() const override;
        void Unbind() const override;

        void AddVertexBuffer(std::unique_ptr<VertexBuffer> vertexBuffer) override;
        void SetIndexBuffer(std::unique_ptr<IndexBuffer> indexBuffer) override;

        const std::vector<std::unique_ptr<VertexBuffer>>& GetVertexBuffers() const override { return m_VertexBuffers; }
        IndexBuffer* GetIndexBuffer() const override { return m_IndexBuffer.get(); }

    private:
        uint32_t m_RendererID = 0;
        std::vector<std::unique_ptr<VertexBuffer>> m_VertexBuffers;
        std::unique_ptr<IndexBuffer> m_IndexBuffer;
    };

}
