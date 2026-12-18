#pragma once
#include "log_entry.hpp"
#include <cstddef>
#include <map>
#include <string>
#include <vector>

namespace loglens {
struct Analysis {
    std::size_t total{0};
    std::map<Level, std::size_t> counts;
    std::vector<LogEntry> entries;
    std::vector<LogEntry> errors;
};

class Analyzer {
public:
    Analysis run(const std::vector<LogEntry>& entries) const;
    std::vector<LogEntry> filter_level(const std::vector<LogEntry>& entries, Level minimum) const;
    std::vector<LogEntry> filter_text(const std::vector<LogEntry>& entries, const std::string& needle) const;
};
}
