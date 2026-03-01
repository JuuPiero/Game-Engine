// Renderer/Buffer.cpp
#include "Renderer/Buffer.h"
#include "Renderer/OpenGL/OpenGLBuffer.h"
#include "Renderer/OpenGL/OpenGLVertexArray.h"
#include "Renderer/OpenGL/OpenGLFramebuffer.h"

namespace Engine {

    // BufferElement implementation
    BufferElement::BufferElement(ShaderDataType type, const std::string& name, bool normalized)
        : Name(name), Type(type), Size(0), Offset(0), Normalized(normalized) {
        switch (Type) {
            case ShaderDataType::Float: Size = 4; break;
            case ShaderDataType::Float2: Size = 4 * 2; break;
            case ShaderDataType::Float3: Size = 4 * 3; break;
            case ShaderDataType::Float4: Size = 4 * 4; break;
            case ShaderDataType::Mat3: Size = 4 * 3 * 3; break;
            case ShaderDataType::Mat4: Size = 4 * 4 * 4; break;
            case ShaderDataType::Int: Size = 4; break;
            case ShaderDataType::Int2: Size = 4 * 2; break;
            case ShaderDataType::Int3: Size = 4 * 3; break;
            case ShaderDataType::Int4: Size = 4 * 4; break;
            case ShaderDataType::Bool: Size = 1; break;
            default: Size = 0; break;
        }
    }

    uint32_t BufferElement::GetComponentCount() const {
        switch (Type) {
            case ShaderDataType::Float: return 1;
            case ShaderDataType::Float2: return 2;
            case ShaderDataType::Float3: return 3;
            case ShaderDataType::Float4: return 4;
            case ShaderDataType::Mat3: return 3 * 3;
            case ShaderDataType::Mat4: return 4 * 4;
            case ShaderDataType::Int: return 1;
            case ShaderDataType::Int2: return 2;
            case ShaderDataType::Int3: return 3;
            case ShaderDataType::Int4: return 4;
            case ShaderDataType::Bool: return 1;
        }
        return 0;
    }

    // BufferLayout
    BufferLayout::BufferLayout(const std::initializer_list<BufferElement>& elements)
        : m_Elements(elements) {
        CalculateOffsetsAndStride();
    }

    void BufferLayout::CalculateOffsetsAndStride() {
        uint32_t offset = 0;
        m_Stride = 0;
        for (auto& element : m_Elements) {
            element.Offset = offset;
            offset += element.Size;
            m_Stride += element.Size;
        }
    }

    // Factories
    std::unique_ptr<VertexBuffer> VertexBuffer::Create(uint32_t size, const void* data) {
        return std::make_unique<OpenGLVertexBuffer>(size, data);
    }

    std::unique_ptr<IndexBuffer> IndexBuffer::Create(const uint32_t* indices, uint32_t count) {
        return std::make_unique<OpenGLIndexBuffer>(indices, count);
    }

    std::unique_ptr<VertexArray> VertexArray::Create() {
        return std::make_unique<OpenGLVertexArray>();
    }

    std::unique_ptr<Framebuffer> Framebuffer::Create(const FramebufferSpecification& spec) {
        return std::make_unique<OpenGLFramebuffer>(spec);
    }

}
