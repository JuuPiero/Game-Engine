// Renderer/Texture.cpp
#include "Renderer/Texture.h"
#include "Renderer/OpenGL/OpenGLTexture.h"

namespace Engine {

    std::unique_ptr<Texture2D> Texture2D::Create(const TextureSpecification& spec) {
        return std::make_unique<OpenGLTexture2D>(spec);
    }

    std::unique_ptr<Texture2D> Texture2D::Create(const std::string& path) {
        return std::make_unique<OpenGLTexture2D>(path);
    }

}
