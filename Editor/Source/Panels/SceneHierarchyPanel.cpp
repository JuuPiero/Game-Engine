#include "Panels/SceneHierarchyPanel.h"
#include "Scene/Scene.h"
#include "Scene/Components.h"
#include "Core/Log.h"
#include <imgui.h>

void SceneHierarchyPanel::SetContext(Engine::Scene* scene) {
    m_Scene = scene;
}

Engine::Entity SceneHierarchyPanel::OnImGuiRender(Engine::Entity selected) {
    ImGui::Begin("Hierarchy");

    Engine::Entity result = selected;
    Engine::Entity pendingDelete;

    if (m_Scene) {
        auto view = m_Scene->GetAllEntitiesWith<Engine::TagComponent>();
        for (auto handle : view) {
            Engine::Entity entity{ handle, m_Scene };
            const std::string& name = entity.GetComponent<Engine::TagComponent>().Tag;

            ImGui::PushID((int)entity.GetID());

            bool isSelected = (entity == result);
            if (ImGui::Selectable(name.c_str(), isSelected)) {
                result = entity;
            }

            if (ImGui::BeginPopupContextItem()) {
                if (ImGui::MenuItem("Delete Entity")) {
                    pendingDelete = entity;
                }
                ImGui::EndPopup();
            }

            ImGui::PopID();
        }
    }

    ImGui::Separator();
    if (ImGui::Button("+ Add Entity", ImVec2(-1, 0)) && m_Scene) {
        Engine::Entity entity = m_Scene->CreateEntity("Entity");
        result = entity;
        Engine::Log::Info("Created entity '" + entity.GetComponent<Engine::TagComponent>().Tag + "'");
    }

    if (ImGui::BeginPopupContextWindow(nullptr, ImGuiPopupFlags_MouseButtonRight | ImGuiPopupFlags_NoOpenOverItems)) {
        if (ImGui::MenuItem("Create Empty Entity") && m_Scene) {
            result = m_Scene->CreateEntity("Entity");
        }
        ImGui::EndPopup();
    }

    ImGui::End();

    if (pendingDelete && m_Scene) {
        std::string name = pendingDelete.GetComponent<Engine::TagComponent>().Tag;
        bool wasSelected = (result == pendingDelete);
        m_Scene->DestroyEntity(pendingDelete);
        Engine::Log::Info("Deleted entity '" + name + "'");
        if (wasSelected) result = {};
    }

    return result;
}
