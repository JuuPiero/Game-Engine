#pragma once
#include "Scene/Scene.h"
#include <string>

namespace Engine {

    // Saves/loads a Scene to a simple JSON file — one entity per object, one key per
    // component the entity has. Not a general asset format, just enough to persist
    // an editor scene across sessions.
    class SceneSerializer {
    public:
        explicit SceneSerializer(Scene* scene) : m_Scene(scene) {}

        bool Serialize(const std::string& filepath);
        bool Deserialize(const std::string& filepath);

    private:
        Scene* m_Scene;
    };

}
