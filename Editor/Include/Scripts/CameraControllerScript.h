#pragma once
#include "Scene/ScriptableEntity.h"
#include "Scene/Components.h"
#include "Core/Input.h"
#include <GLFW/glfw3.h>

// Demo native script: WASD pans the entity it's attached to while the scene is
// Playing. Shows how gameplay behaviour attaches to an entity in C++ (via
// NativeScriptComponent::Bind<T>()) instead of a separate scripting language —
// the same shape as a Unity MonoBehaviour, resolved at compile time.
class CameraControllerScript : public Engine::ScriptableEntity {
protected:
    void OnUpdate(float deltaTime) override {
        auto& transform = GetComponent<Engine::TransformComponent>();
        float speed = 5.0f * deltaTime;

        if (Engine::Input::IsKeyPressed(GLFW_KEY_A)) transform.Translation.x -= speed;
        if (Engine::Input::IsKeyPressed(GLFW_KEY_D)) transform.Translation.x += speed;
        if (Engine::Input::IsKeyPressed(GLFW_KEY_W)) transform.Translation.y += speed;
        if (Engine::Input::IsKeyPressed(GLFW_KEY_S)) transform.Translation.y -= speed;
    }
};
