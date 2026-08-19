#include "Project/Project.h"
#include "Core/Log.h"
#include <nlohmann/json.hpp>
#include <fstream>

using json = nlohmann::json;

namespace Engine {

    std::shared_ptr<Project> Project::s_ActiveProject;

    std::shared_ptr<Project> Project::New(const std::string& name, const std::filesystem::path& parentDirectory) {
        auto project = std::make_shared<Project>();
        project->m_Config.Name = name;
        project->m_ProjectDirectory = parentDirectory / name;
        project->m_ProjectFilePath = project->m_ProjectDirectory / (name + ".gproj");

        std::filesystem::create_directories(project->GetAssetsDirectory());
        project->Save();
        return project;
    }

    std::shared_ptr<Project> Project::Load(const std::filesystem::path& projectFile) {
        std::ifstream file(projectFile);
        if (!file.is_open()) {
            Log::Error("Could not open project file: " + projectFile.string());
            return nullptr;
        }

        json root;
        try {
            file >> root;
        } catch (const std::exception& ex) {
            Log::Error(std::string("Failed to parse project file: ") + ex.what());
            return nullptr;
        }

        auto project = std::make_shared<Project>();
        project->m_Config.Name = root.value("Name", std::string("Untitled"));
        project->m_Config.StartScene = root.value("StartScene", std::string("Assets/Scene.json"));
        project->m_ProjectFilePath = projectFile;
        project->m_ProjectDirectory = std::filesystem::path(projectFile).parent_path();

        return project;
    }

    bool Project::Save() {
        json root;
        root["Name"] = m_Config.Name;
        root["StartScene"] = m_Config.StartScene;

        std::ofstream file(m_ProjectFilePath);
        if (!file.is_open()) {
            Log::Error("Could not open project file for writing: " + m_ProjectFilePath.string());
            return false;
        }
        file << root.dump(2);
        return true;
    }

}
