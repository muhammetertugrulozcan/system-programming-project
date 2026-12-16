#ifndef SIS_LOGGER_HPP
#define SIS_LOGGER_HPP

#include <string>

namespace sis {

enum class LogLevel {
    INFO,
    WARN,
    ERROR
};

class Logger {
public:
    static void log(LogLevel level, const std::string& message);
    static void info(const std::string& message);
    static void warn(const std::string& message);
    static void error(const std::string& message);

private:
    static std::string level_to_string(LogLevel level);
    static std::string current_timestamp();
};

}  // namespace sis

#endif  // SIS_LOGGER_HPP
