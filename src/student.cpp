#include "student.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>

namespace sis {

std::string trim(const std::string& input) {
    const auto start = std::find_if_not(input.begin(), input.end(), [](unsigned char ch) {
        return std::isspace(ch) != 0;
    });
    const auto end = std::find_if_not(input.rbegin(), input.rend(), [](unsigned char ch) {
        return std::isspace(ch) != 0;
    }).base();
    if (start >= end) {
        return "";
    }
    return std::string(start, end);
}

bool is_valid_student_number(const std::string& student_number) {
    const std::string s = trim(student_number);
    if (s.size() < 3 || s.size() > 20) {
        return false;
    }
    return std::all_of(s.begin(), s.end(), [](unsigned char ch) {
        return std::isalnum(ch) != 0 || ch == '-' || ch == '_';
    });
}

bool is_valid_name(const std::string& name) {
    const std::string s = trim(name);
    return !s.empty() && s.size() <= 100;
}

bool is_valid_email(const std::string& email) {
    const std::string s = trim(email);
    if (s.size() < 5 || s.size() > 150) {
        return false;
    }
    if (s.find(' ') != std::string::npos) {
        return false;
    }
    const auto at_pos = s.find('@');
    if (at_pos == std::string::npos || at_pos == 0 || at_pos != s.rfind('@')) {
        return false;
    }
    const std::string domain = s.substr(at_pos + 1);
    const auto dot_pos = domain.find('.');
    if (dot_pos == std::string::npos || dot_pos == 0 || dot_pos + 1 >= domain.size()) {
        return false;
    }
    return true;
}

bool is_valid_department(const std::string& department) {
    const std::string s = trim(department);
    return !s.empty() && s.size() <= 100;
}

bool is_valid_enrollment_year(int year) {
    return year >= 1950 && year <= 2100;
}

bool is_valid_gpa(double gpa) {
    return std::isfinite(gpa) && gpa >= 0.0 && gpa <= 4.0;
}

ValidationResult validate_student(const Student& student) {
    if (!is_valid_student_number(student.student_number)) {
        return {false, "Student number must be 3-20 characters (letters, digits, '-' or '_')."};
    }
    if (!is_valid_name(student.first_name)) {
        return {false, "First name cannot be empty and must be at most 100 characters."};
    }
    if (!is_valid_name(student.last_name)) {
        return {false, "Last name cannot be empty and must be at most 100 characters."};
    }
    if (!is_valid_email(student.email)) {
        return {false, "Email address format is invalid."};
    }
    if (!is_valid_department(student.department)) {
        return {false, "Department cannot be empty and must be at most 100 characters."};
    }
    if (!is_valid_enrollment_year(student.enrollment_year)) {
        return {false, "Enrollment year must be between 1950 and 2100."};
    }
    if (!is_valid_gpa(student.gpa)) {
        return {false, "GPA must be between 0.00 and 4.00."};
    }
    return {true, ""};
}

}  // namespace sis
