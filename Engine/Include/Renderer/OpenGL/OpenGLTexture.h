// Renderer/OpenGL/OpenGLTexture.h
#pragma once
#include "Renderer/Texture.h"
#include <string>

namespace Engine {

    class OpenGLTexture2D : public Texture2D {
    public:
        OpenGLTexture2D(const TextureSpecification& spec);
        OpenGLTexture2D(const std::string& path);
        ~OpenGLTexture2D();

        void Bind(uint32_t slot = 0) const override;
        void Unbind() const override;

        void SetData(const void* data, uint32_t size) override;
        void SetData(const void* data, uint32_t width, uint32_t height) override;

        uint32_t GetWidth() const override { return m_Spec.Width; }
        uint32_t GetHeight() const override { return m_Spec.Height; }
        uint32_t GetHandle() const override { return m_RendererID; }

        const TextureSpecification& GetSpecification() const override { return m_Spec; }

    private:
        uint32_t m_RendererID = 0;
        TextureSpecification m_Spec;
    };

}
