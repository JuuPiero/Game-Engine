#pragma once
#include "Application.h"
#include "Renderer/Framebuffer.h"
#include "Renderer/OrthographicCamera.h"
#include "Scene/Entity.h"
#include "Panels/SceneHierarchyPanel.h"
#include "Panels/PropertiesPanel.h"
#include "Panels/ConsolePanel.h"
#include "Panels/ContentBrowserPanel.h"
#include "RecentProjects.h"
#include <memory>
#include <string>
#include <vector>

namespace Engine { class KeyPressedEvent; }

class EditorLayer : public Engine::Application {
public:
    EditorLayer();
    ~EditorLayer() override = default;

    void OnCreate() override;
    void OnUpdate(float deltaTime) override;
    void OnDestroy() override;
    void OnEvent(Engine::Event& e) override;

protected:
    void ConfigureWindow(Engine::WindowProps& props) override;

private:
    enum class SceneState { Edit = 0, Play = 1 };
    enum class AppState { Hub = 0, Editor = 1 };

    // Hub (project picker)
    void DrawHub();
    void CreateProject();
    void OpenProjectDialog();
    void OpenProjectFromPath(const std::string& path);
    void CloseProject();

    void NewScene();
    void PopulateDefaultEntities();
    void DrawMenuBar();
    void DrawToolbar();
    void DrawSceneView();
    void DrawGameView();
    void RenderSceneEntities(const glm::mat4& viewProjection);
    void DrawGizmo();
    void UpdateCameraProjection();
    void OnScenePlay();
    void OnSceneStop();
    bool OnKeyPressed(Engine::KeyPressedEvent& e);
    void OnFilesDropped(const std::vector<std::string>& files);
    void DuplicateSelectedEntity();
    void SaveScene();

    std::unique_ptr<Engine::Framebuffer> m_SceneFramebuffer;
    std::unique_ptr<Engine::Framebuffer> m_GameFramebuffer;
    std::unique_ptr<Engine::Scene> m_Scene;
    std::unique_ptr<Engine::OrthographicCamera> m_EditorCamera;

    SceneHierarchyPanel m_HierarchyPanel;
    PropertiesPanel m_PropertiesPanel;
    ConsolePanel m_ConsolePanel;
    ContentBrowserPanel m_ContentBrowserPanel;

    Engine::Entity m_SelectedEntity;
    SceneState m_SceneState = SceneState::Edit;
    AppState m_AppState = AppState::Hub;

    std::vector<RecentProjectEntry> m_RecentProjects;
    char m_NewProjectName[128] = "MyProject";
    std::string m_NewProjectLocation;
    bool m_OpenNewProjectPopup = false;

    // Cached image rect from the last viewport draw, used to position the gizmo overlay.
    float m_ViewportImageX = 0.0f, m_ViewportImageY = 0.0f;
    float m_ViewportImageW = 0.0f, m_ViewportImageH = 0.0f;

    int m_GizmoOperation = 0; // cast to ImGuizmo::OPERATION in the .cpp; -1 means "no gizmo"

    float m_ViewportAspect = 16.0f / 9.0f;
    float m_ZoomLevel = 5.0f;
    bool m_ViewportHovered = false;
    bool m_DockLayoutInitialized = false;
};
