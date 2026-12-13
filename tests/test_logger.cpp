#include "logger.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <regex>
#include <stdexcept>
#include <string>
#include <unistd.h>

namespace {

int passed = 0;
int failed = 0;

void expect(bool condition, const std::string& name) {
    if (condition) {
        ++passed;
        std::cout << "[PASS] " << name << '\n';
    } else {
        ++failed;
        std::cerr << "[FAIL] " << name << '\n';
    }
}

}  // namespace

int main() {
    char directory[] = "/tmp/sis-logger-test-XXXXXX";

    if (mkdtemp(directory) == nullptr) {
        std::cerr << "Cannot create temporary directory\n";
        return 1;
    }

    const auto path =
        std::filesystem::path(directory) / "test.log";

    try {
        if (setenv("SIS_LOG_FILE", path.c_str(), 1) != 0) {
            throw std::runtime_error("Cannot set log file");
        }

        sis::Logger::info("Information test");
        sis::Logger::warn("Warning test");
        sis::Logger::error("Error test");

        expect(std::filesystem::exists(path),
               "Log file created");

        std::ifstream file(path);
        const std::string content(
            (std::istreambuf_iterator<char>(file)),
            std::istreambuf_iterator<char>());

        expect(content.find("[INFO] Information test") !=
                   std::string::npos,
               "INFO level recorded");

        expect(content.find("[WARN] Warning test") !=
                   std::string::npos,
               "WARN level recorded");

        expect(content.find("[ERROR] Error test") !=
                   std::string::npos,
               "ERROR level recorded");

        const std::regex timestamp(
            R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\])");

        expect(std::regex_search(content, timestamp),
               "Timestamp format");

        sis::Logger::info("Append test");

        std::ifstream updated_file(path);
        const std::string updated(
            (std::istreambuf_iterator<char>(updated_file)),
            std::istreambuf_iterator<char>());

        expect(updated.find("Information test") !=
                   std::string::npos,
               "Previous log entries preserved");

        expect(updated.find("[INFO] Append test") !=
                   std::string::npos,
               "New log entry appended");

        unsetenv("SIS_LOG_FILE");

        sis::Logger::info("Console-only test");

        expect(true, "Logging without file configuration");

    } catch (const std::exception& error) {
        ++failed;
        std::cerr << "[FATAL] " << error.what() << '\n';
    }

    unsetenv("SIS_LOG_FILE");
    std::filesystem::remove_all(directory);

    std::cout << "\n=== Logger Test Summary ===\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "Total:  " << passed + failed << '\n';

    return failed == 0 ? 0 : 1;
}
