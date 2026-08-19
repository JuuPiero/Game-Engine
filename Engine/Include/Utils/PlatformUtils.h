#pragma once
#include <string>

namespace Engine {

    // Native OS file/folder pickers. Windows-only for now (matches this engine's
    // current platform scope) — implemented in Source/Platform/Windows.
    class FileDialogs {
    public:
        // filter is a Win32-style double-null-terminated string, e.g.
        // "Game Engine Project (*.gproj)\0*.gproj\0". Returns "" if the user cancels.
        static std::string OpenFile(const char* filter);
        static std::string SaveFile(const char* filter);
        static std::string SelectFolder();

        // Opens Explorer with the given file or folder pre-selected.
        static void ShowInExplorer(const std::string& path);
    };

}
