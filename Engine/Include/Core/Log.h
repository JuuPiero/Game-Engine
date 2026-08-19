#pragma once
#include <string>
#include <deque>

namespace Engine {

    enum class LogLevel {
        Trace = 0,
        Info,
        Warn,
        Error
    };

    struct LogEntry {
        LogLevel Level;
        std::string Message;
    };

    // Minimal in-memory log used by the engine and consumed by the editor's Console panel.
    class Log {
    public:
        static void Trace(const std::string& message);
        static void Info(const std::string& message);
        static void Warn(const std::string& message);
        static void Error(const std::string& message);

        static const std::deque<LogEntry>& GetEntries() { return s_Entries; }
        static void Clear() { s_Entries.clear(); }

    private:
        static void Push(LogLevel level, const std::string& message);

        static std::deque<LogEntry> s_Entries;
        static const size_t s_MaxEntries = 500;
    };

}
