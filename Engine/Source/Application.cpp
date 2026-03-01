// Core/Application.cpp
#include "Application.h"
#include "Window/Window.h"
#include "Renderer/Renderer.h"
#include "Core/ImGuiLayer.h"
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

    void Application::Init() {
        std::cout << "Initializing Application..." << std::endl;
        
        // 1. Cấu hình window props
        WindowProps props;
        ConfigureWindow(props);
        
        // 2. Tạo window
        m_Window = Window::Create(props);
        if (!m_Window) {
            std::cerr << "Failed to create window!" << std::endl;
            m_Running = false;
            return;
        }
        
        // 3. Tạo renderer
        m_Renderer = std::make_unique<Renderer>();
        Renderer::Init();

        // 3.5 init imgui layer
        m_ImGuiLayer = std::make_unique<ImGuiLayer>(m_Window.get());
        
        // 4. Gọi callback cho game code
        OnCreate();
        
        std::cout << "Application initialized successfully!" << std::endl;
    }

    void Application::Shutdown() {
        std::cout << "Shutting down Application..." << std::endl;
        
        OnDestroy();  // Game code cleanup
        
        m_ImGuiLayer.reset();
        m_Renderer.reset();
        m_Window.reset();
        
        std::cout << "Application shutdown complete." << std::endl;
    }

    void Application::Run() {
        Init();
        
        if (!m_Running) {
            std::cerr << "Failed to start application!" << std::endl;
            return;
        }
        
        std::cout << "Starting main loop..." << std::endl;
        
        // Main loop
        while (m_Running) {
            // 1. Tính delta time
            float currentTime = static_cast<float>(glfwGetTime());
            float deltaTime = currentTime - m_LastFrameTime;
            m_LastFrameTime = currentTime;
            
            // 2. Xử lý events
            m_Window->PollEvents();
            
            // 3. Kiểm tra close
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