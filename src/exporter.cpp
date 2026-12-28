#include "loglens/exporter.hpp"
#include "loglens/log_entry.hpp"
#include <fstream>

namespace loglens {
std::string Exporter::csv_escape(const std::string& value) {
    std::string out = "\"";
    // Neutralise spreadsheet formula injection: a log message starting with
    // =, +, - or @ must not execute as a formula when the CSV is opened.
    if (!value.empty() && (value[0] == '=' || value[0] == '+' ||
                           value[0] == '-' || value[0] == '@')) {
        out += '\'';
    }
    for (char c : value) {
        if (c == '"') out += "\"\"";
        else out += c;
    }
    return out + "\"";
}
std::string Exporter::json_escape(const std::string& value) {
    std::string out;
    for (unsigned char c : value) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            case '\b': out += "\\\\b"; break;
            case '\f': out += "\\\\f"; break;
            default:
                if (c < 0x20) {
                    // Preserve control characters as \u00XX instead of
                    // silently replacing them with a space.
                    const char* hex = "0123456789abcdef";
                    out += "\\\\u00";
                    out += hex[(c >> 4) & 0xF];
                    out += hex[c & 0xF];
                } else {
                    out += static_cast<char>(c);
                }
        }
    }
    return out;
}
bool Exporter::write_csv(const std::string& path, const std::vector<LogEntry>& entries, std::string& error) {
    std::ofstream out(path);
    if (!out) { error = "Cannot open output file: " + path; return false; }
    out << "timestamp,level,message\n";
    for (const auto& entry : entries) {
        out << csv_escape(entry.timestamp) << ','
            << csv_escape(to_string(entry.level)) << ','
            << csv_escape(entry.message) << '\n';
    }
    if (!out.good()) { error = "Failed while writing: " + path; return false; }
    return true;
}
bool Exporter::write_json(const std::string& path, const Analysis& analysis, std::string& error) {
    std::ofstream out(path);
    if (!out) { error = "Cannot open output file: " + path; return false; }
    out << "{\n  \"total\": " << analysis.total << ",\n  \"counts\": {";
    bool first = true;
    for (const auto& item : analysis.counts) {
        out << (first ? "\n" : ",\n") << "    \"" << to_string(item.first) << "\": " << item.second;
        first = false;
    }
    if (!first) out << '\n';
    out << "  },\n  \"entries\": [";
    for (std::size_t i = 0; i < analysis.entries.size(); ++i) {
        const auto& entry = analysis.entries[i];
        out << (i == 0 ? "\n" : ",\n")
            << "    {\"timestamp\":\"" << json_escape(entry.timestamp)
            << "\",\"level\":\"" << to_string(entry.level)
            << "\",\"message\":\"" << json_escape(entry.message) << "\"}";
    }
    if (!analysis.entries.empty()) out << '\n';
    out << "  ]\n}\n";
    if (!out.good()) { error = "Failed while writing: " + path; return false; }
    return true;
}
}
