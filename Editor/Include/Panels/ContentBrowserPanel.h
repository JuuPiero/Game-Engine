#pragma once
#include <filesystem>
#include <string>

// Browses the active project's Assets directory. Files can be dragged out as
// "CONTENT_BROWSER_ITEM" payloads (consumed by drop targets like the Inspector's
// Sprite Renderer texture slot), dragged onto folders within the panel to move them,
// and created/renamed/deleted via a right-click context menu — including generating
// a boilerplate C++ ScriptableEntity header.
class ContentBrowserPanel {
public:
    void SetRootDirectory(const std::filesystem::path& root);
    const std::filesystem::path& GetCurrentDirectory() const { return m_CurrentDirectory; }

    void OnImGuiRender();

    // Copies an externally-dropped file (e.g. from Explorer) into the current directory.
    void ImportFile(const std::filesystem::path& sourceFile);

private:
    void DrawEmptySpaceContextMenu();
    void DrawItemContextMenu(const std::filesystem::path& path);
    void BeginRename(const std::filesystem::path& path);
    void CreateNewScript(const std::string& className);

    std::filesystem::path m_RootDirectory;
    std::filesystem::path m_CurrentDirectory;

    std::filesystem::path m_RenamingPath;
    char m_RenameBuffer[256] = {};
    bool m_RenameFocusPending = false;

    std::filesystem::path m_PendingDelete;
    bool m_OpenNewScriptPopup = false;
    char m_NewScriptNameBuffer[128] = "NewScript";
};
