#pragma once
#include "Scripting/ScriptModule.h"
#include "Scene/ScriptableEntity.h"
#include <vector>

// Used only inside a script module DLL (see GameScripts/) — not by scripts compiled
// directly into the Editor via NativeScriptComponent::Bind<T>().

namespace Engine {

    inline std::vector<ScriptFactoryEntry>& GetScriptModuleRegistry() {
        static std::vector<ScriptFactoryEntry> registry;
        return registry;
    }

    template<typename T>
    struct ScriptRegistrar {
        explicit ScriptRegistrar(const char* name) {
            GetScriptModuleRegistry().push_back(ScriptFactoryEntry{
                name,
                []() -> ScriptableEntity* { return new T(); },
                [](void* instance) { delete static_cast<T*>(instance); }
            });
        }
    };

}

// Place once per script class, at file scope (typically right after the class body).
// NOTE: only #include the header that contains this exactly once across the module
// (e.g. only from the single .cpp calling EXPORT_SCRIPT_MODULE) — including it from
// more than one translation unit registers the class more than once.
#define REGISTER_SCRIPT(ClassName) \
    static Engine::ScriptRegistrar<ClassName> s_ScriptRegistrar_##ClassName(#ClassName);

// Place once in the whole DLL (one .cpp), after including every script header.
#define EXPORT_SCRIPT_MODULE() \
    extern "C" __declspec(dllexport) void GetScriptFactories(const Engine::ScriptFactoryEntry** outArray, int* outCount) { \
        auto& registry = Engine::GetScriptModuleRegistry(); \
        *outArray = registry.data(); \
        *outCount = (int)registry.size(); \
    }
