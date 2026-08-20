#include <glad/gl.h> // must precede any header that transitively includes <GLFW/glfw3.h>
#include "EditorLayer.h"
#include "Renderer/Renderer2D.h"
#include "Scene/Components.h"
#include "Scene/ScriptableEntity.h"
#include "Scene/SceneSerializer.h"
#include "Scripts/CameraControllerScript.h"
#include "Project/Project.h"
#include "Utils/PlatformUtils.h"
#include "Scripting/ScriptEngine.h"
#include "BuildConfig.h"
#include "Core/Log.h"
#include "Core/Input.h"
#include <imgui.h>
#include <imgui_internal.h>
#include <ImGuizmo.h>
#include <glm/gtc/type_ptr.hpp>
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>

EditorLayer::EditorLayer() {
    m_GizmoOperation = ImGuizmo::OPERATION::TRANSLATE;
}

void EditorLayer::ConfigureWindow(Engine::WindowProps& props) {
    props.Title = "BoThanhViDai Editor";
}

void EditorLayer::PopulateDefaultEntities() {
    // Static ground the falling shapes land on.
    Engine::Entity ground = m_Scene->CreateEntity("Ground");
    auto& groundTransform = ground.GetComponent<Engine::TransformComponent>();
    groundTransform.Translation = { 0.0f, -2.0f, 0.0f };
    groundTransform.Scale = { 6.0f, 1.0f, 1.0f };
    ground.AddComponent<Engine::SpriteRendererComponent>(glm::vec4(0.3f, 0.6f, 0.3f, 1.0f));
    ground.AddComponent<Engine::Rigidbody2DComponent>();
    ground.AddComponent<Engine::BoxCollider2DComponent>();

    // Dynamic box: falls and lands on the ground once you press Play.
    Engine::Entity box = m_Scene->CreateEntity("Falling Box");
    box.GetComponent<Engine::TransformComponent>().Translation = { -0.7f, 2.0f, 0.0f };
    box.AddComponent<Engine::SpriteRendererComponent>(glm::vec4(0.8f, 0.2f, 0.2f, 1.0f));
    auto& boxRb = box.AddComponent<Engine::Rigidbody2DComponent>();
    boxRb.Type = Engine::Rigidbody2DComponent::BodyType::Dynamic;
    box.AddComponent<Engine::BoxCollider2DComponent>();

    // Dynamic ball, same idea via CircleRenderer + CircleCollider2D.
    Engine::Entity ball = m_Scene->CreateEntity("Falling Ball");
    ball.GetComponent<Engine::TransformComponent>().Translation = { 0.9f, 3.2f, 0.0f };
    ball.AddComponent<Engine::CircleRendererComponent>(glm::vec4(0.9f, 0.8f, 0.2f, 1.0f));
    auto& ballRb = ball.AddComponent<Engine::Rigidbody2DComponent>();
    ballRb.Type = Engine::Rigidbody2DComponent::BodyType::Dynamic;
    ball.AddComponent<Engine::CircleCollider2DComponent>();
    // Demo of the hot-reloadable script module: pulses the ball's scale while falling.
    ball.AddComponent<Engine::ScriptComponent>("PulseScript");

    // Unity-like "Main Camera" entity; used to render the scene while Playing.
    // Bound to a native C++ script (WASD pan) to demonstrate the scripting hook.
    Engine::Entity camera = m_Scene->CreateEntity("Main Camera");
    camera.AddComponent<Engine::CameraComponent>();
    camera.AddComponent<Engine::NativeScriptComponent>().Bind<CameraControllerScript>();
}

static void RefreshSceneContext(Engine::Scene* scene, Engine::Framebuffer* gameFramebuffer,
                                 SceneHierarchyPanel& hierarchy, PropertiesPanel& properties) {
    hierarchy.SetContext(scene);
    properties.SetContext(scene);
    if (gameFramebuffer) {
        // The Game view's size drives CameraComponent aspect ratios, not the Scene view's
        // (the Scene view is the free editor camera and never uses CameraComponent).
        const auto& spec = gameFramebuffer->GetSpecification();
        scene->OnViewportResize(spec.Width, spec.Height);
    }
}

