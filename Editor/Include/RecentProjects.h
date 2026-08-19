#pragma once
#include <string>
#include <vector>

struct RecentProjectEntry {
    std::string Name;
    std::string Path; // path to the .gproj file
};

// Persists the Hub's recent-projects list to %APPDATA%/GameEngine/RecentProjects.json.
class RecentProjects {
public:
    static std::vector<RecentProjectEntry> Load();
    static void Add(const std::string& name, const std::string& path);
    static void Remove(const std::string& path);
};
