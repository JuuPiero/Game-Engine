#include "Application.h"
#define IMGUI_ENABLE_DOCKING
#include "Renderer/Buffer.h"
#include "Renderer/Shader.h"
#include "Renderer/Framebuffer.h"
#include <imgui.h>
#include <imgui_internal.h>
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class TriangleApp : public Engine::Application {
public:
    TriangleApp() : m_Docked(false) {}
    ~TriangleApp() override {}

private:
    std::unique_ptr<Engine::Framebuffer> m_Framebuffer;
    bool m_Docked;

    void OnCreate() override {
        // setup triangle
        float vertices[] = {
            // positions        // colors
             0.0f,  0.5f, 0.0f,  1.0f, 0.0f, 0.0f,
             0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,
            -0.5f, -0.5f, 0.0f,  0.0f, 0.0f, 1.0f
        };
        uint32_t indices[] = { 0, 1, 2 };

        m_VertexBuffer = Engine::VertexBuffer::Create(sizeof(vertices), vertices);
        m_IndexBuffer = Engine::IndexBuffer::Create(indices, 3);
        m_VertexArray = Engine::VertexArray::Create();

        m_VertexArray->Bind();
        m_VertexBuffer->Bind();
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (const void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (const void*)(3 * sizeof(float)));
        m_VertexArray->AddVertexBuffer(std::move(m_VertexBuffer));
        m_VertexArray->SetIndexBuffer(std::move(m_IndexBuffer));

        const std::string vs = R"(
        #version 330 core
        layout(location = 0) in vec3 aPos;
        layout(location = 1) in vec3 aColor;
        out vec3 vColor;
        uniform mat4 u_ViewProjection;
        uniform mat4 u_Transform;
        void main() {
            vColor = aColor;
            gl_Position = u_ViewProjection * u_Transform * vec4(aPos, 1.0);
        }
        )";
        const std::string fs = R"(
        #version 330 core
        in vec3 vColor;
        out vec4 FragColor;
        void main() { FragColor = vec4(vColor, 1.0); }
        )";
        m_Shader = Engine::Shader::Create("Triangle", vs, fs);

        // create framebuffer same size as window
        Engine::FramebufferSpecification spec;
        spec.Width = GetWindow()->GetWidth();
        spec.Height = GetWindow()->GetHeight();
        m_Framebuffer = Engine::Framebuffer::Create(spec);

        // ensure framebuffer resizes when window size changes
        GetWindow()->SetResizeCallback([this](int w, int h) {
            if (m_Framebuffer) m_Framebuffer->Resize((uint32_t)w, (uint32_t)h);
        });
    }

    void OnUpdate(float deltaTime) override {
        (void)deltaTime;

        // Dockspace
        ImGuiID dockspace_id = ImGui::GetID("MyDockspace");
        ImGui::DockSpaceOverViewport(dockspace_id, ImGui::GetMainViewport());

        // Determine desired Scene view size from ImGui layout
        ImVec2 sceneAvailSize = ImVec2((float)GetWindow()->GetWidth(), (float)GetWindow()->GetHeight());
        // Probe the "Scene" window's available content region without keeping it open
        if (ImGui::Begin("Scene", nullptr)) {
            sceneAvailSize = ImGui::GetContentRegionAvail();
        }
        ImGui::End();

        // Fallback to at least 1x1 and integer sizes
        int sceneW = (int)sceneAvailSize.x;
        int sceneH = (int)sceneAvailSize.y;
        if (sceneW <= 0) sceneW = 1;
        if (sceneH <= 0) sceneH = 1;

        // Resize framebuffer to match the ImGui Scene pane
        if (m_Framebuffer) {
            auto spec = m_Framebuffer->GetSpecification();
            if ((int)spec.Width != sceneW || (int)spec.Height != sceneH) {
                m_Framebuffer->Resize((uint32_t)sceneW, (uint32_t)sceneH);
            }
        }

        // render to our offscreen framebuffer (match Scene size)
        if (m_Framebuffer)
            m_Framebuffer->Bind();

        glViewport(0, 0, sceneW, sceneH);
        glClearColor(0.0f, 0.0f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        m_Shader->Bind();
        m_Shader->SetMat4("u_ViewProjection", glm::mat4(1.0f));
        m_Shader->SetMat4("u_Transform", glm::mat4(1.0f));

        m_VertexArray->Bind();
        auto ib = m_VertexArray->GetIndexBuffer();
        if (ib) {
            glDrawElements(GL_TRIANGLES, ib->GetCount(), GL_UNSIGNED_INT, nullptr);
        }

        if (m_Framebuffer)
            m_Framebuffer->Unbind();

        // initial docking layout (unity-like)
        if (!m_Docked) {
            ImGui::DockBuilderRemoveNode(dockspace_id); // clear any previous layout
            ImGui::DockBuilderAddNode(dockspace_id, ImGuiDockNodeFlags_DockSpace);
            ImGui::DockBuilderSetNodeSize(dockspace_id, ImGui::GetMainViewport()->Size);
            ImGuiID dock_main = dockspace_id;
            ImGuiID dock_left = ImGui::DockBuilderSplitNode(dock_main, ImGuiDir_Left, 0.2f, nullptr, &dock_main);
            ImGuiID dock_bottom = ImGui::DockBuilderSplitNode(dock_main, ImGuiDir_Down, 0.25f, nullptr, &dock_main);
            ImGuiID dock_right = ImGui::DockBuilderSplitNode(dock_main, ImGuiDir_Right, 0.25f, nullptr, &dock_main);
            ImGui::DockBuilderDockWindow("Hierarchy", dock_left);
            ImGui::DockBuilderDockWindow("Inspector", dock_right);
            ImGui::DockBuilderDockWindow("Console", dock_bottom);
            ImGui::DockBuilderDockWindow("Scene", dock_main);
            ImGui::DockBuilderFinish(dockspace_id);
            m_Docked = true;
        }

        // show framebuffer texture in Scene pane (can be docked anywhere)
        if (m_Framebuffer) {
            ImGui::Begin("Scene");
            ImGui::Image((void*)(intptr_t)m_Framebuffer->GetColorAttachmentRendererID(),
                         ImVec2((float)m_Framebuffer->GetSpecification().Width,
                                (float)m_Framebuffer->GetSpecification().Height));
            ImGui::End();
        }

        // hierarchy window
        ImGui::Begin("Hierarchy");
        ImGui::Text("<empty hierarchy>");
        ImGui::End();

        // inspector window
        ImGui::Begin("Inspector");
        ImGui::Text("<no selection>");
        ImGui::End();

        // console window
        ImGui::Begin("Console");
        ImGui::Text("Log output...");
        ImGui::End();

        // minimal demo UI
        ImGui::Begin("Test Window");
        ImGui::Text("Hello World!");
        ImGui::ShowDemoWindow();
        ImGui::End();
    }

private:
    std::unique_ptr<Engine::VertexBuffer> m_VertexBuffer;
    std::unique_ptr<Engine::IndexBuffer> m_IndexBuffer;
    std::unique_ptr<Engine::VertexArray> m_VertexArray;
    std::unique_ptr<Engine::Shader> m_Shader;
};

// client-provided factory
Engine::Application* Engine::CreateApplication() {
    return new TriangleApp();
}

int main() {
    auto app = Engine::CreateApplication();
    app->Run();
    delete app;
    return 0;
}
