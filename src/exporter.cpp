#include "loglens/exporter.hpp"
#include "loglens/log_entry.hpp"
#include <fstream>

namespace loglens {
std::string Exporter::csv_escape(const std::string& value) {
    std::string out = "\"";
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
            default:
                if (c < 0x20) out += ' ';
                else out += static_cast<char>(c);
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
