// Core/Application.cpp
#include "Application.h"
#include "Window/Window.h"
#include "Renderer/Renderer.h"
#include "ImGuiLayer.h"
#include "Core/Log.h"
#include <iostream>
#include <GLFW/glfw3.h>


namespace Engine {

    Application* Application::s_Instance = nullptr;

    Application::Application() {
        // Singleton pattern
        if (s_Instance) {
            std::cerr << "Application already exists!" << std::endl;
            return;
        }
        s_Instance = this;
    }

    Application::~Application() {
        Shutdown();
        s_Instance = nullptr;
    }

    // default event handler dispatches a few built-in events
    void Application::OnEvent(Event& e) {
        EventDispatcher dispatcher(e);
        dispatcher.Dispatch<WindowCloseEvent>([this](WindowCloseEvent& ev) {
            m_Running = false;
            return true;
        });
        dispatcher.Dispatch<WindowResizeEvent>([this](WindowResizeEvent& ev) {
            // maybe adjust renderer or other systems
            Log::Info("Window resized to " + std::to_string(ev.GetWidth()) + "x" + std::to_string(ev.GetHeight()));
            return false;
        });
    }

    void Application::Init() {
        Log::Info("Initializing Application...");

        // 1. Cấu hình window props
        WindowProps props;
        ConfigureWindow(props);

        // 2. Tạo window
        m_Window = Window::Create(props);
        if (!m_Window) {
            Log::Error("Failed to create window!");
            m_Running = false;
            return;
        }

        // forward window events to the application
        m_Window->SetEventCallback([this](Event& e) { this->OnEvent(e); });
        
        // 3. Tạo renderer
        m_Renderer = std::make_unique<Renderer>();
        Renderer::Init();

        // 3.5 init imgui layer
        m_ImGuiLayer = std::make_unique<ImGuiLayer>(m_Window.get());
        
        // 4. Gọi callback cho game code
        OnCreate();

        Log::Info("Application initialized successfully!");
    }

    void Application::Shutdown() {
        Log::Info("Shutting down Application...");

        OnDestroy();  // Game code cleanup

        m_ImGuiLayer.reset();
        m_Renderer.reset();
        m_Window.reset();

        Log::Info("Application shutdown complete.");
    }

    void Application::Run() {
        Init();
        
        if (!m_Running) {
            Log::Error("Failed to start application!");
            return;
        }

        Log::Info("Starting main loop...");
        
        // Main loop
        while (m_Running) {
            // 1. Tính delta time
            float currentTime = static_cast<float>(glfwGetTime());
            float deltaTime = currentTime - m_LastFrameTime;
            m_LastFrameTime = currentTime;
            
            // 2. Xử lý events
            m_Window->PollEvents();
            
            // 3. Kiểm tra close (in case we didn't handle via event)
            if (m_Window->ShouldClose()) {
                m_Running = false;
                break;
            }
            
            // start ImGui frame
            if (m_ImGuiLayer) m_ImGuiLayer->Begin();
            
            // 4. Game code update
            OnUpdate(deltaTime);
            
            if (m_ImGuiLayer) m_ImGuiLayer->End();
            
            // 6. Swap buffers
            m_Window->OnUpdate();
        }
        
        Shutdown();
    }

}