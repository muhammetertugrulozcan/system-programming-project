#include <cstdlib>
#include <iostream>
#include <pqxx/pqxx>
#include <stdexcept>
#include <string>

namespace {

std::string get_env_required(const char* name) {
    const char* value = std::getenv(name);
    if (value == nullptr || std::string(value).empty()) {
        throw std::runtime_error(std::string("Missing required environment variable: ") + name);
    }
    return std::string(value);
}

std::string get_env_or_default(const char* name, const std::string& default_value) {
    const char* value = std::getenv(name);
    if (value == nullptr || std::string(value).empty()) {
        return default_value;
    }
    return std::string(value);
}

}  // namespace

int main() {
    try {
        const std::string host = get_env_or_default("DB_HOST", "sis-postgres");
        const std::string port = get_env_or_default("DB_PORT", "5432");
        const std::string dbname = get_env_required("POSTGRES_DB");
        const std::string user = get_env_required("POSTGRES_USER");
        const std::string password = get_env_required("POSTGRES_PASSWORD");

        const std::string conn_str =
            "host=" + host +
            " port=" + port +
            " dbname=" + dbname +
            " user=" + user +
            " password=" + password;

        pqxx::connection conn(conn_str);
        pqxx::work txn(conn);
        pqxx::result res = txn.exec("SELECT version();");
        txn.commit();

        std::cout << "Connected to PostgreSQL database: " << conn.dbname() << "\n";
        std::cout << "PostgreSQL version: " << res[0][0].as<std::string>() << "\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Database connection error: " << e.what() << "\n";
        return 1;
    }
}
