#pragma once
#include "Scene/Entity.h"

// Lists entities in the active scene and lets the user select, create and delete them.
class SceneHierarchyPanel {
public:
    void SetContext(Engine::Scene* scene);

    // Returns the entity selected this frame, or the previous selection if unchanged.
    Engine::Entity OnImGuiRender(Engine::Entity selected);

private:
    Engine::Scene* m_Scene = nullptr;
};
