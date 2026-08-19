#pragma once
#include "Window/Window.h"
#include "Application.h"
#include <utility>
#include <GLFW/glfw3.h>

namespace Engine {

    // simple static input helper that queries GLFW directly using the current
    // application's window. This is acceptable for small engines; in larger
    // projects you might abstract away the backend.
    class Input {
    public:
        static bool IsKeyPressed(int keycode) {
            auto window = static_cast<GLFWwindow*>(Application::Get().GetWindow()->GetNativeWindow());
            int state = glfwGetKey(window, keycode);
            return state == GLFW_PRESS || state == GLFW_REPEAT;
        }

        static bool IsMouseButtonPressed(int button) {
            auto window = static_cast<GLFWwindow*>(Application::Get().GetWindow()->GetNativeWindow());
            return glfwGetMouseButton(window, button) == GLFW_PRESS;
        }

        static std::pair<float, float> GetMousePosition() {
            auto window = static_cast<GLFWwindow*>(Application::Get().GetWindow()->GetNativeWindow());
            double x, y;
            glfwGetCursorPos(window, &x, &y);
            return {(float)x, (float)y};
        }

        static float GetMouseX() { return GetMousePosition().first; }
        static float GetMouseY() { return GetMousePosition().second; }
    };

} // namespace Engine
