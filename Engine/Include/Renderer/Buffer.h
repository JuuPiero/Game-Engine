// Renderer/Buffer.h
#pragma once
#include <cstdint>
#include <vector>
#include <memory>
#include <string>

namespace Engine {

    // Vertex Buffer
    class VertexBuffer {
    public:
        virtual ~VertexBuffer() = default;
        
        virtual void Bind() const = 0;
        virtual void Unbind() const = 0;
        
        virtual void SetData(const void* data, uint32_t size, uint32_t offset = 0) = 0;
        virtual void Resize(uint32_t newSize) = 0;
        
        virtual uint32_t GetSize() const = 0;
        virtual uint32_t GetHandle() const = 0;  // For debug
        
        // Factory
        static std::unique_ptr<VertexBuffer> Create(uint32_t size, const void* data = nullptr);
    };

    // Index Buffer
    class IndexBuffer {
    public:
        virtual ~IndexBuffer() = default;
        
        virtual void Bind() const = 0;
        virtual void Unbind() const = 0;
        
        virtual void SetData(const void* data, uint32_t count) = 0;
        virtual uint32_t GetCount() const = 0;
        
        // Factory
        static std::unique_ptr<IndexBuffer> Create(const uint32_t* indices, uint32_t count);
    };

    // Buffer Layout - platform independent
    enum class ShaderDataType {
        None = 0,
        Float, Float2, Float3, Float4,
        Mat3, Mat4,
        Int, Int2, Int3, Int4,
        Bool
    };

    struct BufferElement {
        std::string Name;
        ShaderDataType Type;
        uint32_t Size;
        uint32_t Offset;
        bool Normalized;
        
        BufferElement(ShaderDataType type, const std::string& name, bool normalized = false);
        uint32_t GetComponentCount() const;
    };

    class BufferLayout {
    public:
        BufferLayout() = default;
        BufferLayout(const std::initializer_list<BufferElement>& elements);
        
        uint32_t GetStride() const { return m_Stride; }
        const std::vector<BufferElement>& GetElements() const { return m_Elements; }
        
    private:
        void CalculateOffsetsAndStride();
        
        std::vector<BufferElement> m_Elements;
        uint32_t m_Stride = 0;
    };

    // Vertex Array - combines vertex buffers and index buffer
    class VertexArray {
    public:
        virtual ~VertexArray() = default;
        
        virtual void Bind() const = 0;
        virtual void Unbind() const = 0;
        
        virtual void AddVertexBuffer(std::unique_ptr<VertexBuffer> vertexBuffer) = 0;
        virtual void SetIndexBuffer(std::unique_ptr<IndexBuffer> indexBuffer) = 0;
        
        virtual const std::vector<std::unique_ptr<VertexBuffer>>& GetVertexBuffers() const = 0;
        virtual IndexBuffer* GetIndexBuffer() const = 0;
        
        // Factory
        static std::unique_ptr<VertexArray> Create();
    };
}