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

Student row_to_student(const pqxx::row& row) {
    Student s;
    s.id = row["id"].as<int>();
    s.student_number = row["student_number"].as<std::string>();
    s.first_name = row["first_name"].as<std::string>();
    s.last_name = row["last_name"].as<std::string>();
    s.email = row["email"].as<std::string>();
    s.department = row["department"].as<std::string>();
    s.enrollment_year = row["enrollment_year"].as<int>();
    s.gpa = row["gpa"].as<double>();
    s.created_at = row["created_at"].as<std::string>();
    s.updated_at = row["updated_at"].as<std::string>();
    return s;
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

Student Database::create_student(const Student& student) {
    const ValidationResult check = validate_student(student);
    if (!check.valid) {
        throw std::invalid_argument(check.error);
    }

    try {
        pqxx::work txn(*conn_);
        pqxx::result res = txn.exec_params(
            "INSERT INTO students "
            "(student_number, first_name, last_name, email, department, enrollment_year, gpa) "
            "VALUES ($1, $2, $3, $4, $5, $6, $7) "
            "RETURNING id, student_number, first_name, last_name, email, department, "
            "enrollment_year, gpa, created_at::text, updated_at::text;",
            trim(student.student_number),
            trim(student.first_name),
            trim(student.last_name),
            trim(student.email),
            trim(student.department),
            student.enrollment_year,
            student.gpa
        );
        txn.commit();

        const Student created = row_to_student(res[0]);
        Logger::info("Created student record: " + created.student_number);
        return created;
    } catch (const std::exception& e) {
        Logger::error(std::string("Create student failed (rolled back): ") + e.what());
        throw;
    }
}

std::vector<Student> Database::list_students() {
    pqxx::work txn(*conn_);
    pqxx::result res = txn.exec(
        "SELECT id, student_number, first_name, last_name, email, department, "
        "enrollment_year, gpa, created_at::text, updated_at::text "
        "FROM students ORDER BY id ASC;"
    );
    txn.commit();

    std::vector<Student> students;
    students.reserve(res.size());
    for (const auto& row : res) {
        students.push_back(row_to_student(row));
    }
    return students;
}

std::optional<Student> Database::find_student_by_number(const std::string& student_number) {
    pqxx::work txn(*conn_);
    pqxx::result res = txn.exec_params(
        "SELECT id, student_number, first_name, last_name, email, department, "
        "enrollment_year, gpa, created_at::text, updated_at::text "
        "FROM students WHERE student_number = $1;",
        trim(student_number)
    );
    txn.commit();

    if (res.empty()) {
        return std::nullopt;
    }
    return row_to_student(res[0]);
}

std::vector<Student> Database::search_students(const std::string& query) {
    const std::string pattern = "%" + trim(query) + "%";
    pqxx::work txn(*conn_);
    pqxx::result res = txn.exec_params(
        "SELECT id, student_number, first_name, last_name, email, department, "
        "enrollment_year, gpa, created_at::text, updated_at::text "
        "FROM students "
        "WHERE student_number ILIKE $1 "
        "   OR first_name ILIKE $1 "
        "   OR last_name ILIKE $1 "
        "   OR department ILIKE $1 "
        "ORDER BY id ASC;",
        pattern
    );
    txn.commit();

    std::vector<Student> students;
    students.reserve(res.size());
    for (const auto& row : res) {
        students.push_back(row_to_student(row));
    }
    return students;
}

bool Database::update_student(const std::string& student_number, const Student& updated) {
    Student to_validate = updated;
    to_validate.student_number = trim(student_number);
    const ValidationResult check = validate_student(to_validate);
    if (!check.valid) {
        throw std::invalid_argument(check.error);
    }

    try {
        pqxx::work txn(*conn_);
        pqxx::result res = txn.exec_params(
            "UPDATE students "
            "SET first_name = $1, last_name = $2, email = $3, department = $4, "
            "    enrollment_year = $5, gpa = $6, updated_at = CURRENT_TIMESTAMP "
            "WHERE student_number = $7;",
            trim(updated.first_name),
            trim(updated.last_name),
            trim(updated.email),
            trim(updated.department),
            updated.enrollment_year,
            updated.gpa,
            trim(student_number)
        );
        txn.commit();

        const bool modified = res.affected_rows() > 0;
        if (modified) {
            Logger::info("Updated student record: " + trim(student_number));
        } else {
            Logger::warn("Update target not found: " + trim(student_number));
        }
        return modified;
    } catch (const std::exception& e) {
        Logger::error(std::string("Update student failed (rolled back): ") + e.what());
        throw;
    }
}

bool Database::delete_student(const std::string& student_number) {
    try {
        pqxx::work txn(*conn_);
        pqxx::result res = txn.exec_params(
            "DELETE FROM students WHERE student_number = $1;",
            trim(student_number)
        );
        txn.commit();

        const bool deleted = res.affected_rows() > 0;
        if (deleted) {
            Logger::info("Deleted student record: " + trim(student_number));
        } else {
            Logger::warn("Delete target not found: " + trim(student_number));
        }
        return deleted;
    } catch (const std::exception& e) {
        Logger::error(std::string("Delete student failed (rolled back): ") + e.what());
        throw;
    }
}

pqxx::connection& Database::raw_connection() {
    if (!is_connected()) {
        throw std::runtime_error("Database connection is not open.");
    }
    return *conn_;
}

}  // namespace sis
