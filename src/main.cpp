#include "loglens/analyzer.hpp"
#include "loglens/exporter.hpp"
#include "loglens/log_parser.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace {
void usage() {
    std::cout <<
        "LogLens - command-line log analyzer\n\n"
        "Usage: loglens --input FILE [options]\n"
        "  --level LEVEL       Keep entries at or above TRACE/DEBUG/INFO/WARNING/ERROR/FATAL\n"
        "  --contains TEXT     Keep entries whose message contains TEXT (case-insensitive)\n"
        "  --csv FILE          Export filtered entries as CSV\n"
        "  --json FILE         Export analysis as JSON\n"
        "  --version           Show version\n"
        "  --help              Show this help\n";
}
}
int main(int argc, char* argv[]) {
    std::string input, csv_path, json_path, contains;
    loglens::Level minimum = loglens::Level::Trace;
    bool level_set = false;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        auto value = [&](const char* option) -> std::string {
            if (i + 1 >= argc) {
                std::cerr << "Missing value for " << option << '\n';
                std::exit(2);
            }
            std::string taken = argv[++i];
            if (taken.empty()) {
                std::cerr << "Empty value for " << option << '\n';
                std::exit(2);
            }
            return taken;
        };
        if (arg == "--help" || arg == "-h") { usage(); return 0; }
        if (arg == "--version" || arg == "-V") { std::cout << "loglens 1.0.0\n"; return 0; }
        if (arg == "--input" || arg == "-i") input = value("--input");
        else if (arg == "--level") {
            minimum = loglens::level_from_string(value("--level"));
            if (minimum == loglens::Level::Unknown) {
                std::cerr << "Invalid log level.\n"; return 2;
            }
            level_set = true;
        } else if (arg == "--contains") contains = value("--contains");
        else if (arg == "--csv") csv_path = value("--csv");
        else if (arg == "--json") json_path = value("--json");
        else { std::cerr << "Unknown option: " << arg << '\n'; usage(); return 2; }
    }
    if (input.empty()) { std::cerr << "An input file is required.\n"; usage(); return 2; }
    if (csv_path.empty() && json_path.empty() && contains.empty() && !level_set) {
        // Plain summary run is fine; nothing extra to validate.
    }
    std::error_code ec;
    if (!std::filesystem::is_regular_file(input, ec)) {
        std::cerr << "Input is not a readable file: " << input << '\n';
        return 1;
    }

    std::ifstream file(input);
    if (!file) { std::cerr << "Cannot open input file: " << input << '\n'; return 1; }
    loglens::LogParser parser;
    std::vector<loglens::LogEntry> entries;
    std::string line;
    while (std::getline(file, line)) entries.push_back(parser.parse(line));

    loglens::Analyzer analyzer;
    auto filtered = analyzer.filter_level(entries, minimum);
    if (!contains.empty()) filtered = analyzer.filter_text(filtered, contains);
    const auto report = analyzer.run(filtered);

    std::cout << "LogLens report\n"
              << "--------------\n"
              << "Input lines: " << entries.size() << '\n'
              << "Matched lines: " << filtered.size() << '\n'
              << "Errors/Fatal: " << report.errors.size() << '\n';
    for (const auto& item : report.counts)
        std::cout << loglens::to_string(item.first) << ": " << item.second << '\n';

    std::string error;
    if (!csv_path.empty() && !loglens::Exporter::write_csv(csv_path, filtered, error)) {
        std::cerr << error << '\n'; return 1;
    }
    if (!json_path.empty() && !loglens::Exporter::write_json(json_path, report, error)) {
        std::cerr << error << '\n'; return 1;
    }
    return 0;
}
