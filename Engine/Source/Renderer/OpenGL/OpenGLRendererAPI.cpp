// Renderer/OpenGL/OpenGLRendererAPI.cpp
#include "Renderer/OpenGL/OpenGLRendererAPI.h"
#include <glad/gl.h>

namespace Engine {

    void OpenGLRendererAPI::Init() {
        // Enable depth test and blending by default
        
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }

    void OpenGLRendererAPI::Shutdown() {
        // Nothing specific for now
    }

    void OpenGLRendererAPI::SetClearColor(const float color[4]) {
        glClearColor(color[0], color[1], color[2], color[3]);
    }

    void OpenGLRendererAPI::Clear() {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void OpenGLRendererAPI::DrawIndexed(uint32_t count, uint32_t startIndex, int32_t vertexOffset) {
        (void)startIndex; (void)vertexOffset;
        glDrawElements(GL_TRIANGLES, (GLsizei)count, GL_UNSIGNED_INT, nullptr);
    }

    void OpenGLRendererAPI::DrawArrays(uint32_t count, uint32_t first) {
        glDrawArrays(GL_TRIANGLES, (GLint)first, (GLsizei)count);
    }

    void OpenGLRendererAPI::SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
        glViewport((GLint)x, (GLint)y, (GLsizei)width, (GLsizei)height);
    }

}
