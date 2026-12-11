#include "database.hpp"
#include "logger.hpp"
#include "student.hpp"

#include <exception>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

bool read_line(const std::string& prompt, std::string& out) {
    std::cout << prompt << std::flush;
    if (!std::getline(std::cin, out)) return false;
    out = sis::trim(out);
    return true;
}

bool parse_int_strict(const std::string& text, int& out) {
    try {
        std::size_t idx = 0;
        const int val = std::stoi(text, &idx);
        if (idx != text.size()) return false;
        out = val;
        return true;
    } catch (...) { return false; }
}

bool parse_double_strict(const std::string& text, double& out) {
    try {
        std::size_t idx = 0;
        const double val = std::stod(text, &idx);
        if (idx != text.size()) return false;
        out = val;
        return true;
    } catch (...) { return false; }
}

void print_students_table(const std::vector<sis::Student>& students) {
    if (students.empty()) {
        std::cout << "No student records found.\n";
        return;
    }
    std::cout << "\n" << std::left
              << std::setw(5) << "ID" << std::setw(14) << "Number"
              << std::setw(22) << "Full Name" << std::setw(26) << "Email"
              << std::setw(20) << "Department" << std::setw(6) << "Year"
              << std::setw(6) << "GPA" << "\n"
              << std::string(99, '-') << "\n";
    for (const auto& s : students) {
        std::cout << std::left
                  << std::setw(5) << s.id
                  << std::setw(14) << s.student_number
                  << std::setw(22) << (s.first_name + " " + s.last_name)
                  << std::setw(26) << s.email
                  << std::setw(20) << s.department
                  << std::setw(6) << s.enrollment_year
                  << std::fixed << std::setprecision(2) << std::setw(6) << s.gpa << "\n";
    }
    std::cout << "Total: " << students.size() << " student(s).\n";
}

void handle_add_student(sis::Database& db) {
    sis::Student s;
    std::string year_str, gpa_str;
    if (!read_line("Student Number (e.g. 2026001): ", s.student_number)) return;
    if (!read_line("First Name: ", s.first_name)) return;
    if (!read_line("Last Name: ", s.last_name)) return;
    if (!read_line("Email: ", s.email)) return;
    if (!read_line("Department: ", s.department)) return;
    if (!read_line("Enrollment Year (1950-2100): ", year_str)) return;
    if (!read_line("GPA (0.00-4.00): ", gpa_str)) return;
    if (!parse_int_strict(year_str, s.enrollment_year)) {
        std::cout << "Error: Invalid enrollment year format.\n";
        return;
    }
    if (!parse_double_strict(gpa_str, s.gpa)) {
        std::cout << "Error: Invalid GPA format.\n";
        return;
    }
    const auto check = sis::validate_student(s);
    if (!check.valid) {
        std::cout << "Validation error: " << check.error << "\n";
        return;
    }
    const sis::Student created = db.create_student(s);
    std::cout << "Student added successfully (ID=" << created.id
              << ", Number=" << created.student_number << ").\n";
}

void handle_update_student(sis::Database& db) {
    std::string student_number;
    if (!read_line("Student Number to update: ", student_number)) return;
    const auto existing = db.find_student_by_number(student_number);
    if (!existing.has_value()) {
        std::cout << "No student found with number: " << student_number << "\n";
        return;
    }
    sis::Student updated = *existing;
    std::string input;
    std::cout << "Press Enter to keep the current value.\n";
    if (!read_line("First Name [" + updated.first_name + "]: ", input)) return;
    if (!input.empty()) updated.first_name = input;
    if (!read_line("Last Name [" + updated.last_name + "]: ", input)) return;
    if (!input.empty()) updated.last_name = input;
    if (!read_line("Email [" + updated.email + "]: ", input)) return;
    if (!input.empty()) updated.email = input;
    if (!read_line("Department [" + updated.department + "]: ", input)) return;
    if (!input.empty()) updated.department = input;
    if (!read_line("Enrollment Year [" + std::to_string(updated.enrollment_year) + "]: ", input)) return;
    if (!input.empty() && !parse_int_strict(input, updated.enrollment_year)) {
        std::cout << "Error: Invalid enrollment year format.\n";
        return;
    }
    std::ostringstream gpa_fmt;
    gpa_fmt << std::fixed << std::setprecision(2) << updated.gpa;
    if (!read_line("GPA [" + gpa_fmt.str() + "]: ", input)) return;
    if (!input.empty() && !parse_double_strict(input, updated.gpa)) {
        std::cout << "Error: Invalid GPA format.\n";
        return;
    }
    const auto check = sis::validate_student(updated);
    if (!check.valid) {
        std::cout << "Validation error: " << check.error << "\n";
        return;
    }
    std::cout << (db.update_student(student_number, updated)
                      ? "Student updated successfully.\n"
                      : "Student could not be updated.\n");
}

void handle_delete_student(sis::Database& db) {
    std::string student_number;
    if (!read_line("Student Number to delete: ", student_number)) return;
    if (student_number.empty()) {
        std::cout << "Student number cannot be empty.\n";
        return;
    }
    std::cout << (db.delete_student(student_number)
                      ? "Student deleted successfully.\n"
                      : "No student found with number: " + student_number + "\n");
}

}  // namespace

int main(int argc, char* argv[]) {
    try {
        bool check_only = false;
        for (int i = 1; i < argc; ++i) {
            if (std::string(argv[i]) == "--check") check_only = true;
        }
        const auto config = sis::DbConfig::from_env();
        sis::Database db(config);
        db.initialize_schema("sql/init.sql");
        if (check_only) {
            std::cout << "Connected to PostgreSQL database: " << db.database_name() << "\n"
                      << "PostgreSQL version: " << db.server_version() << "\n"
                      << "Current student records: " << db.student_count() << "\n";
            return 0;
        }
        while (true) {
            std::cout << "\n=== Student Information System ===\n"
                      << "1. Add Student\n2. List All Students\n3. Search Students\n"
                      << "4. Update Student\n5. Delete Student\n0. Exit\n";
            std::string choice;
            if (!read_line("Select an option: ", choice)) break;
            try {
                if (choice == "1") handle_add_student(db);
                else if (choice == "2") print_students_table(db.list_students());
                else if (choice == "3") {
                    std::string q;
                    if (read_line("Search term: ", q) && !q.empty())
                        print_students_table(db.search_students(q));
                } else if (choice == "4") handle_update_student(db);
                else if (choice == "5") handle_delete_student(db);
                else if (choice == "0") { std::cout << "Goodbye.\n"; break; }
                else std::cout << "Invalid option. Please choose 0-5.\n";
            } catch (const std::exception& e) {
                std::cerr << "Operation failed: " << e.what() << "\n";
            }
        }
        return 0;
    } catch (const std::exception& e) {
        sis::Logger::error(std::string("Fatal application error: ") + e.what());
        return 1;
    }
}
