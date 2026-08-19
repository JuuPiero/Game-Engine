#include "Utils/PlatformUtils.h"
#include "Application.h"

#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

#include <commdlg.h>
#include <shlobj.h>
#include <shellapi.h>

namespace Engine {

    static HWND GetOwnerWindow() {
        auto native = Application::Get().GetWindow()->GetNativeWindow();
        return native ? glfwGetWin32Window((GLFWwindow*)native) : nullptr;
    }

    std::string FileDialogs::OpenFile(const char* filter) {
        OPENFILENAMEA ofn;
        CHAR szFile[260] = { 0 };
        ZeroMemory(&ofn, sizeof(OPENFILENAME));
        ofn.lStructSize = sizeof(OPENFILENAME);
        ofn.hwndOwner = GetOwnerWindow();
        ofn.lpstrFile = szFile;
        ofn.nMaxFile = sizeof(szFile);
        ofn.lpstrFilter = filter;
        ofn.nFilterIndex = 1;
        ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

        if (GetOpenFileNameA(&ofn) == TRUE) return ofn.lpstrFile;
        return std::string();
    }

    std::string FileDialogs::SaveFile(const char* filter) {
        OPENFILENAMEA ofn;
        CHAR szFile[260] = { 0 };
        ZeroMemory(&ofn, sizeof(OPENFILENAME));
        ofn.lStructSize = sizeof(OPENFILENAME);
        ofn.hwndOwner = GetOwnerWindow();
        ofn.lpstrFile = szFile;
        ofn.nMaxFile = sizeof(szFile);
        ofn.lpstrFilter = filter;
        ofn.nFilterIndex = 1;
        ofn.Flags = OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR | OFN_OVERWRITEPROMPT;

        if (GetSaveFileNameA(&ofn) == TRUE) return ofn.lpstrFile;
        return std::string();
    }

    std::string FileDialogs::SelectFolder() {
        BROWSEINFOA bi = { 0 };
        bi.hwndOwner = GetOwnerWindow();
        bi.lpszTitle = "Select a folder";
        bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;

        LPITEMIDLIST pidl = SHBrowseForFolderA(&bi);
        if (pidl == nullptr) return std::string();

        CHAR path[MAX_PATH];
        std::string result;
        if (SHGetPathFromIDListA(pidl, path)) result = path;
        CoTaskMemFree(pidl);
        return result;
    }

    void FileDialogs::ShowInExplorer(const std::string& path) {
        std::string param = "/select,\"" + path + "\"";
        ShellExecuteA(nullptr, "open", "explorer.exe", param.c_str(), nullptr, SW_SHOWNORMAL);
    }

}
