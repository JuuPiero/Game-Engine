// Core/ImGuiLayer.h
#pragma once
#include "Window/Window.h"

namespace Engine {

    class ImGuiLayer {
    public:
        ImGuiLayer(Window* window);
        ~ImGuiLayer();

        void Begin();
        void End();

    private:
        Window* m_Window;
    };

}