#pragma once
#include <cstdint>
#include <memory>

namespace Engine {

    struct FramebufferSpecification {
        uint32_t Width = 0, Height = 0;
        bool SwapChainTarget = false; // for default framebuffer
        // Add more spec fields (attachments, samples, format) later
    };

    class Framebuffer {
    public:
        virtual ~Framebuffer() = default;
        virtual void Bind() const = 0;
        virtual void Unbind() const = 0;

        virtual void Resize(uint32_t width, uint32_t height) = 0;
        virtual int GetColorAttachmentRendererID() const = 0;
        virtual const FramebufferSpecification& GetSpecification() const = 0;

        static std::unique_ptr<Framebuffer> Create(const FramebufferSpecification& spec);
    };

}