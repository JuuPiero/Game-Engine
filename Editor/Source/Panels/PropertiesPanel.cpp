#include "Panels/PropertiesPanel.h"
#include "Scene/Scene.h"
#include "Scene/Components.h"
#include "Scene/ScriptableEntity.h"
#include "Scripting/ScriptEngine.h"
#include <imgui.h>
#include <cstring>
#include <cstdint>
#include <typeinfo>

void PropertiesPanel::SetContext(Engine::Scene* scene) {
    m_Scene = scene;
}

// Mirrors a component in a collapsible section with a "..." menu to remove it.
// T must not be TagComponent/TransformComponent (those are mandatory, no remove option).
template<typename T, typename UIFunc>
static void DrawComponent(const char* label, Engine::Entity entity, UIFunc uiFunc) {
    if (!entity.HasComponent<T>()) return;

    ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_AllowItemOverlap |
                               ImGuiTreeNodeFlags_Framed | ImGuiTreeNodeFlags_SpanAvailWidth;
    bool open = ImGui::TreeNodeEx((void*)(uintptr_t)typeid(T).hash_code(), flags, "%s", label);

    ImGui::SameLine(ImGui::GetContentRegionAvail().x - 20.0f);
    bool removeRequested = false;
    if (ImGui::Button("...", ImVec2(20, 0))) {
        ImGui::OpenPopup("ComponentSettings");
    }
    if (ImGui::BeginPopup("ComponentSettings")) {
        if (ImGui::MenuItem("Remove component")) removeRequested = true;
        ImGui::EndPopup();
    }

    if (open) {
        auto& component = entity.GetComponent<T>();
        uiFunc(component);
        ImGui::TreePop();
    }

    if (removeRequested) entity.RemoveComponent<T>();
}

static void DrawAddComponentMenu(Engine::Entity entity) {
    if (ImGui::Button("+ Add Component", ImVec2(-1, 0))) {
        ImGui::OpenPopup("AddComponentPopup");
    }

    if (ImGui::BeginPopup("AddComponentPopup")) {
        if (!entity.HasComponent<Engine::SpriteRendererComponent>() && ImGui::MenuItem("Sprite Renderer")) {
            entity.AddComponent<Engine::SpriteRendererComponent>();
        }
        if (!entity.HasComponent<Engine::CircleRendererComponent>() && ImGui::MenuItem("Circle Renderer")) {
            entity.AddComponent<Engine::CircleRendererComponent>();
        }
        if (!entity.HasComponent<Engine::CameraComponent>() && ImGui::MenuItem("Camera")) {
            entity.AddComponent<Engine::CameraComponent>();
        }
        if (!entity.HasComponent<Engine::Rigidbody2DComponent>() && ImGui::MenuItem("Rigidbody 2D")) {
            entity.AddComponent<Engine::Rigidbody2DComponent>();
        }
        if (!entity.HasComponent<Engine::BoxCollider2DComponent>() && ImGui::MenuItem("Box Collider 2D")) {
            entity.AddComponent<Engine::BoxCollider2DComponent>();
        }
        if (!entity.HasComponent<Engine::CircleCollider2DComponent>() && ImGui::MenuItem("Circle Collider 2D")) {
            entity.AddComponent<Engine::CircleCollider2DComponent>();
        }
        if (!entity.HasComponent<Engine::ScriptComponent>() && ImGui::MenuItem("Script (Hot-Reloadable)")) {
            entity.AddComponent<Engine::ScriptComponent>();
        }
        ImGui::EndPopup();
    }
}

