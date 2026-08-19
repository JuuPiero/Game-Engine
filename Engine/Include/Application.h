// Core/Application.h
#pragma once
#include <memory>
#include "Window/Window.h"
#include "Core/Event.h"

namespace Engine {

    class Window;
    class Renderer;

    class Application {
    public:
        Application();
        virtual ~Application();
        
        // Khởi chạy application
        void Run();
        
        // Callbacks cho game code
        virtual void OnCreate() {}      // Gọi 1 lần khi khởi tạo
        virtual void OnUpdate(float deltaTime) {}  // Gọi mỗi frame
        virtual void OnDestroy() {}     // Gọi 1 lần khi thoát

        // event callback - override to receive events
        virtual void OnEvent(Event& e);
        
        // Getters
        Window* GetWindow() const { return m_Window.get(); }
        Renderer* GetRenderer() const { return m_Renderer.get(); }
        
        // Singleton (optional)
        static Application& Get() { return *s_Instance; }
        
    protected:
        // Có thể cho phép game code set window props
        virtual void ConfigureWindow(WindowProps& props) {}
        
    private:
        void Init();     // Khởi tạo các hệ thống
        void Shutdown(); // Dọn dẹp
        
        std::unique_ptr<Window> m_Window;
        std::unique_ptr<Renderer> m_Renderer;
        std::unique_ptr<class ImGuiLayer> m_ImGuiLayer;
        
        bool m_Running = true;
        float m_LastFrameTime = 0.0f;
        
        static Application* s_Instance;
    };

    // To be defined by client (game code)
    extern Application* CreateApplication();
}