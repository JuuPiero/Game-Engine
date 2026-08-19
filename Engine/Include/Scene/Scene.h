#pragma once
#include <entt.hpp>
#include <string>
#include <cstdint>

namespace Engine {

    class Entity;

    class Scene {
    public:
        Scene() = default;
        ~Scene();

        Entity CreateEntity(const std::string& name = std::string());
        void DestroyEntity(Entity entity);

        // Enter/leave "Play": starts physics and runs OnAwake then OnStart on every
        // native script (Unity's Awake-before-any-Start ordering), and the reverse for
        // stop. Edit-mode rendering never calls these, so editing a scene never simulates it.
        void OnRuntimeStart();
        void OnRuntimeStop();
        void OnUpdateRuntime(float deltaTime);

        // Keeps non-fixed-aspect cameras in sync with the viewport/framebuffer size.
        void OnViewportResize(uint32_t width, uint32_t height);
        Entity GetPrimaryCameraEntity();

        template<typename... Components>
        auto GetAllEntitiesWith() {
            return m_Registry.view<Components...>();
        }

        entt::registry& GetRegistry() { return m_Registry; }

        const std::string& GetName() const { return m_Name; }
        void SetName(const std::string& name) { m_Name = name; }

    private:
        void OnPhysicsStart();
        void OnPhysicsStop();

        std::string m_Name = "Untitled Scene";
        entt::registry m_Registry;
        void* m_PhysicsWorld = nullptr; // b2World*, only non-null between OnPhysicsStart/OnPhysicsStop
    };

}