void EditorLayer::NewScene() {
    if (m_SceneState == SceneState::Play) OnSceneStop();

    m_Scene = std::make_unique<Engine::Scene>();
    PopulateDefaultEntities();
    RefreshSceneContext(m_Scene.get(), m_GameFramebuffer.get(), m_HierarchyPanel, m_PropertiesPanel);

    m_SelectedEntity = {};
    Engine::Log::Info("Created new scene");
}

void EditorLayer::SaveScene() {
    auto project = Engine::Project::GetActive();
    if (!project) return;

    Engine::SceneSerializer serializer(m_Scene.get());
    serializer.Serialize(project->GetStartScenePath().string());
}

void EditorLayer::CreateProject() {
    if (strlen(m_NewProjectName) == 0 || m_NewProjectLocation.empty()) return;

    auto project = Engine::Project::New(m_NewProjectName, m_NewProjectLocation);
    if (!project) return;
    Engine::Project::SetActive(project);

    m_Scene = std::make_unique<Engine::Scene>();
    PopulateDefaultEntities();
    Engine::SceneSerializer serializer(m_Scene.get());
    serializer.Serialize(project->GetStartScenePath().string());

    RecentProjects::Add(project->GetConfig().Name, project->GetProjectFilePath().string());
    m_RecentProjects = RecentProjects::Load();

    m_SelectedEntity = {};
    RefreshSceneContext(m_Scene.get(), m_GameFramebuffer.get(), m_HierarchyPanel, m_PropertiesPanel);
    m_ContentBrowserPanel.SetRootDirectory(project->GetAssetsDirectory());

    m_AppState = AppState::Editor;
    Engine::Log::Info("Created project '" + project->GetConfig().Name + "' at " + project->GetProjectDirectory().string());
}

void EditorLayer::OpenProjectDialog() {
    std::string path = Engine::FileDialogs::OpenFile("Game Engine Project (*.gproj)\0*.gproj\0");
    if (!path.empty()) OpenProjectFromPath(path);
}

void EditorLayer::OpenProjectFromPath(const std::string& path) {
    auto project = Engine::Project::Load(path);
    if (!project) return;
    Engine::Project::SetActive(project);

    m_Scene = std::make_unique<Engine::Scene>();
    auto scenePath = project->GetStartScenePath();
    if (std::filesystem::exists(scenePath)) {
        Engine::SceneSerializer serializer(m_Scene.get());
        serializer.Deserialize(scenePath.string());
    } else {
        PopulateDefaultEntities();
    }

    RecentProjects::Add(project->GetConfig().Name, project->GetProjectFilePath().string());
    m_RecentProjects = RecentProjects::Load();

    m_SelectedEntity = {};
    RefreshSceneContext(m_Scene.get(), m_GameFramebuffer.get(), m_HierarchyPanel, m_PropertiesPanel);
    m_ContentBrowserPanel.SetRootDirectory(project->GetAssetsDirectory());

    m_AppState = AppState::Editor;
    Engine::Log::Info("Opened project '" + project->GetConfig().Name + "'");
}

void EditorLayer::CloseProject() {
    if (m_SceneState == SceneState::Play) OnSceneStop();

    Engine::Project::SetActive(nullptr);
    m_Scene.reset();
    m_SelectedEntity = {};
    m_HierarchyPanel.SetContext(nullptr);
    m_PropertiesPanel.SetContext(nullptr);
    m_ContentBrowserPanel.SetRootDirectory(std::filesystem::path());
    m_RecentProjects = RecentProjects::Load();
    m_AppState = AppState::Hub;
}

void EditorLayer::OnFilesDropped(const std::vector<std::string>& files) {
    if (m_AppState != AppState::Editor) return;
    if (!Engine::Project::GetActive()) return;

    for (auto& file : files) {
        m_ContentBrowserPanel.ImportFile(file);
    }
}

