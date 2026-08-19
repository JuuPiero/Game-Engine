#pragma once
#include "Scene/Scene.h"
#include <entt.hpp>
#include <cassert>
#include <cstdint>
#include <utility>

namespace Engine {

    // Thin, copyable handle into a Scene's entt::registry — the "GameObject" of this
    // engine's Unity-like component model. Add/Get/Has/Remove mirror Unity's
    // AddComponent<T>()/GetComponent<T>() shape; the ECS storage is an implementation
    // detail behind this handle.
    class Entity {
    public:
        Entity() = default;
        Entity(entt::entity handle, Scene* scene);
        Entity(const Entity&) = default;

        template<typename T, typename... Args>
        T& AddComponent(Args&&... args) {
            assert(!HasComponent<T>() && "Entity already has this component!");
            return m_Scene->GetRegistry().emplace<T>(m_Handle, std::forward<Args>(args)...);
        }

        template<typename T, typename... Args>
        T& AddOrReplaceComponent(Args&&... args) {
            return m_Scene->GetRegistry().emplace_or_replace<T>(m_Handle, std::forward<Args>(args)...);
        }

        template<typename T>
        T& GetComponent() {
            assert(HasComponent<T>() && "Entity does not have this component!");
            return m_Scene->GetRegistry().get<T>(m_Handle);
        }

        template<typename T>
        bool HasComponent() const {
            return m_Scene->GetRegistry().all_of<T>(m_Handle);
        }

        template<typename T>
        void RemoveComponent() {
            assert(HasComponent<T>() && "Entity does not have this component!");
            m_Scene->GetRegistry().remove<T>(m_Handle);
        }

        entt::entity GetHandle() const { return m_Handle; }
        Scene* GetScene() const { return m_Scene; }
        uint32_t GetID() const { return (uint32_t)m_Handle; }

        operator bool() const { return m_Handle != entt::null && m_Scene != nullptr; }
        bool operator==(const Entity& other) const { return m_Handle == other.m_Handle && m_Scene == other.m_Scene; }
        bool operator!=(const Entity& other) const { return !(*this == other); }

    private:
        entt::entity m_Handle{ entt::null };
        Scene* m_Scene = nullptr;
    };

}
