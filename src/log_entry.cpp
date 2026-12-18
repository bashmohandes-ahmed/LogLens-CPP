#include "loglens/log_entry.hpp"
#include <algorithm>
#include <cctype>

namespace loglens {
std::string to_string(Level level) {
    switch (level) {
        case Level::Trace: return "TRACE";
        case Level::Debug: return "DEBUG";
        case Level::Info: return "INFO";
        case Level::Warning: return "WARNING";
        case Level::Error: return "ERROR";
        case Level::Fatal: return "FATAL";
        default: return "UNKNOWN";
    }
}
Level level_from_string(const std::string& value) {
    std::string upper = value;
    std::transform(upper.begin(), upper.end(), upper.begin(),
        [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    if (upper == "TRACE") return Level::Trace;
    if (upper == "DEBUG") return Level::Debug;
    if (upper == "INFO") return Level::Info;
    if (upper == "WARN" || upper == "WARNING") return Level::Warning;
    if (upper == "ERROR" || upper == "ERR") return Level::Error;
    if (upper == "FATAL" || upper == "CRITICAL") return Level::Fatal;
    return Level::Unknown;
}
int severity_rank(Level level) {
    switch (level) {
        case Level::Trace: return 0;
        case Level::Debug: return 1;
        case Level::Info: return 2;
        case Level::Warning: return 3;
        case Level::Error: return 4;
        case Level::Fatal: return 5;
        default: return -1;
    }
}
}
