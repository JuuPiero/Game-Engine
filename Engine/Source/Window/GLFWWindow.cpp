// GLFWWindow.cpp
#include "Window/GLFWWindow.h"
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>

namespace Engine {
    
    static void GLFWErrorCallback(int error, const char* description) {
        std::cerr << "GLFW Error (" << error << "): " << description << std::endl;
    }
    
    GLFWWindow::GLFWWindow(const WindowProps& props) 
        : Window(props), m_Window(nullptr), m_VSync(true) {
        Init(props);
    }
    
    GLFWWindow::~GLFWWindow() {
        ShutDown();
    }
    
    void GLFWWindow::Init(const WindowProps& props) {
        // Initialize GLFW
        if (!glfwInit()) {
            std::cerr << "Failed to initialize GLFW!" << std::endl;
            return;
        }
        
        glfwSetErrorCallback(GLFWErrorCallback);
        
        // Set OpenGL version (3.3 core)
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        
        // Create window
        m_Window = glfwCreateWindow(props.Width, props.Height, 
                                     props.Title.c_str(), nullptr, nullptr);
        
        if (!m_Window) {
            std::cerr << "Failed to create GLFW window!" << std::endl;
            glfwTerminate();
            return;
        }
        
        glfwMakeContextCurrent(m_Window);
        
        // Load OpenGL function pointers via GLAD
        if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
            std::cerr << "Failed to initialize GLAD" << std::endl;
        } else {
            std::cout << "OpenGL Version: " << (const char*)glGetString(GL_VERSION) << std::endl;
        }
        
        // Set user pointer for callbacks
        glfwSetWindowUserPointer(m_Window, this);
        m_NativeWindow = m_Window;
        // Set VSync
        SetVSync(m_VSync);

        // Framebuffer size callback: update stored props and invoke resize callback if set
        glfwSetFramebufferSizeCallback(m_Window, [](GLFWwindow* win, int width, int height) {
            auto wnd = (GLFWWindow*)glfwGetWindowUserPointer(win);
            if (!wnd) return;
            wnd->m_Props.Width = width;
            wnd->m_Props.Height = height;
            if (wnd->m_ResizeCallback) wnd->m_ResizeCallback(width, height);
        });
        
        // Initialize renderer
        // Engine::Renderer::Init();
        
        std::cout << "GLFW Window created: " << props.Width << "x" << props.Height << std::endl;
    }
    
    void GLFWWindow::ShutDown() {
        if (m_Window) {
            glfwDestroyWindow(m_Window);
            m_Window = nullptr;
            glfwTerminate();
        }
    }
    
    void GLFWWindow::OnUpdate() {
        glfwSwapBuffers(m_Window);
    }
    
    void GLFWWindow::PollEvents() {
        glfwPollEvents();
    }
    
    bool GLFWWindow::ShouldClose() const {
        return m_Window ? glfwWindowShouldClose(m_Window) : true;
    }
    
    void GLFWWindow::SetVSync(bool enabled) {
        m_VSync = enabled;
        glfwSwapInterval(enabled ? 1 : 0);
    }
    
    bool GLFWWindow::IsVSync() const {
        return m_VSync;
    }
    
    // Factory method implementation
    std::unique_ptr<Window> Window::Create(const WindowProps& props) {
        return std::make_unique<GLFWWindow>(props);
    }
}