void EditorLayer::DuplicateSelectedEntity() {
    if (!m_SelectedEntity) return;

    const std::string& srcTag = m_SelectedEntity.GetComponent<Engine::TagComponent>().Tag;
    Engine::Entity copy = m_Scene->CreateEntity(srcTag + " (Copy)");
    copy.GetComponent<Engine::TransformComponent>() = m_SelectedEntity.GetComponent<Engine::TransformComponent>();

    if (m_SelectedEntity.HasComponent<Engine::SpriteRendererComponent>())
        copy.AddComponent<Engine::SpriteRendererComponent>(m_SelectedEntity.GetComponent<Engine::SpriteRendererComponent>());
    if (m_SelectedEntity.HasComponent<Engine::CircleRendererComponent>())
        copy.AddComponent<Engine::CircleRendererComponent>(m_SelectedEntity.GetComponent<Engine::CircleRendererComponent>());
    if (m_SelectedEntity.HasComponent<Engine::CameraComponent>())
        copy.AddComponent<Engine::CameraComponent>(m_SelectedEntity.GetComponent<Engine::CameraComponent>());
    if (m_SelectedEntity.HasComponent<Engine::Rigidbody2DComponent>()) {
        auto rb = m_SelectedEntity.GetComponent<Engine::Rigidbody2DComponent>();
        rb.RuntimeBody = nullptr;
        copy.AddComponent<Engine::Rigidbody2DComponent>(rb);
    }
    if (m_SelectedEntity.HasComponent<Engine::BoxCollider2DComponent>()) {
        auto bc = m_SelectedEntity.GetComponent<Engine::BoxCollider2DComponent>();
        bc.RuntimeFixture = nullptr;
        copy.AddComponent<Engine::BoxCollider2DComponent>(bc);
    }
    if (m_SelectedEntity.HasComponent<Engine::CircleCollider2DComponent>()) {
        auto cc = m_SelectedEntity.GetComponent<Engine::CircleCollider2DComponent>();
        cc.RuntimeFixture = nullptr;
        copy.AddComponent<Engine::CircleCollider2DComponent>(cc);
    }
    if (m_SelectedEntity.HasComponent<Engine::ScriptComponent>()) {
        copy.AddComponent<Engine::ScriptComponent>(m_SelectedEntity.GetComponent<Engine::ScriptComponent>().ClassName);
    }

    m_SelectedEntity = copy;
    Engine::Log::Info("Duplicated entity '" + srcTag + "'");
}

void EditorLayer::UpdateCameraProjection() {
    if (!m_EditorCamera) return;
    m_EditorCamera->SetProjection(-m_ViewportAspect * m_ZoomLevel, m_ViewportAspect * m_ZoomLevel,
                                   -m_ZoomLevel, m_ZoomLevel);
}

void EditorLayer::OnScenePlay() {
    m_SceneState = SceneState::Play;
    m_Scene->OnRuntimeStart();
}

void EditorLayer::OnSceneStop() {
    m_SceneState = SceneState::Edit;
    m_Scene->OnRuntimeStop();
}

void EditorLayer::OnCreate() {
    Engine::Renderer2D::Init();

    m_EditorCamera = std::make_unique<Engine::OrthographicCamera>(
        -m_ViewportAspect * m_ZoomLevel, m_ViewportAspect * m_ZoomLevel, -m_ZoomLevel, m_ZoomLevel);

    Engine::FramebufferSpecification spec;
    spec.Width = (uint32_t)GetWindow()->GetWidth();
    spec.Height = (uint32_t)GetWindow()->GetHeight();
    m_SceneFramebuffer = Engine::Framebuffer::Create(spec);
    m_GameFramebuffer = Engine::Framebuffer::Create(spec);

    GetWindow()->SetDropCallback([this](const std::vector<std::string>& files) { OnFilesDropped(files); });

    Engine::ScriptEngine::Init(GAME_ENGINE_BUILD_DIR, "GameScripts");

    m_RecentProjects = RecentProjects::Load();

    Engine::Log::Info("Editor ready");
}

