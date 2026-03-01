// Renderer/Texture.h
#pragma once
#include <cstdint>
#include <string>
#include <memory>

namespace Engine {

    enum class TextureFormat {
        None = 0,
        R8, RGB8, RGBA8,
        SRGB, SRGBA,
        Depth24Stencil8,
        // Có thể thêm format khác
    };

    enum class TextureWrap {
        Repeat, MirroredRepeat, ClampToEdge, ClampToBorder
    };

    enum class TextureFilter {
        Nearest, Linear, NearestMipmapNearest, LinearMipmapNearest,
        NearestMipmapLinear, LinearMipmapLinear
    };

    struct TextureSpecification {
        uint32_t Width = 1;
        uint32_t Height = 1;
        TextureFormat Format = TextureFormat::RGBA8;
        TextureWrap WrapS = TextureWrap::Repeat;
        TextureWrap WrapT = TextureWrap::Repeat;
        TextureFilter MinFilter = TextureFilter::Linear;
        TextureFilter MagFilter = TextureFilter::Linear;
        bool GenerateMips = true;
    };

    class Texture2D {
    public:
        virtual ~Texture2D() = default;
        
        virtual void Bind(uint32_t slot = 0) const = 0;
        virtual void Unbind() const = 0;
        
        virtual void SetData(const void* data, uint32_t size) = 0;
        virtual void SetData(const void* data, uint32_t width, uint32_t height) = 0;
        
        virtual uint32_t GetWidth() const = 0;
        virtual uint32_t GetHeight() const = 0;
        virtual uint32_t GetHandle() const = 0;  // For debug
        
        virtual const TextureSpecification& GetSpecification() const = 0;
        
        // Factories
        static std::unique_ptr<Texture2D> Create(const TextureSpecification& spec);
        static std::unique_ptr<Texture2D> Create(const std::string& path);
    };
}