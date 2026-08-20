#pragma once

namespace Engine {

    class ScriptableEntity;

    // One entry per ScriptableEntity subclass a script module DLL exposes. Both Create
    // and Destroy run inside the DLL that registered them — the host process never
    // allocates/frees this memory itself, which avoids cross-DLL heap mismatches.
    struct ScriptFactoryEntry {
        const char* Name;
        ScriptableEntity* (*Create)();
        void (*Destroy)(void* instance);
    };

    // A script module DLL exports exactly this function (see EXPORT_SCRIPT_MODULE in
    // Scripting/ScriptRegistration.h). Raw pointer + count, not a container, so the
    // ABI doesn't depend on both sides using the same STL allocator instance.
    using GetScriptFactoriesFn = void (*)(const ScriptFactoryEntry**, int*);

}