void EditorLayer::OnDestroy() {
    if (m_SceneState == SceneState::Play) OnSceneStop();
    Engine::ScriptEngine::Shutdown();
    Engine::Renderer2D::Shutdown();
    Engine::Log::Info("Editor shutting down");
}

void EditorLayer::OnEvent(Engine::Event& e) {
    // Keep default handling (window close / resize logging) intact.
    Engine::Application::OnEvent(e);

    Engine::EventDispatcher dispatcher(e);
    dispatcher.Dispatch<Engine::KeyPressedEvent>([this](Engine::KeyPressedEvent& ev) {
        return OnKeyPressed(ev);
    });
}

bool EditorLayer::OnKeyPressed(Engine::KeyPressedEvent& e) {
    if (m_AppState != AppState::Editor) return false;
    if (e.GetRepeatCount() > 0) return false;
    if (ImGui::GetIO().WantTextInput) return false; // typing into a field (e.g. renaming) takes priority

    bool ctrl = Engine::Input::IsKeyPressed(GLFW_KEY_LEFT_CONTROL) || Engine::Input::IsKeyPressed(GLFW_KEY_RIGHT_CONTROL);

    switch (e.GetKeyCode()) {
        case GLFW_KEY_Q: if (!ImGuizmo::IsUsing()) m_GizmoOperation = -1; return false;
        case GLFW_KEY_W: if (!ImGuizmo::IsUsing()) m_GizmoOperation = ImGuizmo::OPERATION::TRANSLATE; return false;
        case GLFW_KEY_E: if (!ImGuizmo::IsUsing()) m_GizmoOperation = ImGuizmo::OPERATION::ROTATE; return false;
        case GLFW_KEY_R: if (!ImGuizmo::IsUsing()) m_GizmoOperation = ImGuizmo::OPERATION::SCALE; return false;
        case GLFW_KEY_S: if (ctrl) SaveScene(); return false;
        case GLFW_KEY_D: if (ctrl) DuplicateSelectedEntity(); return false;
        case GLFW_KEY_DELETE:
            if (m_SelectedEntity) {
                m_Scene->DestroyEntity(m_SelectedEntity);
                m_SelectedEntity = {};
            }
            return false;
    }
    return false;
}

