#pragma once
#include <string>
#include <vector>

namespace Engine {

    // Loads a hot-reloadable script module (a separate DLL of ScriptableEntity
    // subclasses, see GameScripts/) and lets Scene create instances by class name.
    //
    // Reload() rebuilds and reloads the DLL, but does NOT hot-swap already-running
    // script instances in place (that would require preserving their field state
    // across the swap). New code takes effect the next time you press Play.
    class ScriptEngine {
    public:
        static void Init(const std::string& buildDirectory, const std::string& moduleName);
        static void Shutdown();

        // Rebuilds the module (via `cmake --build`) and reloads it. Safe to call only
        // while not Playing — existing script instances keep pointing at the old code.
        static bool Reload();

        // Instance/Destroy are paired: Destroy must be called with exactly the Instance
        // it was returned alongside, since both run inside the module that allocated it.
        static bool CreateScript(const std::string& className, void*& outInstance, void (*&outDestroy)(void*));

        static bool IsClassKnown(const std::string& className);
        static const std::vector<std::string>& GetAvailableScripts();
        static bool IsLoaded();
    };

}
