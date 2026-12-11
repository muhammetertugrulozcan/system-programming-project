#ifndef SIS_STUDENT_HPP
#define SIS_STUDENT_HPP

#include <string>

namespace sis {

struct Student {
    int id = 0;
    std::string student_number;
    std::string first_name;
    std::string last_name;
    std::string email;
    std::string department;
    int enrollment_year = 0;
    double gpa = 0.0;
    std::string created_at;
    std::string updated_at;
};

struct ValidationResult {
    bool valid = true;
    std::string error;
};

std::string trim(const std::string& input);
bool is_valid_student_number(const std::string& student_number);
bool is_valid_name(const std::string& name);
bool is_valid_email(const std::string& email);
bool is_valid_department(const std::string& department);
bool is_valid_enrollment_year(int year);
bool is_valid_gpa(double gpa);
ValidationResult validate_student(const Student& student);

}  // namespace sis

#endif  // SIS_STUDENT_HPP
