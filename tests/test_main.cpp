#include "loglens/analyzer.hpp"
#include "loglens/log_parser.hpp"
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    loglens::LogParser parser;
    const auto entry = parser.parse("2026-12-18 10:20:30 [ERROR] database unavailable");
    assert(entry.timestamp == "2026-12-18 10:20:30");
    assert(entry.level == loglens::Level::Error);
    assert(entry.message == "database unavailable");

    const auto plain = parser.parse("unstructured diagnostic line");
    assert(plain.level == loglens::Level::Unknown);

    std::vector<loglens::LogEntry> entries{
        entry,
        parser.parse("2026-12-18T10:21:00Z INFO service started"),
        parser.parse("2026-12-18T10:22:00Z FATAL disk failure")
    };
    loglens::Analyzer analyzer;
    const auto report = analyzer.run(entries);
    assert(report.total == 3);
    assert(report.errors.size() == 2);
    assert(analyzer.filter_level(entries, loglens::Level::Error).size() == 2);
    assert(analyzer.filter_text(entries, "SERVICE").size() == 1);

    std::cout << "All LogLens tests passed.\n";
    return 0;
}
