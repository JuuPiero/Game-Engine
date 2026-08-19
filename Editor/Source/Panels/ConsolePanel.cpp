#include "Panels/ConsolePanel.h"
#include "Core/Log.h"
#include <imgui.h>

static ImVec4 LevelColor(Engine::LogLevel level) {
    switch (level) {
        case Engine::LogLevel::Trace: return ImVec4(0.6f, 0.6f, 0.6f, 1.0f);
        case Engine::LogLevel::Info:  return ImVec4(0.85f, 0.85f, 0.85f, 1.0f);
        case Engine::LogLevel::Warn:  return ImVec4(0.95f, 0.75f, 0.2f, 1.0f);
        case Engine::LogLevel::Error: return ImVec4(0.95f, 0.3f, 0.3f, 1.0f);
    }
    return ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
}

void ConsolePanel::OnImGuiRender() {
    ImGui::Begin("Console");

    if (ImGui::Button("Clear")) {
        Engine::Log::Clear();
    }
    ImGui::Separator();

    ImGui::BeginChild("ConsoleScroll", ImVec2(0, 0), false, ImGuiWindowFlags_HorizontalScrollbar);
    for (const auto& entry : Engine::Log::GetEntries()) {
        ImGui::PushStyleColor(ImGuiCol_Text, LevelColor(entry.Level));
        ImGui::TextUnformatted(entry.Message.c_str());
        ImGui::PopStyleColor();
    }
    if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) {
        ImGui::SetScrollHereY(1.0f);
    }
    ImGui::EndChild();

    ImGui::End();
}
