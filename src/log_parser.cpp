#include "loglens/log_parser.hpp"
#include <algorithm>
#include <cctype>
#include <regex>

namespace loglens {
std::string LogParser::trim(const std::string& value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    const auto last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

LogEntry LogParser::parse(const std::string& line) const {
    LogEntry entry;
    entry.raw = line;
    // Supported forms:
    // 2026-12-18 10:20:30 [ERROR] database connection failed
    // 2026-12-18T10:20:30Z ERROR database connection failed
    static const std::regex pattern(
        R"(^\s*(\d{4}-\d{2}-\d{2}[T ]\d{2}:\d{2}:\d{2}(?:\.\d+)?Z?)\s+(?:\[([A-Za-z]+)\]|([A-Za-z]+))\s*(.*)$)");
    std::smatch match;
    if (std::regex_match(line, match, pattern)) {
        entry.timestamp = match[1].str();
        const std::string label = match[2].matched ? match[2].str() : match[3].str();
        entry.level = level_from_string(label);
        entry.message = trim(match[4].str());
    } else {
        entry.level = Level::Unknown;
        entry.message = trim(line);
    }
    return entry;
}
}