void EditorLayer::DrawHub() {
    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                              ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoBringToFrontOnFocus;
    ImGui::Begin("Hub", nullptr, flags);

    ImGui::Dummy(ImVec2(0.0f, 20.0f));
    ImGui::SetWindowFontScale(1.5f);
    ImGui::Text("  Game Engine");
    ImGui::SetWindowFontScale(1.0f);
    ImGui::TextDisabled("  Select a project to open, or create a new one.");
    ImGui::Dummy(ImVec2(0.0f, 10.0f));
    ImGui::Separator();
    ImGui::Dummy(ImVec2(0.0f, 10.0f));

    ImGui::BeginChild("HubActions", ImVec2(220, 0));
    if (ImGui::Button("New Project", ImVec2(-1, 36))) {
        m_OpenNewProjectPopup = true;
    }
    ImGui::Dummy(ImVec2(0.0f, 6.0f));
    if (ImGui::Button("Open Project...", ImVec2(-1, 36))) {
        OpenProjectDialog();
    }
    ImGui::EndChild();

    ImGui::SameLine();
    ImGui::Dummy(ImVec2(20.0f, 0.0f));
    ImGui::SameLine();

    ImGui::BeginChild("HubRecent");
    ImGui::Text("Recent Projects");
    ImGui::Separator();

    std::string pendingRemove;
    for (auto& entry : m_RecentProjects) {
        ImGui::PushID(entry.Path.c_str());
        if (ImGui::Selectable(entry.Name.c_str(), false, 0, ImVec2(0, 24))) {
            OpenProjectFromPath(entry.Path);
        }
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", entry.Path.c_str());
        if (ImGui::BeginPopupContextItem()) {
            if (ImGui::MenuItem("Remove from list")) pendingRemove = entry.Path;
            ImGui::EndPopup();
        }
        ImGui::PopID();
    }
    if (m_RecentProjects.empty()) {
        ImGui::TextDisabled("No recent projects yet.");
    }
    ImGui::EndChild();

    if (!pendingRemove.empty()) {
        RecentProjects::Remove(pendingRemove);
        m_RecentProjects = RecentProjects::Load();
    }

    if (m_OpenNewProjectPopup) {
        ImGui::OpenPopup("New Project");
        m_OpenNewProjectPopup = false;
    }

    bool popupOpen = true;
    if (ImGui::BeginPopupModal("New Project", &popupOpen, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::InputText("Name", m_NewProjectName, sizeof(m_NewProjectName));

        ImGui::Text("Location:");
        ImGui::SameLine();
        ImGui::TextDisabled("%s", m_NewProjectLocation.empty() ? "<none>" : m_NewProjectLocation.c_str());
        if (ImGui::Button("Browse...")) {
            std::string folder = Engine::FileDialogs::SelectFolder();
            if (!folder.empty()) m_NewProjectLocation = folder;
        }

        ImGui::Dummy(ImVec2(0.0f, 8.0f));
        bool canCreate = strlen(m_NewProjectName) > 0 && !m_NewProjectLocation.empty();
        ImGui::BeginDisabled(!canCreate);
        if (ImGui::Button("Create", ImVec2(100, 0))) {
            CreateProject();
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndDisabled();
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(100, 0))) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }

    ImGui::End();
}

void EditorLayer::DrawMenuBar() {
    if (ImGui::BeginMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("New Scene")) {
                NewScene();
            }
            if (ImGui::MenuItem("Save Scene", "Ctrl+S")) {
                SaveScene();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Close Project")) {
                CloseProject();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit")) {
                Engine::WindowCloseEvent closeEvent;
                OnEvent(closeEvent);
            }
            ImGui::EndMenu();
        }
        ImGui::EndMenuBar();
    }
}

void EditorLayer::DrawToolbar() {
    if (m_SceneState == SceneState::Edit) {
        if (ImGui::Button("Play")) OnScenePlay();
    } else {
        if (ImGui::Button("Stop")) OnSceneStop();
    }

    ImGui::SameLine();
    ImGui::TextDisabled(m_SceneState == SceneState::Edit ? "(Edit Mode)" : "(Playing)");

    ImGui::SameLine();
    ImGui::Dummy(ImVec2(20.0f, 0.0f));
    ImGui::SameLine();

    // Gizmo mode: Q/W/E/R matches Unity/Unreal's shortcuts.
    auto gizmoButton = [this](const char* label, int operation) {
        bool active = (m_GizmoOperation == operation);
        if (active) ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyle().Colors[ImGuiCol_ButtonActive]);
        if (ImGui::Button(label)) m_GizmoOperation = operation;
        if (active) ImGui::PopStyleColor();
        ImGui::SameLine();
    };
    gizmoButton("Q##None", -1);
    gizmoButton("W##Translate", ImGuizmo::OPERATION::TRANSLATE);
    gizmoButton("E##Rotate", ImGuizmo::OPERATION::ROTATE);
    gizmoButton("R##Scale", ImGuizmo::OPERATION::SCALE);

    ImGui::SameLine();
    ImGui::Dummy(ImVec2(20.0f, 0.0f));
    ImGui::SameLine();

    // Reloading while Playing would free code that live ScriptComponent instances are
    // still pointing at, so only allow it in Edit mode; new code applies next Play.
    bool canReload = (m_SceneState == SceneState::Edit);
    ImGui::BeginDisabled(!canReload);
    if (ImGui::Button("Reload Scripts")) {
        Engine::ScriptEngine::Reload();
    }
    ImGui::EndDisabled();
    if (!canReload && ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)) {
        ImGui::SetTooltip("Stop Play first - reloading would invalidate running script instances.");
    }

    ImGui::NewLine();
    ImGui::Separator();
}

