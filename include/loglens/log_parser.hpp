#pragma once
#include "log_entry.hpp"
#include <string>

namespace loglens {
class LogParser {
public:
    LogEntry parse(const std::string& line) const;
private:
    static std::string trim(const std::string& value);
};
}
