#include "Scripting/ScriptEngine.h"
#include "Scripting/ScriptModule.h"
#include "Core/Log.h"

#include <windows.h>
#include <filesystem>
#include <unordered_map>
#include <cstdlib>

namespace Engine {

    struct ScriptEngineData {
        std::string BuildDirectory;
        std::string ModuleName; // CMake target name, e.g. "GameScripts"
        HMODULE Module = nullptr;
        int ShadowIndex = 0;
        std::unordered_map<std::string, ScriptFactoryEntry> Factories;
        std::vector<std::string> Names;
    };

    static ScriptEngineData* s_Data = nullptr;

    static std::string BuiltDllPath() {
        return s_Data->BuildDirectory + "/" + s_Data->ModuleName + "/" + s_Data->ModuleName + ".dll";
    }

    static std::string ShadowDllPath() {
        return s_Data->BuildDirectory + "/" + s_Data->ModuleName + "/" +
               s_Data->ModuleName + "_loaded_" + std::to_string(s_Data->ShadowIndex) + ".dll";
    }

    static void UnloadModule() {
        if (s_Data->Module) {
            FreeLibrary(s_Data->Module);
            s_Data->Module = nullptr;
        }
        s_Data->Factories.clear();
        s_Data->Names.clear();
    }

    static bool LoadModule() {
        std::string src = BuiltDllPath();
        if (!std::filesystem::exists(src)) {
            Log::Warn("Script module not built yet: " + src);
            return false;
        }

        s_Data->ShadowIndex++;
        std::string shadow = ShadowDllPath();
        std::error_code ec;
        std::filesystem::copy_file(src, shadow, std::filesystem::copy_options::overwrite_existing, ec);
        if (ec) {
            Log::Error("Failed to stage script module: " + ec.message());
            return false;
        }

        HMODULE mod = LoadLibraryA(shadow.c_str());
        if (!mod) {
            Log::Error("Failed to load script module: " + shadow);
            return false;
        }

        auto getFactories = (GetScriptFactoriesFn)GetProcAddress(mod, "GetScriptFactories");
        if (!getFactories) {
            Log::Error("Script module missing GetScriptFactories export: " + shadow);
            FreeLibrary(mod);
            return false;
        }

        const ScriptFactoryEntry* entries = nullptr;
        int count = 0;
        getFactories(&entries, &count);

        s_Data->Module = mod;
        for (int i = 0; i < count; i++) {
            s_Data->Factories[entries[i].Name] = entries[i];
            s_Data->Names.push_back(entries[i].Name);
        }

        Log::Info("Loaded script module: " + std::to_string(count) + " script class(es) available");
        return true;
    }

    void ScriptEngine::Init(const std::string& buildDirectory, const std::string& moduleName) {
        s_Data = new ScriptEngineData();
        s_Data->BuildDirectory = buildDirectory;
        s_Data->ModuleName = moduleName;
        LoadModule();
    }

    void ScriptEngine::Shutdown() {
        UnloadModule();
        delete s_Data;
        s_Data = nullptr;
    }

    bool ScriptEngine::Reload() {
        Log::Info("Rebuilding scripts (" + s_Data->ModuleName + ")...");
        std::string cmd = "cmake --build \"" + s_Data->BuildDirectory + "\" --target " + s_Data->ModuleName;
        int result = std::system(cmd.c_str());
        if (result != 0) {
            Log::Error("Script build failed (exit code " + std::to_string(result) + ")");
            return false;
        }

        UnloadModule();
        bool ok = LoadModule();
        if (ok) Log::Info("Scripts reloaded.");
        return ok;
    }

    bool ScriptEngine::CreateScript(const std::string& className, void*& outInstance, void (*&outDestroy)(void*)) {
        auto it = s_Data->Factories.find(className);
        if (it == s_Data->Factories.end()) return false;
        outInstance = it->second.Create();
        outDestroy = it->second.Destroy;
        return true;
    }

    bool ScriptEngine::IsClassKnown(const std::string& className) {
        return s_Data->Factories.count(className) > 0;
    }

    const std::vector<std::string>& ScriptEngine::GetAvailableScripts() {
        return s_Data->Names;
    }

    bool ScriptEngine::IsLoaded() {
        return s_Data->Module != nullptr;
    }

}
