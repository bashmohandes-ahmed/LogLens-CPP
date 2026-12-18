#pragma once
#include <string>

namespace loglens {
enum class Level { Trace, Debug, Info, Warning, Error, Fatal, Unknown };

struct LogEntry {
    std::string timestamp;
    Level level{Level::Unknown};
    std::string message;
    std::string raw;
};

std::string to_string(Level level);
Level level_from_string(const std::string& value);
int severity_rank(Level level);
}
