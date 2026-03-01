// Renderer/OpenGL/OpenGLBuffer.cpp
#define GLAD_GL_IMPLEMENTATION
#include "Renderer/OpenGL/OpenGLBuffer.h"
#include <glad/gl.h>
#include <cstring>

namespace Engine {

    OpenGLVertexBuffer::OpenGLVertexBuffer(uint32_t size, const void* data)
        : m_Size(size) {
        glGenBuffers(1, &m_RendererID);
        glBindBuffer(GL_ARRAY_BUFFER, m_RendererID);
        glBufferData(GL_ARRAY_BUFFER, size, data, GL_DYNAMIC_DRAW);
    }

    OpenGLVertexBuffer::~OpenGLVertexBuffer() {
        glDeleteBuffers(1, &m_RendererID);
    }

    void OpenGLVertexBuffer::Bind() const { glBindBuffer(GL_ARRAY_BUFFER, m_RendererID); }
    void OpenGLVertexBuffer::Unbind() const { glBindBuffer(GL_ARRAY_BUFFER, 0); }

    void OpenGLVertexBuffer::SetData(const void* data, uint32_t size, uint32_t offset) {
        glBindBuffer(GL_ARRAY_BUFFER, m_RendererID);
        if (offset == 0 && size == m_Size) {
            glBufferSubData(GL_ARRAY_BUFFER, 0, size, data);
        } else {
            // If new size different, reallocate
            if (size > m_Size) {
                m_Size = size;
                glBufferData(GL_ARRAY_BUFFER, m_Size, data, GL_DYNAMIC_DRAW);
            } else {
                glBufferSubData(GL_ARRAY_BUFFER, offset, size, data);
            }
        }
    }

    void OpenGLVertexBuffer::Resize(uint32_t newSize) {
        m_Size = newSize;
        glBindBuffer(GL_ARRAY_BUFFER, m_RendererID);
        glBufferData(GL_ARRAY_BUFFER, m_Size, nullptr, GL_DYNAMIC_DRAW);
    }

    OpenGLIndexBuffer::OpenGLIndexBuffer(const uint32_t* indices, uint32_t count)
        : m_Count(count) {
        glGenBuffers(1, &m_RendererID);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_RendererID);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(uint32_t), indices, GL_STATIC_DRAW);
    }

    OpenGLIndexBuffer::~OpenGLIndexBuffer() {
        glDeleteBuffers(1, &m_RendererID);
    }

    void OpenGLIndexBuffer::Bind() const { glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_RendererID); }
    void OpenGLIndexBuffer::Unbind() const { glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); }

    void OpenGLIndexBuffer::SetData(const void* data, uint32_t count) {
        m_Count = count;
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_RendererID);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_Count * sizeof(uint32_t), data, GL_STATIC_DRAW);
    }

}
