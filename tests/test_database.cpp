#include "database.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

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

template <typename Exception, typename Function>
void expect_throw(Function action, const std::string& name) {
    try {
        action();
        expect(false, name);
    } catch (const Exception&) {
        expect(true, name);
    } catch (...) {
        expect(false, name + " (unexpected exception)");
    }
}

sis::Student make_student() {
    sis::Student student;
    student.student_number = "TEST-001";
    student.first_name = "Integration";
    student.last_name = "Student";
    student.email = "integration@example.com";
    student.department = "Computer Engineering";
    student.enrollment_year = 2026;
    student.gpa = 3.50;
    return student;
}

}  // namespace

int main() {
    try {
        const auto config = sis::DbConfig::from_env();

        if (config.dbname != "sis_test_db" ||
            config.user != "sis_test_user") {
            throw std::runtime_error(
                "Integration tests require an isolated test database.");
        }

        sis::Database db(config);

        expect(db.is_connected(), "PostgreSQL connection");
        expect(db.database_name() == "sis_test_db",
               "Correct test database");
        expect(!db.server_version().empty(),
               "PostgreSQL server version");

        db.initialize_schema();
        db.initialize_schema();

        expect(db.student_count() == 0,
               "Schema initialized with empty students table");

        if (db.student_count() != 0) {
            throw std::runtime_error(
                "Test database must be empty before execution.");
        }

        auto student = make_student();
        const auto created = db.create_student(student);

        expect(created.id > 0, "Create student");
        expect(created.student_number == student.student_number,
               "Created student number");
        expect(!created.created_at.empty(), "Creation timestamp");
        expect(!created.updated_at.empty(), "Update timestamp");
        expect(db.student_count() == 1, "Student count after insert");

        const auto found = db.find_student_by_number("TEST-001");

        expect(found.has_value(), "Find existing student");
        expect(found && found->email == student.email,
               "Retrieved student email");
        expect(found && std::abs(found->gpa - 3.50) < 0.001,
               "Retrieved student GPA");

        expect(!db.find_student_by_number("NOT-FOUND").has_value(),
               "Find nonexistent student");

        const auto listed = db.list_students();

        expect(listed.size() == 1, "List students");
        expect(!listed.empty() && listed[0].id == created.id,
               "Listed student identity");

        expect(db.search_students("integration").size() == 1,
               "Case-insensitive name search");
        expect(db.search_students("Engineering").size() == 1,
               "Department search");
        expect(db.search_students("TEST-001").size() == 1,
               "Student number search");
        expect(db.search_students("no-matching-record").empty(),
               "Search without matching records");
        expect(db.search_students("' OR 1=1 --").empty(),
               "Parameterized search rejects SQL injection payload");

        auto invalid = student;
        invalid.gpa = 5.0;

        expect_throw<std::invalid_argument>(
            [&]() { db.create_student(invalid); },
            "Reject invalid GPA");

        expect(db.student_count() == 1,
               "Invalid insert preserves student count");

        auto duplicate = student;
        duplicate.email = "duplicate@example.com";

        expect_throw<pqxx::unique_violation>(
            [&]() { db.create_student(duplicate); },
            "Reject duplicate student number");

        duplicate = student;
        duplicate.student_number = "TEST-002";

        expect_throw<pqxx::unique_violation>(
            [&]() { db.create_student(duplicate); },
            "Reject duplicate email");

        expect(db.student_count() == 1,
               "Failed inserts preserve student count");

        auto updated = student;
        updated.first_name = "Updated";
        updated.department = "Software Engineering";
        updated.gpa = 3.90;

        expect(db.update_student("TEST-001", updated),
               "Update existing student");

        const auto after_update =
            db.find_student_by_number("TEST-001");

        expect(after_update && after_update->first_name == "Updated",
               "Updated first name");
        expect(after_update &&
                   after_update->department == "Software Engineering",
               "Updated department");
        expect(after_update &&
                   std::abs(after_update->gpa - 3.90) < 0.001,
               "Updated GPA");

        expect(!db.update_student("NOT-FOUND", updated),
               "Update nonexistent student");

        invalid = updated;
        invalid.gpa = -1.0;

        expect_throw<std::invalid_argument>(
            [&]() { db.update_student("TEST-001", invalid); },
            "Reject invalid update");

        const auto after_invalid =
            db.find_student_by_number("TEST-001");

        expect(after_invalid &&
                   std::abs(after_invalid->gpa - 3.90) < 0.001,
               "Invalid update preserves previous GPA");

        expect_throw<pqxx::unique_violation>(
            [&]() {
                pqxx::work txn(db.raw_connection());

                txn.exec_params(
                    "UPDATE students SET first_name = $1 "
                    "WHERE student_number = $2",
                    "RollbackName", "TEST-001");

                txn.exec(
                    "INSERT INTO students "
                    "(student_number, first_name, last_name, email, "
                    "department, enrollment_year, gpa) "
                    "SELECT student_number, first_name, last_name, "
                    "email, department, enrollment_year, gpa "
                    "FROM students WHERE student_number = 'TEST-001'");

                txn.commit();
            },
            "Transaction fails on unique constraint violation");

        const auto after_rollback =
            db.find_student_by_number("TEST-001");

        expect(after_rollback &&
                   after_rollback->first_name == "Updated",
               "Transaction rollback restores previous name");

        expect(db.student_count() == 1,
               "Transaction rollback preserves student count");

        expect_throw<pqxx::check_violation>(
            [&]() {
                pqxx::work txn(db.raw_connection());
                txn.exec(
                    "UPDATE students SET gpa = 5.0 "
                    "WHERE student_number = 'TEST-001'");
                txn.commit();
            },
            "Database GPA check constraint");

        const auto after_constraint =
            db.find_student_by_number("TEST-001");

        expect(after_constraint &&
                   std::abs(after_constraint->gpa - 3.90) < 0.001,
               "Database constraint preserves valid GPA");

        {
            sis::Database second_connection(config);

            expect(second_connection.is_connected(),
                   "Open independent database connection");

            const auto persisted =
                second_connection.find_student_by_number("TEST-001");

            expect(persisted && persisted->first_name == "Updated",
                   "Committed data visible across connections");
        }

        expect(db.delete_student("TEST-001"),
               "Delete existing student");
        expect(!db.find_student_by_number("TEST-001").has_value(),
               "Deleted student no longer exists");
        expect(!db.delete_student("TEST-001"),
               "Delete nonexistent student");
        expect(db.student_count() == 0,
               "Final database student count");
        expect(db.list_students().empty(),
               "Final student list is empty");

    } catch (const std::exception& error) {
        ++failed;
        std::cerr << "[FATAL] " << error.what() << '\n';
    }

    std::cout << "\n=== Integration Test Summary ===\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "Total:  " << passed + failed << '\n';

    return failed == 0 ? 0 : 1;
}
