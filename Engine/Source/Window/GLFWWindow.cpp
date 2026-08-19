// GLFWWindow.cpp
#include "Window/GLFWWindow.h"
#include "Core/Event.h"
#include "Core/Log.h"
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>

namespace Engine {

    static void GLFWErrorCallback(int error, const char* description) {
        Log::Error("GLFW Error (" + std::to_string(error) + "): " + description);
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
            Log::Error("Failed to initialize GLFW!");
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
            Log::Error("Failed to create GLFW window!");
            glfwTerminate();
            return;
        }

        glfwMakeContextCurrent(m_Window);

        // Load OpenGL function pointers via GLAD
        if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
            Log::Error("Failed to initialize GLAD");
        } else {
            Log::Info(std::string("OpenGL Version: ") + (const char*)glGetString(GL_VERSION));
        }
        
        // Set user pointer for callbacks
        glfwSetWindowUserPointer(m_Window, this);
        m_NativeWindow = m_Window;
        // Set VSync
        SetVSync(m_VSync);

        // Framebuffer size callback: update stored props, invoke resize callback and fire resize event
        glfwSetFramebufferSizeCallback(m_Window, [](GLFWwindow* win, int width, int height) {
            auto wnd = (GLFWWindow*)glfwGetWindowUserPointer(win);
            if (!wnd) return;
            wnd->m_Props.Width = width;
            wnd->m_Props.Height = height;
            if (wnd->m_ResizeCallback) wnd->m_ResizeCallback(width, height);
            if (wnd->m_EventCallback) {
                WindowResizeEvent e(width, height);
                wnd->m_EventCallback(e);
            }
        });

        // window close event
        glfwSetWindowCloseCallback(m_Window, [](GLFWwindow* win) {
            auto wnd = (GLFWWindow*)glfwGetWindowUserPointer(win);
            if (wnd && wnd->m_EventCallback) {
                WindowCloseEvent e;
                wnd->m_EventCallback(e);
            }
        });

        // keyboard events
        glfwSetKeyCallback(m_Window, [](GLFWwindow* win, int key, int scancode, int action, int mods) {
            auto wnd = (GLFWWindow*)glfwGetWindowUserPointer(win);
            if (!wnd) return;
            if (wnd->m_EventCallback) {
                switch (action) {
                    case GLFW_PRESS: {
                        KeyPressedEvent e(key, 0);
                        wnd->m_EventCallback(e);
                        break;
                    }
                    case GLFW_RELEASE: {
                        KeyReleasedEvent e(key);
                        wnd->m_EventCallback(e);
                        break;
                    }
                    case GLFW_REPEAT: {
                        KeyPressedEvent e(key, 1);
                        wnd->m_EventCallback(e);
                        break;
                    }
                }
            }
        });

        // mouse button
        glfwSetMouseButtonCallback(m_Window, [](GLFWwindow* win, int button, int action, int mods) {
            auto wnd = (GLFWWindow*)glfwGetWindowUserPointer(win);
            if (!wnd) return;
            if (wnd->m_EventCallback) {
                if (action == GLFW_PRESS) {
                    MouseButtonPressedEvent e(button);
                    wnd->m_EventCallback(e);
                } else if (action == GLFW_RELEASE) {
                    MouseButtonReleasedEvent e(button);
                    wnd->m_EventCallback(e);
                }
            }
        });

        // mouse move
        glfwSetCursorPosCallback(m_Window, [](GLFWwindow* win, double x, double y) {
            auto wnd = (GLFWWindow*)glfwGetWindowUserPointer(win);
            if (wnd && wnd->m_EventCallback) {
                MouseMovedEvent e((float)x, (float)y);
                wnd->m_EventCallback(e);
            }
        });

        // scroll
        glfwSetScrollCallback(m_Window, [](GLFWwindow* win, double xoffset, double yoffset) {
            auto wnd = (GLFWWindow*)glfwGetWindowUserPointer(win);
            if (wnd && wnd->m_EventCallback) {
                MouseScrolledEvent e((float)xoffset, (float)yoffset);
                wnd->m_EventCallback(e);
            }
        });

        // OS file drop (e.g. dragging files in from Explorer)
        glfwSetDropCallback(m_Window, [](GLFWwindow* win, int count, const char** paths) {
            auto wnd = (GLFWWindow*)glfwGetWindowUserPointer(win);
            if (!wnd || !wnd->m_DropCallback) return;
            std::vector<std::string> files;
            files.reserve((size_t)count);
            for (int i = 0; i < count; i++) files.emplace_back(paths[i]);
            wnd->m_DropCallback(files);
        });


        // Initialize renderer
        // Engine::Renderer::Init();
        
        Log::Info("GLFW Window created: " + std::to_string(props.Width) + "x" + std::to_string(props.Height));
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