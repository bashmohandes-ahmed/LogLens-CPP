#include "loglens/analyzer.hpp"
#include <algorithm>
#include <cctype>

namespace loglens {
Analysis Analyzer::run(const std::vector<LogEntry>& entries) const {
    Analysis result;
    result.total = entries.size();
    result.entries = entries;
    for (const auto& entry : entries) {
        ++result.counts[entry.level];
        if (entry.level == Level::Error || entry.level == Level::Fatal) {
            result.errors.push_back(entry);
        }
    }
    return result;
}

std::vector<LogEntry> Analyzer::filter_level(const std::vector<LogEntry>& entries, Level minimum) const {
    std::vector<LogEntry> filtered;
    const int threshold = severity_rank(minimum);
    std::copy_if(entries.begin(), entries.end(), std::back_inserter(filtered),
        [threshold](const LogEntry& entry) {
            return severity_rank(entry.level) >= threshold;
        });
    return filtered;
}

std::vector<LogEntry> Analyzer::filter_text(const std::vector<LogEntry>& entries, const std::string& needle) const {
    std::string target = needle;
    std::transform(target.begin(), target.end(), target.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    std::vector<LogEntry> filtered;
    for (const auto& entry : entries) {
        std::string text = entry.message;
        std::transform(text.begin(), text.end(), text.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (text.find(target) != std::string::npos) filtered.push_back(entry);
    }
    return filtered;
}
}
