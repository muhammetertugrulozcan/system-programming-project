#ifndef SIS_DATABASE_HPP
#define SIS_DATABASE_HPP

#include "student.hpp"

#include <memory>
#include <optional>
#include <pqxx/pqxx>
#include <string>
#include <vector>

namespace sis {

struct DbConfig {
    std::string host;
    std::string port;
    std::string dbname;
    std::string user;
    std::string password;

    static DbConfig from_env();
    std::string connection_string() const;
};

class Database {
public:
    explicit Database(const DbConfig& config);
    ~Database() = default;

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    bool is_connected() const;
    std::string database_name() const;
    std::string server_version();
    void initialize_schema(const std::string& sql_file_path = "sql/init.sql");
    int student_count();

    // CRUD operations (transactional & parameterized)
    Student create_student(const Student& student);
    std::vector<Student> list_students();
    std::optional<Student> find_student_by_number(const std::string& student_number);
    std::vector<Student> search_students(const std::string& query);
    bool update_student(const std::string& student_number, const Student& updated);
    bool delete_student(const std::string& student_number);

    pqxx::connection& raw_connection();

private:
    std::unique_ptr<pqxx::connection> conn_;
};

}  // namespace sis

#endif  // SIS_DATABASE_HPP
