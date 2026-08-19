#pragma once
#include <glm/glm.hpp>
#include <cstdint>

namespace Engine {

    // 2D-first camera used by CameraComponent. Only orthographic projection exists
    // today; a perspective mode can be added later (e.g. SetPerspective(...)) without
    // changing GetProjection()/SetViewportSize() callers.
    class SceneCamera {
    public:
        SceneCamera();

        void SetOrthographic(float size, float nearClip, float farClip);
        void SetViewportSize(uint32_t width, uint32_t height);

        float GetOrthographicSize() const { return m_OrthographicSize; }
        void SetOrthographicSize(float size) { m_OrthographicSize = size; RecalculateProjection(); }

        float GetOrthographicNearClip() const { return m_OrthographicNear; }
        void SetOrthographicNearClip(float nearClip) { m_OrthographicNear = nearClip; RecalculateProjection(); }

        float GetOrthographicFarClip() const { return m_OrthographicFar; }
        void SetOrthographicFarClip(float farClip) { m_OrthographicFar = farClip; RecalculateProjection(); }

        const glm::mat4& GetProjection() const { return m_Projection; }

    private:
        void RecalculateProjection();

        glm::mat4 m_Projection{ 1.0f };

        float m_OrthographicSize = 10.0f;
        float m_OrthographicNear = -1.0f, m_OrthographicFar = 1.0f;
        float m_AspectRatio = 1.0f;
    };

}