void PropertiesPanel::OnImGuiRender(Engine::Entity selected) {
    ImGui::Begin("Inspector");

    if (!selected) {
        ImGui::TextDisabled("<no selection>");
        ImGui::End();
        return;
    }

    // Tag (name)
    auto& tag = selected.GetComponent<Engine::TagComponent>().Tag;
    char nameBuffer[256];
    strncpy(nameBuffer, tag.c_str(), sizeof(nameBuffer) - 1);
    nameBuffer[sizeof(nameBuffer) - 1] = '\0';
    if (ImGui::InputText("Name", nameBuffer, sizeof(nameBuffer))) {
        tag = nameBuffer;
    }

    ImGui::Separator();

    // Transform is mandatory: no remove option, always shown.
    if (ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen)) {
        auto& transform = selected.GetComponent<Engine::TransformComponent>();
        ImGui::DragFloat3("Position", &transform.Translation.x, 0.05f);
        ImGui::DragFloat3("Rotation", &transform.Rotation.x, 0.5f);
        ImGui::DragFloat3("Scale", &transform.Scale.x, 0.05f);
    }

    DrawComponent<Engine::SpriteRendererComponent>("Sprite Renderer", selected, [](auto& sprite) {
        ImGui::ColorEdit4("Color", &sprite.Color.x);

        ImGui::Text("Texture:");
        ImGui::SameLine();
        ImGui::TextDisabled("%s", sprite.Texture.empty() ? "<none>" : sprite.Texture.c_str());

        ImGui::Button(sprite.Texture.empty() ? "Drop texture here" : "Replace texture", ImVec2(-1, 32));
        if (ImGui::BeginDragDropTarget()) {
            if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("CONTENT_BROWSER_ITEM")) {
                sprite.Texture = std::string((const char*)payload->Data);
            }
            ImGui::EndDragDropTarget();
        }
        if (!sprite.Texture.empty() && ImGui::Button("Clear Texture")) {
            sprite.Texture.clear();
        }
    });

    DrawComponent<Engine::CircleRendererComponent>("Circle Renderer", selected, [](auto& circle) {
        ImGui::ColorEdit4("Color", &circle.Color.x);
        ImGui::DragFloat("Thickness", &circle.Thickness, 0.025f, 0.0f, 1.0f);
        ImGui::DragFloat("Fade", &circle.Fade, 0.00025f, 0.0f, 1.0f);
    });

    DrawComponent<Engine::CameraComponent>("Camera", selected, [](auto& cameraComponent) {
        ImGui::Checkbox("Primary", &cameraComponent.Primary);
        ImGui::Checkbox("Fixed Aspect Ratio", &cameraComponent.FixedAspectRatio);

        float size = cameraComponent.Camera.GetOrthographicSize();
        if (ImGui::DragFloat("Size", &size, 0.1f, 0.1f, 1000.0f)) {
            cameraComponent.Camera.SetOrthographicSize(size);
        }
        float nearClip = cameraComponent.Camera.GetOrthographicNearClip();
        if (ImGui::DragFloat("Near", &nearClip, 0.1f)) {
            cameraComponent.Camera.SetOrthographicNearClip(nearClip);
        }
        float farClip = cameraComponent.Camera.GetOrthographicFarClip();
        if (ImGui::DragFloat("Far", &farClip, 0.1f)) {
            cameraComponent.Camera.SetOrthographicFarClip(farClip);
        }
    });

    DrawComponent<Engine::Rigidbody2DComponent>("Rigidbody 2D", selected, [](auto& rb) {
        const char* typeNames[] = { "Static", "Dynamic", "Kinematic" };
        int currentType = (int)rb.Type;
        if (ImGui::Combo("Body Type", &currentType, typeNames, 3)) {
            rb.Type = (Engine::Rigidbody2DComponent::BodyType)currentType;
        }
        ImGui::Checkbox("Fixed Rotation", &rb.FixedRotation);
    });

    DrawComponent<Engine::BoxCollider2DComponent>("Box Collider 2D", selected, [](auto& bc) {
        ImGui::DragFloat2("Offset", &bc.Offset.x, 0.01f);
        ImGui::DragFloat2("Size", &bc.Size.x, 0.01f);
        ImGui::DragFloat("Density", &bc.Density, 0.01f, 0.0f, 1.0f);
        ImGui::DragFloat("Friction", &bc.Friction, 0.01f, 0.0f, 1.0f);
        ImGui::DragFloat("Restitution", &bc.Restitution, 0.01f, 0.0f, 1.0f);
        ImGui::DragFloat("Restitution Threshold", &bc.RestitutionThreshold, 0.01f, 0.0f);
    });

    DrawComponent<Engine::CircleCollider2DComponent>("Circle Collider 2D", selected, [](auto& cc) {
        ImGui::DragFloat2("Offset", &cc.Offset.x, 0.01f);
        ImGui::DragFloat("Radius", &cc.Radius, 0.01f, 0.0f);
        ImGui::DragFloat("Density", &cc.Density, 0.01f, 0.0f, 1.0f);
        ImGui::DragFloat("Friction", &cc.Friction, 0.01f, 0.0f, 1.0f);
        ImGui::DragFloat("Restitution", &cc.Restitution, 0.01f, 0.0f, 1.0f);
        ImGui::DragFloat("Restitution Threshold", &cc.RestitutionThreshold, 0.01f, 0.0f);
    });

    DrawComponent<Engine::ScriptComponent>("Script (Hot-Reloadable)", selected, [](auto& sc) {
        if (!sc.ClassName.empty() && !Engine::ScriptEngine::IsClassKnown(sc.ClassName)) {
            ImGui::TextColored(ImVec4(1.0f, 0.55f, 0.3f, 1.0f), "Class not found: %s", sc.ClassName.c_str());
            ImGui::TextDisabled("Build/Reload Scripts, or pick a different class below.");
        }

        const auto& available = Engine::ScriptEngine::GetAvailableScripts();
        std::string preview = sc.ClassName.empty() ? "<none>" : sc.ClassName;
        if (ImGui::BeginCombo("Class", preview.c_str())) {
            for (auto& name : available) {
                bool isSelected = (name == sc.ClassName);
                if (ImGui::Selectable(name.c_str(), isSelected)) {
                    sc.ClassName = name;
                }
            }
            ImGui::EndCombo();
        }
        if (available.empty()) {
            ImGui::TextDisabled("No script classes available - build the GameScripts target.");
        }
    });

    if (selected.HasComponent<Engine::NativeScriptComponent>()) {
        auto& nsc = selected.GetComponent<Engine::NativeScriptComponent>();
        ImGui::Separator();
        ImGui::TextDisabled("Native Script (C++, bound in code): %s", nsc.ScriptName.c_str());
    }

    ImGui::Separator();
    DrawAddComponentMenu(selected);

    ImGui::End();
}
