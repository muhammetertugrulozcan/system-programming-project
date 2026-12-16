#include "logger.hpp"

#include <chrono>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>

namespace sis {

namespace {
std::mutex g_log_mutex;
}  // namespace

std::string Logger::level_to_string(LogLevel level) {
    switch (level) {
        case LogLevel::INFO:
            return "INFO";
        case LogLevel::WARN:
            return "WARN";
        case LogLevel::ERROR:
            return "ERROR";
    }
    return "INFO";
}

std::string Logger::current_timestamp() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm local_tm{};
    localtime_r(&now_time, &local_tm);

    std::ostringstream oss;
    oss << std::put_time(&local_tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

void Logger::log(LogLevel level, const std::string& message) {
    std::lock_guard<std::mutex> lock(g_log_mutex);
    const std::string formatted =
        "[" + current_timestamp() + "] [" + level_to_string(level) + "] " + message;

    if (level == LogLevel::ERROR) {
        std::cerr << formatted << "\n";
    } else {
        std::clog << formatted << "\n";
    }

    const char* log_file = std::getenv("SIS_LOG_FILE");
    if (log_file != nullptr && std::string(log_file).size() > 0) {
        std::ofstream ofs(log_file, std::ios::app);
        if (ofs.is_open()) {
            ofs << formatted << "\n";
        }
    }
}

void Logger::info(const std::string& message) {
    log(LogLevel::INFO, message);
}

void Logger::warn(const std::string& message) {
    log(LogLevel::WARN, message);
}

void Logger::error(const std::string& message) {
    log(LogLevel::ERROR, message);
}

}  // namespace sis
