#pragma once
#include <string>
#include <memory>
#include <filesystem>

namespace Engine {

    struct ProjectConfig {
        std::string Name = "Untitled";
        std::string StartScene = "Assets/Scene.json"; // relative to the project directory
    };

    // Roots an Assets folder + a start scene on disk — the minimal unit Unity/Godot's
    // project picker opens. One process has at most one active Project at a time.
    class Project {
    public:
        static std::shared_ptr<Project> New(const std::string& name, const std::filesystem::path& parentDirectory);
        static std::shared_ptr<Project> Load(const std::filesystem::path& projectFile);
        bool Save();

        ProjectConfig& GetConfig() { return m_Config; }
        const std::filesystem::path& GetProjectDirectory() const { return m_ProjectDirectory; }
        const std::filesystem::path& GetProjectFilePath() const { return m_ProjectFilePath; }
        std::filesystem::path GetAssetsDirectory() const { return m_ProjectDirectory / "Assets"; }
        std::filesystem::path GetStartScenePath() const { return m_ProjectDirectory / m_Config.StartScene; }

        static const std::shared_ptr<Project>& GetActive() { return s_ActiveProject; }
        static void SetActive(const std::shared_ptr<Project>& project) { s_ActiveProject = project; }

    private:
        ProjectConfig m_Config;
        std::filesystem::path m_ProjectDirectory;
        std::filesystem::path m_ProjectFilePath;

        static std::shared_ptr<Project> s_ActiveProject;
    };

}
