#pragma once
#include "Scene/Entity.h"
#include <string>
#include <typeinfo>
#if defined(__GNUC__)
#include <cxxabi.h>
#endif

namespace Engine {

    inline std::string DemangleTypeName(const char* name) {
#if defined(__GNUC__)
        int status = 0;
        char* demangled = abi::__cxa_demangle(name, nullptr, nullptr, &status);
        std::string result = (status == 0 && demangled) ? demangled : name;
        free(demangled);
        return result;
#else
        return name;
#endif
    }

    // Base class for native (C++) behaviours attached via NativeScriptComponent —
    // the equivalent of a Unity MonoBehaviour, resolved at compile time via Bind<T>()
    // instead of a scripting language.
    class ScriptableEntity {
    public:
        virtual ~ScriptableEntity() = default;

        template<typename T>
        T& GetComponent() { return m_Entity.GetComponent<T>(); }

        template<typename T>
        bool HasComponent() const { return m_Entity.HasComponent<T>(); }

    protected:
        // Mirrors Unity's MonoBehaviour message order: every script's OnAwake runs
        // before any script's OnStart, which runs before the first OnUpdate.
        virtual void OnAwake() {}
        virtual void OnStart() {}
        virtual void OnUpdate(float deltaTime) { (void)deltaTime; }
        virtual void OnDestroy() {}

    private:
        Entity m_Entity;
        friend class Scene;
    };

    struct NativeScriptComponent {
        ScriptableEntity* Instance = nullptr;
        std::string ScriptName; // human-readable class name, set by Bind<T>(), shown in the Inspector

        ScriptableEntity* (*InstantiateScript)() = nullptr;
        void (*DestroyScript)(NativeScriptComponent*) = nullptr;

        template<typename T>
        void Bind() {
            InstantiateScript = []() { return static_cast<ScriptableEntity*>(new T()); };
            DestroyScript = [](NativeScriptComponent* nsc) { delete nsc->Instance; nsc->Instance = nullptr; };
            ScriptName = DemangleTypeName(typeid(T).name());
        }
    };

}
