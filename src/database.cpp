#include "database.hpp"
#include "logger.hpp"

#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace sis {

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

DbConfig DbConfig::from_env() {
    DbConfig cfg;
    cfg.host = get_env_or_default("DB_HOST", "sis-postgres");
    cfg.port = get_env_or_default("DB_PORT", "5432");
    cfg.dbname = get_env_required("POSTGRES_DB");
    cfg.user = get_env_required("POSTGRES_USER");
    cfg.password = get_env_required("POSTGRES_PASSWORD");
    return cfg;
}

std::string DbConfig::connection_string() const {
    return "host=" + host +
           " port=" + port +
           " dbname=" + dbname +
           " user=" + user +
           " password=" + password;
}

Database::Database(const DbConfig& config) {
    Logger::info("Connecting to PostgreSQL at " + config.host + ":" + config.port +
                 " (db=" + config.dbname + ")...");
    conn_ = std::make_unique<pqxx::connection>(config.connection_string());
    if (!conn_->is_open()) {
        throw std::runtime_error("Failed to open PostgreSQL connection.");
    }
    Logger::info("Connected to PostgreSQL database: " + std::string(conn_->dbname()));
}

bool Database::is_connected() const {
    return conn_ != nullptr && conn_->is_open();
}

std::string Database::database_name() const {
    if (!is_connected()) {
        return "";
    }
    return std::string(conn_->dbname());
}

std::string Database::server_version() {
    pqxx::work txn(*conn_);
    pqxx::result res = txn.exec("SELECT version();");
    txn.commit();
    return res[0][0].as<std::string>();
}

void Database::initialize_schema(const std::string& sql_file_path) {
    std::ifstream file(sql_file_path);
    if (!file.is_open()) {
        throw std::runtime_error("Unable to open schema SQL file: " + sql_file_path);
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();
    const std::string sql = buffer.str();

    try {
        pqxx::work txn(*conn_);
        txn.exec(sql);
        txn.commit();
        Logger::info("Database schema initialized successfully from " + sql_file_path);
    } catch (const std::exception& e) {
        Logger::error(std::string("Schema initialization failed (rolled back): ") + e.what());
        throw;
    }
}

int Database::student_count() {
    pqxx::work txn(*conn_);
    pqxx::result res = txn.exec("SELECT COUNT(*) FROM students;");
    txn.commit();
    return res[0][0].as<int>();
}

pqxx::connection& Database::raw_connection() {
    if (!is_connected()) {
        throw std::runtime_error("Database connection is not open.");
    }
    return *conn_;
}

}  // namespace sis
