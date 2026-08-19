#include "EditorLayer.h"

Engine::Application* Engine::CreateApplication() {
    return new EditorLayer();
}

int main() {
    auto app = Engine::CreateApplication();
    app->Run();
    delete app;
    return 0;
}