void EditorLayer::DrawGizmo() {
    if (m_SceneState != SceneState::Edit) return;
    if (!m_SelectedEntity || m_GizmoOperation == -1) return;
    if (m_ViewportImageW <= 0.0f || m_ViewportImageH <= 0.0f) return;

    ImGuizmo::SetOrthographic(true);
    ImGuizmo::SetDrawlist();
    ImGuizmo::SetRect(m_ViewportImageX, m_ViewportImageY, m_ViewportImageW, m_ViewportImageH);

    glm::mat4 cameraView = m_EditorCamera->GetViewMatrix();
    const glm::mat4& cameraProjection = m_EditorCamera->GetProjectionMatrix();

    auto& transformComponent = m_SelectedEntity.GetComponent<Engine::TransformComponent>();
    glm::mat4 transform = transformComponent.GetTransform();

    bool snap = Engine::Input::IsKeyPressed(GLFW_KEY_LEFT_CONTROL);
    float snapValue = (m_GizmoOperation == ImGuizmo::OPERATION::ROTATE) ? 45.0f : 0.5f;
    float snapValues[3] = { snapValue, snapValue, snapValue };

    ImGuizmo::Manipulate(glm::value_ptr(cameraView), glm::value_ptr(cameraProjection),
                          (ImGuizmo::OPERATION)m_GizmoOperation, ImGuizmo::LOCAL,
                          glm::value_ptr(transform), nullptr, snap ? snapValues : nullptr);

    if (ImGuizmo::IsUsing()) {
        float translation[3], rotation[3], scale[3];
        ImGuizmo::DecomposeMatrixToComponents(glm::value_ptr(transform), translation, rotation, scale);

        // Apply rotation as a delta to avoid Euler-angle flips from the raw decompose.
        glm::vec3 deltaRotation = glm::vec3(rotation[0], rotation[1], rotation[2]) - transformComponent.Rotation;
        transformComponent.Translation = glm::vec3(translation[0], translation[1], translation[2]);
        transformComponent.Rotation += deltaRotation;
        transformComponent.Scale = glm::vec3(scale[0], scale[1], scale[2]);
    }
}

void EditorLayer::RenderSceneEntities(const glm::mat4& viewProjection) {
    Engine::Renderer2D::BeginScene(viewProjection);

    auto spriteView = m_Scene->GetAllEntitiesWith<Engine::TransformComponent, Engine::SpriteRendererComponent>();
    for (auto e : spriteView) {
        auto [transform, sprite] = spriteView.get<Engine::TransformComponent, Engine::SpriteRendererComponent>(e);
        if (!sprite.Texture.empty()) {
            Engine::Renderer2D::DrawQuad(transform.GetTransform(), sprite.Color, Engine::Renderer2D::GetOrLoadTexture(sprite.Texture));
        } else {
            Engine::Renderer2D::DrawQuad(transform.GetTransform(), sprite.Color);
        }
    }

    auto circleView = m_Scene->GetAllEntitiesWith<Engine::TransformComponent, Engine::CircleRendererComponent>();
    for (auto e : circleView) {
        auto [transform, circle] = circleView.get<Engine::TransformComponent, Engine::CircleRendererComponent>(e);
        Engine::Renderer2D::DrawCircle(transform.GetTransform(), circle.Color, circle.Thickness, circle.Fade);
    }

    Engine::Renderer2D::EndScene();
}

