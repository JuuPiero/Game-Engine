// Renderer/OpenGL/OpenGLTexture.cpp
#include "Renderer/OpenGL/OpenGLTexture.h"
#include <glad/gl.h>
#define STB_IMAGE_IMPLEMENTATION
#include "../../../Vendor/stb/include/stb_image.h"
#include <iostream>

namespace Engine {

    static GLenum TextureFormatToGL(TextureFormat format) {
        switch (format) {
            case TextureFormat::RGBA8: return GL_RGBA8;
            case TextureFormat::RGB8: return GL_RGB8;
            default: return GL_RGBA8;
        }
    }

    OpenGLTexture2D::OpenGLTexture2D(const TextureSpecification& spec)
        : m_Spec(spec) {
        glGenTextures(1, &m_RendererID);
        glBindTexture(GL_TEXTURE_2D, m_RendererID);
        glTexImage2D(GL_TEXTURE_2D, 0, TextureFormatToGL(m_Spec.Format), m_Spec.Width, m_Spec.Height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    OpenGLTexture2D::OpenGLTexture2D(const std::string& path) {
        int width, height, channels;
        stbi_set_flip_vertically_on_load(1);
        unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 4);
        if (!data) {
            std::cerr << "Failed to load texture: " << path << std::endl;
            m_Spec = {};
            return;
        }
        m_Spec.Width = (uint32_t)width;
        m_Spec.Height = (uint32_t)height;
        m_Spec.Format = TextureFormat::RGBA8;

        glGenTextures(1, &m_RendererID);
        glBindTexture(GL_TEXTURE_2D, m_RendererID);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        stbi_image_free(data);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    OpenGLTexture2D::~OpenGLTexture2D() {
        glDeleteTextures(1, &m_RendererID);
    }

    void OpenGLTexture2D::Bind(uint32_t slot) const {
        glActiveTexture(GL_TEXTURE0 + slot);
        glBindTexture(GL_TEXTURE_2D, m_RendererID);
    }

    void OpenGLTexture2D::Unbind() const { glBindTexture(GL_TEXTURE_2D, 0); }

    void OpenGLTexture2D::SetData(const void* data, uint32_t size) {
        glBindTexture(GL_TEXTURE_2D, m_RendererID);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, m_Spec.Width, m_Spec.Height, GL_RGBA, GL_UNSIGNED_BYTE, data);
    }

    void OpenGLTexture2D::SetData(const void* data, uint32_t width, uint32_t height) {
        m_Spec.Width = width; m_Spec.Height = height;
        glBindTexture(GL_TEXTURE_2D, m_RendererID);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    }

}
