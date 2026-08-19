#pragma once
#include "Renderer/Framebuffer.h"

namespace Engine {

    class OpenGLFramebuffer : public Framebuffer {
    public:
        OpenGLFramebuffer(const FramebufferSpecification& spec);
        virtual ~OpenGLFramebuffer();

        void Bind() const override;
        void Unbind() const override;

        void Resize(uint32_t width, uint32_t height) override;
        inline int GetColorAttachmentRendererID() const override { return m_ColorAttachment; }
        inline const FramebufferSpecification& GetSpecification() const override { return m_Spec; }

    private:
        uint32_t m_RendererID = 0;
        uint32_t m_ColorAttachment = 0;
        uint32_t m_DepthStencilAttachment = 0;
        FramebufferSpecification m_Spec;
    };

}