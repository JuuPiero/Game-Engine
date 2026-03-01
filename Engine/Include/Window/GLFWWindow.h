// GLFWWindow.h
#pragma once
#include "Window/Window.h"

struct GLFWwindow;

namespace Engine {
    class GLFWWindow : public Window {
    public:
        GLFWWindow(const WindowProps& props);
        virtual ~GLFWWindow();
        
        virtual void OnUpdate() override;
        virtual void ShutDown() override;
        virtual void PollEvents() override;
        virtual bool ShouldClose() const override;
        
        virtual void SetVSync(bool enabled) override;
        virtual bool IsVSync() const override;
        
    private:
        virtual void Init(const WindowProps& props);
        
        GLFWwindow* m_Window;
        bool m_VSync;
    };
}