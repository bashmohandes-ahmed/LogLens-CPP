#pragma once
#include "analyzer.hpp"
#include <string>
#include <vector>

namespace loglens {
class Exporter {
public:
    static bool write_csv(const std::string& path, const std::vector<LogEntry>& entries, std::string& error);
    static bool write_json(const std::string& path, const Analysis& analysis, std::string& error);
private:
    static std::string csv_escape(const std::string& value);
    static std::string json_escape(const std::string& value);
};
}
