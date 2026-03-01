// Renderer/OpenGL/OpenGLVertexArray.cpp
#include "Renderer/OpenGL/OpenGLVertexArray.h"
#include "Renderer/OpenGL/OpenGLBuffer.h"
#include "Renderer/Buffer.h"
#include <glad/gl.h>

namespace Engine {

    OpenGLVertexArray::OpenGLVertexArray() {
        glGenVertexArrays(1, &m_RendererID);
    }

    OpenGLVertexArray::~OpenGLVertexArray() {
        glDeleteVertexArrays(1, &m_RendererID);
    }

    void OpenGLVertexArray::Bind() const { glBindVertexArray(m_RendererID); }
    void OpenGLVertexArray::Unbind() const { glBindVertexArray(0); }

    static GLenum ShaderDataTypeToOpenGLBaseType(ShaderDataType type) {
        switch (type) {
            case ShaderDataType::Float: return GL_FLOAT;
            case ShaderDataType::Float2: return GL_FLOAT;
            case ShaderDataType::Float3: return GL_FLOAT;
            case ShaderDataType::Float4: return GL_FLOAT;
            case ShaderDataType::Int: return GL_INT;
            case ShaderDataType::Int2: return GL_INT;
            case ShaderDataType::Int3: return GL_INT;
            case ShaderDataType::Int4: return GL_INT;
            case ShaderDataType::Bool: return GL_BOOL;
            default: return GL_FLOAT;
        }
    }

    void OpenGLVertexArray::AddVertexBuffer(std::unique_ptr<VertexBuffer> vertexBuffer) {
        Bind();
        vertexBuffer->Bind();

        // Need access to layout - we assume VertexBuffer implementation stores a BufferLayout by downcast
        // For now, user sets attributes externally. We will not auto-config attributes here.
        // Simple default: enable attribute 0 as vec3 if size fits.
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (const void*)0);

        m_VertexBuffers.push_back(std::move(vertexBuffer));
    }

    void OpenGLVertexArray::SetIndexBuffer(std::unique_ptr<IndexBuffer> indexBuffer) {
        Bind();
        indexBuffer->Bind();
        m_IndexBuffer = std::move(indexBuffer);
    }

}
