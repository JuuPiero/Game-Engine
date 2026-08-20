#pragma once
#include "Scene/SceneCamera.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <string>

namespace Engine {

    struct TagComponent {
        std::string Tag;

        TagComponent() = default;
        TagComponent(const TagComponent&) = default;
        TagComponent(const std::string& tag) : Tag(tag) {}
    };

    struct TransformComponent {
        glm::vec3 Translation{ 0.0f, 0.0f, 0.0f };
        glm::vec3 Rotation{ 0.0f, 0.0f, 0.0f };   // degrees; only Z is used until a 3D renderer exists
        glm::vec3 Scale{ 1.0f, 1.0f, 1.0f };

        TransformComponent() = default;
        TransformComponent(const TransformComponent&) = default;
        TransformComponent(const glm::vec3& translation) : Translation(translation) {}

        glm::mat4 GetTransform() const {
            glm::mat4 rotation = glm::rotate(glm::mat4(1.0f), glm::radians(Rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
            return glm::translate(glm::mat4(1.0f), Translation) * rotation * glm::scale(glm::mat4(1.0f), Scale);
        }
    };

    struct SpriteRendererComponent {
        glm::vec4 Color{ 1.0f, 1.0f, 1.0f, 1.0f };
        std::string Texture; // path to an image asset; empty means flat-colored

        SpriteRendererComponent() = default;
        SpriteRendererComponent(const SpriteRendererComponent&) = default;
        SpriteRendererComponent(const glm::vec4& color) : Color(color) {}
    };

    struct CircleRendererComponent {
        glm::vec4 Color{ 1.0f, 1.0f, 1.0f, 1.0f };
        float Thickness = 1.0f;
        float Fade = 0.005f;

        CircleRendererComponent() = default;
        CircleRendererComponent(const CircleRendererComponent&) = default;
        CircleRendererComponent(const glm::vec4& color) : Color(color) {}
    };

    struct CameraComponent {
        SceneCamera Camera;
        bool Primary = true;           // scenes may hold multiple cameras; this one drives Play-mode rendering
        bool FixedAspectRatio = false; // if true, Scene::OnViewportResize won't touch this camera's aspect

        CameraComponent() = default;
        CameraComponent(const CameraComponent&) = default;
    };

    // A script from a hot-reloadable module (see Scripting/ScriptEngine.h), referenced
    // by class name rather than bound at compile time like NativeScriptComponent.
    // Instance/DestroyInstance are opaque (void*) here to avoid pulling in
    // ScriptableEntity.h; Scene casts them back when driving the script lifecycle.
    struct ScriptComponent {
        std::string ClassName;
        void* Instance = nullptr;
        void (*DestroyInstance)(void*) = nullptr;

        ScriptComponent() = default;
        ScriptComponent(const ScriptComponent&) = default;
        ScriptComponent(const std::string& className) : ClassName(className) {}
    };

    struct Rigidbody2DComponent {
        enum class BodyType { Static = 0, Dynamic, Kinematic };
        BodyType Type = BodyType::Static;
        bool FixedRotation = false;

        // Opaque b2Body*, valid only between Scene::OnPhysicsStart/OnPhysicsStop.
        void* RuntimeBody = nullptr;

        Rigidbody2DComponent() = default;
        Rigidbody2DComponent(const Rigidbody2DComponent&) = default;
    };

    struct BoxCollider2DComponent {
        glm::vec2 Offset{ 0.0f, 0.0f };
        glm::vec2 Size{ 0.5f, 0.5f }; // half-extents

        float Density = 1.0f;
        float Friction = 0.5f;
        float Restitution = 0.0f;
        float RestitutionThreshold = 0.5f;

        // Opaque b2Fixture*, valid only between Scene::OnPhysicsStart/OnPhysicsStop.
        void* RuntimeFixture = nullptr;

        BoxCollider2DComponent() = default;
        BoxCollider2DComponent(const BoxCollider2DComponent&) = default;
    };

    struct CircleCollider2DComponent {
        glm::vec2 Offset{ 0.0f, 0.0f };
        float Radius = 0.5f;

        float Density = 1.0f;
        float Friction = 0.5f;
        float Restitution = 0.0f;
        float RestitutionThreshold = 0.5f;

        // Opaque b2Fixture*, valid only between Scene::OnPhysicsStart/OnPhysicsStop.
        void* RuntimeFixture = nullptr;

        CircleCollider2DComponent() = default;
        CircleCollider2DComponent(const CircleCollider2DComponent&) = default;
    };

}
