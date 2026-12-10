#include "database.hpp"
#include "logger.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        const auto config = sis::DbConfig::from_env();
        sis::Database db(config);
        db.initialize_schema("sql/init.sql");

        std::cout << "Connected to PostgreSQL database: " << db.database_name() << "\n";
        std::cout << "PostgreSQL version: " << db.server_version() << "\n";
        std::cout << "Current student records: " << db.student_count() << "\n";
        return 0;
    } catch (const std::exception& e) {
        sis::Logger::error(std::string("Application error: ") + e.what());
        return 1;
    }
}