void EditorLayer::DrawSceneView() {
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(4.0f, 4.0f));
    ImGui::Begin("Scene");
    ImGui::PopStyleVar();

    DrawToolbar();

    m_ViewportHovered = ImGui::IsWindowHovered();

    ImVec2 avail = ImGui::GetContentRegionAvail();
    int viewportW = (int)avail.x;
    int viewportH = (int)avail.y;
    if (viewportW <= 0) viewportW = 1;
    if (viewportH <= 0) viewportH = 1;

    const auto& spec = m_SceneFramebuffer->GetSpecification();
    if ((int)spec.Width != viewportW || (int)spec.Height != viewportH) {
        m_SceneFramebuffer->Resize((uint32_t)viewportW, (uint32_t)viewportH);
        m_ViewportAspect = (float)viewportW / (float)viewportH;
        UpdateCameraProjection();
    }

    if (m_ViewportHovered) {
        float wheel = ImGui::GetIO().MouseWheel;
        if (wheel != 0.0f) {
            m_ZoomLevel = std::max(0.25f, m_ZoomLevel - wheel * 0.5f);
            UpdateCameraProjection();
        }

        if (ImGui::IsMouseDragging(ImGuiMouseButton_Middle)) {
            ImVec2 delta = ImGui::GetIO().MouseDelta;
            float unitsPerPixelX = (m_ViewportAspect * m_ZoomLevel * 2.0f) / avail.x;
            float unitsPerPixelY = (m_ZoomLevel * 2.0f) / avail.y;
            glm::vec3 pos = m_EditorCamera->GetPosition();
            pos.x -= delta.x * unitsPerPixelX;
            pos.y += delta.y * unitsPerPixelY;
            m_EditorCamera->SetPosition(pos);
        }
    }

    // Render the scene into the offscreen framebuffer (plain OpenGL calls, safe between ImGui Begin/End).
    // The Scene view always shows the free editor camera, in both Edit and Play — the
    // Game view (separate framebuffer/window) is what shows the actual CameraComponent output.
    Engine::Renderer2D::ResetStats();
    m_SceneFramebuffer->Bind();
    float clear[4] = { 0.08f, 0.08f, 0.1f, 1.0f };
    glClearColor(clear[0], clear[1], clear[2], clear[3]);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    RenderSceneEntities(m_EditorCamera->GetViewProjectionMatrix());

    m_SceneFramebuffer->Unbind();

    // Flip V so the framebuffer (OpenGL, bottom-left origin) displays right-side-up in ImGui (top-left origin).
    ImGui::Image((ImTextureID)(intptr_t)m_SceneFramebuffer->GetColorAttachmentRendererID(),
                 avail, ImVec2(0, 1), ImVec2(1, 0));

    ImVec2 imagePos = ImGui::GetItemRectMin();
    m_ViewportImageX = imagePos.x;
    m_ViewportImageY = imagePos.y;
    m_ViewportImageW = avail.x;
    m_ViewportImageH = avail.y;

    char buf[64];
    snprintf(buf, sizeof(buf), "Draw Calls: %u", Engine::Renderer2D::GetStats().DrawCalls);
    ImGui::GetWindowDrawList()->AddText(ImVec2(imagePos.x + 8, imagePos.y + 8), IM_COL32(255, 255, 255, 255), buf);

    DrawGizmo();

    ImGui::End();
}

