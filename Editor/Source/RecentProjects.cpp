#include "RecentProjects.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <cstdlib>
#include <filesystem>
#include <algorithm>

using json = nlohmann::json;

static std::string GetFilePath() {
    const char* appData = std::getenv("APPDATA");
    std::filesystem::path dir = appData ? std::filesystem::path(appData) / "GameEngine"
                                         : std::filesystem::path("GameEngineConfig");
    std::filesystem::create_directories(dir);
    return (dir / "RecentProjects.json").string();
}

static void WriteList(const std::vector<RecentProjectEntry>& list) {
    json root;
    json arr = json::array();
    for (auto& e : list) arr.push_back({ { "Name", e.Name }, { "Path", e.Path } });
    root["Recent"] = arr;

    std::ofstream file(GetFilePath());
    if (file.is_open()) file << root.dump(2);
}

std::vector<RecentProjectEntry> RecentProjects::Load() {
    std::vector<RecentProjectEntry> result;
    std::ifstream file(GetFilePath());
    if (!file.is_open()) return result;

    json root;
    try {
        file >> root;
    } catch (...) {
        return result;
    }

    for (auto& entry : root.value("Recent", json::array())) {
        RecentProjectEntry e;
        e.Name = entry.value("Name", std::string("Project"));
        e.Path = entry.value("Path", std::string());
        if (!e.Path.empty() && std::filesystem::exists(e.Path)) {
            result.push_back(e);
        }
    }
    return result;
}

void RecentProjects::Add(const std::string& name, const std::string& path) {
    auto list = Load();
    list.erase(std::remove_if(list.begin(), list.end(),
        [&](const RecentProjectEntry& e) { return e.Path == path; }), list.end());
    list.insert(list.begin(), RecentProjectEntry{ name, path });
    if (list.size() > 10) list.resize(10);
    WriteList(list);
}

void RecentProjects::Remove(const std::string& path) {
    auto list = Load();
    list.erase(std::remove_if(list.begin(), list.end(),
        [&](const RecentProjectEntry& e) { return e.Path == path; }), list.end());
    WriteList(list);
}
