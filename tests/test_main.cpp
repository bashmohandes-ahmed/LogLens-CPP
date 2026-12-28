#include "loglens/analyzer.hpp"
#include "loglens/exporter.hpp"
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

    // Level aliases and case-insensitivity.
    assert(loglens::level_from_string("warn") == loglens::Level::Warning);
    assert(loglens::level_from_string("ERR") == loglens::Level::Error);
    assert(loglens::level_from_string("critical") == loglens::Level::Fatal);
    assert(loglens::level_from_string("nonsense") == loglens::Level::Unknown);
    assert(loglens::severity_rank(loglens::Level::Fatal) >
           loglens::severity_rank(loglens::Level::Error));
    assert(loglens::severity_rank(loglens::Level::Unknown) < 0);

    // Parser variants: fractional seconds, Z suffix, extra whitespace.
    const auto frac = parser.parse("2026-12-18T10:20:30.123Z [warning]  slow query  ");
    assert(frac.level == loglens::Level::Warning);
    assert(frac.message == "slow query");
    assert(parser.parse("").level == loglens::Level::Unknown);
    assert(parser.parse("   ").message.empty());

    // Filters on empty input stay empty; text filter is case-insensitive.
    assert(analyzer.filter_level({}, loglens::Level::Info).empty());
    assert(analyzer.filter_text(entries, "DISK").size() == 1);
    assert(analyzer.filter_text(entries, "absent").empty());
    assert(report.counts.at(loglens::Level::Error) == 1);

    // Exporter escaping: quotes, formula injection and control characters.
    assert(loglens::Exporter::csv_escape("plain") == "\"plain\"");
    assert(loglens::Exporter::csv_escape("say \"hi\"") == "\"say \"\"hi\"\"\"");
    assert(loglens::Exporter::csv_escape("=2+2") == "\"'=2+2\"");
    assert(loglens::Exporter::csv_escape("@SUM(A1)") == "\"'@SUM(A1)\"");
    assert(loglens::Exporter::json_escape("a\"b") == "a\\\"b");
    assert(loglens::Exporter::json_escape("line\nbreak") == "line\\nbreak");
    assert(loglens::Exporter::json_escape(std::string("bell\a")) == "bell\\u0007");

    std::cout << "All LogLens tests passed.\n";
    return 0;
}