void EditorLayer::DrawGameView() {
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(4.0f, 4.0f));
    ImGui::Begin("Game");
    ImGui::PopStyleVar();

    ImVec2 avail = ImGui::GetContentRegionAvail();
    int viewportW = (int)avail.x;
    int viewportH = (int)avail.y;
    if (viewportW <= 0) viewportW = 1;
    if (viewportH <= 0) viewportH = 1;

    const auto& spec = m_GameFramebuffer->GetSpecification();
    if ((int)spec.Width != viewportW || (int)spec.Height != viewportH) {
        m_GameFramebuffer->Resize((uint32_t)viewportW, (uint32_t)viewportH);
        m_Scene->OnViewportResize((uint32_t)viewportW, (uint32_t)viewportH);
    }

    Engine::Renderer2D::ResetStats();
    m_GameFramebuffer->Bind();
    float clear[4] = { 0.02f, 0.02f, 0.02f, 1.0f };
    glClearColor(clear[0], clear[1], clear[2], clear[3]);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    Engine::Entity primaryCamera = m_Scene->GetPrimaryCameraEntity();
    bool hasCamera = (bool)primaryCamera;
    if (hasCamera) {
        auto& cameraComponent = primaryCamera.GetComponent<Engine::CameraComponent>();
        auto& cameraTransform = primaryCamera.GetComponent<Engine::TransformComponent>();
        glm::mat4 viewProjection = cameraComponent.Camera.GetProjection() * glm::inverse(cameraTransform.GetTransform());
        RenderSceneEntities(viewProjection);
    }

    m_GameFramebuffer->Unbind();

    ImGui::Image((ImTextureID)(intptr_t)m_GameFramebuffer->GetColorAttachmentRendererID(),
                 avail, ImVec2(0, 1), ImVec2(1, 0));

    if (!hasCamera) {
        ImVec2 imagePos = ImGui::GetItemRectMin();
        ImGui::GetWindowDrawList()->AddText(ImVec2(imagePos.x + 8, imagePos.y + 8),
                                             IM_COL32(255, 190, 90, 255), "No primary camera in scene");
    }

    ImGui::End();
}

void EditorLayer::OnUpdate(float deltaTime) {
    ImGuizmo::BeginFrame(); // required once per frame, right after ImGui::NewFrame(), for gizmo interaction to work

    if (m_AppState == AppState::Hub) {
        DrawHub();
        return;
    }

    if (m_SceneState == SceneState::Play) {
        m_Scene->OnUpdateRuntime(deltaTime);
    }

    ImGuiWindowFlags hostFlags = ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking;
    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    ImGui::SetNextWindowViewport(viewport->ID);
    hostFlags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize |
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    ImGui::Begin("EditorDockHost", nullptr, hostFlags);
    ImGui::PopStyleVar(3);

    ImGuiID dockspaceId = ImGui::GetID("EditorDockspace");

    if (!m_DockLayoutInitialized) {
        ImGui::DockBuilderRemoveNode(dockspaceId);
        ImGui::DockBuilderAddNode(dockspaceId, ImGuiDockNodeFlags_DockSpace);
        ImGui::DockBuilderSetNodeSize(dockspaceId, viewport->Size);

        ImGuiID dockMain = dockspaceId;
        ImGuiID dockLeft = ImGui::DockBuilderSplitNode(dockMain, ImGuiDir_Left, 0.2f, nullptr, &dockMain);
        ImGuiID dockBottom = ImGui::DockBuilderSplitNode(dockMain, ImGuiDir_Down, 0.25f, nullptr, &dockMain);
        ImGuiID dockRight = ImGui::DockBuilderSplitNode(dockMain, ImGuiDir_Right, 0.25f, nullptr, &dockMain);

        ImGui::DockBuilderDockWindow("Hierarchy", dockLeft);
        ImGui::DockBuilderDockWindow("Inspector", dockRight);
        ImGui::DockBuilderDockWindow("Console", dockBottom);
        ImGui::DockBuilderDockWindow("Content Browser", dockBottom);
        ImGui::DockBuilderDockWindow("Scene", dockMain);
        ImGui::DockBuilderDockWindow("Game", dockMain);
        ImGui::DockBuilderFinish(dockspaceId);

        m_DockLayoutInitialized = true;
    }

    ImGui::DockSpace(dockspaceId, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_None);
    DrawMenuBar();
    ImGui::End();

    // Resolve selection before drawing the gizmo so a click in the Hierarchy this
    // frame is reflected immediately instead of one frame late.
    m_SelectedEntity = m_HierarchyPanel.OnImGuiRender(m_SelectedEntity);

    DrawSceneView();
    DrawGameView();
    m_PropertiesPanel.OnImGuiRender(m_SelectedEntity);
    m_ConsolePanel.OnImGuiRender();
    m_ContentBrowserPanel.OnImGuiRender();
}
