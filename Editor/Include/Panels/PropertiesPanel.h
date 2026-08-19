#pragma once
#include "Scene/Entity.h"

// Inspector-style panel: shows, edits and adds/removes components on the selected
// entity, similar to Unity's Inspector for a GameObject.
class PropertiesPanel {
public:
    void SetContext(Engine::Scene* scene);
    void OnImGuiRender(Engine::Entity selected);

private:
    Engine::Scene* m_Scene = nullptr;
};
