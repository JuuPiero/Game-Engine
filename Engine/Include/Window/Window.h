#pragma once
#include <string>
#include <memory>
#include <functional>
#include <vector>

namespace Engine
{
    class Event; // forward declaration for event system
    
    struct WindowProps
    {
        int Width = 1280;
        int Height = 720;
        std::string Title = "Game Engine";
        bool VSync = true;
        
        WindowProps(int width = 1280, int height = 720, 
                   const std::string& title = "Game Engine")
            : Width(width), Height(height), Title(title) {}
    };

    // Abstract base class - không thể instantiate trực tiếp
    class Window
    {
    public:
        virtual ~Window() = default;  // Virtual destructor!
        
        // Pure virtual functions - bắt buộc implementation
        virtual void OnUpdate() = 0;
        virtual void ShutDown() = 0;
        virtual void PollEvents() = 0;
        virtual bool ShouldClose() const = 0;
        
        // Optional virtual functions - có thể override hoặc không
        virtual void SetVSync(bool enabled) {}
        virtual bool IsVSync() const { return false; }
        
        // Getters
        inline int GetWidth() const { return m_Props.Width; }
        inline int GetHeight() const { return m_Props.Height; }
        inline const std::string& GetTitle() const { return m_Props.Title; }
        
        // Static factory method - tạo window cụ thể
        static std::unique_ptr<Window> Create(const WindowProps& props = WindowProps());

        // Resize callback: called when the native window/framebuffer is resized
        void SetResizeCallback(const std::function<void(int, int)>& cb) { m_ResizeCallback = cb; }

        // General event callback (e.g. window close, key press, etc.)
        void SetEventCallback(const std::function<void(class Event&)>& cb) { m_EventCallback = cb; }

        // Called when the OS drops files onto the window (e.g. dragging from Explorer).
        void SetDropCallback(const std::function<void(const std::vector<std::string>&)>& cb) { m_DropCallback = cb; }

    protected:
        // Constructor protected - chỉ cho phép class con gọi
        Window(const WindowProps& props) : m_Props(props) {}

        WindowProps m_Props;
        void* m_NativeWindow = nullptr;  // Store native window handle

        std::function<void(int,int)> m_ResizeCallback;
        std::function<void(Event&)> m_EventCallback;
        std::function<void(const std::vector<std::string>&)> m_DropCallback;
    public:
        // allow access to native handle for bindings
        inline void* GetNativeWindow() const { return m_NativeWindow; }
    };
}