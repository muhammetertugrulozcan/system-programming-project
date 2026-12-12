#include "student.hpp"

#include <iostream>
#include <limits>
#include <string>

namespace {

int passed = 0;
int failed = 0;

void expect(bool condition, const std::string& description) {
    if (condition) {
        ++passed;
        std::cout << "[PASS] " << description << '\n';
    } else {
        ++failed;
        std::cerr << "[FAIL] " << description << '\n';
    }
}

sis::Student valid_student() {
    sis::Student student;
    student.student_number = "20260001";
    student.first_name = "Test";
    student.last_name = "Student";
    student.email = "student@example.com";
    student.department = "Computer Engineering";
    student.enrollment_year = 2026;
    student.gpa = 3.50;
    return student;
}

void test_trim() {
    expect(sis::trim("  hello  ") == "hello", "Trim spaces");
    expect(sis::trim("\t hello \n") == "hello", "Trim whitespace");
    expect(sis::trim("").empty(), "Trim empty string");
    expect(sis::trim("   ").empty(), "Trim whitespace-only string");
    expect(sis::trim("hello world") == "hello world",
           "Preserve internal spaces");
}

void test_student_number() {
    expect(sis::is_valid_student_number("20260001"), "Valid student number");
    expect(sis::is_valid_student_number("ABC-123_4"), "Allowed characters");
    expect(sis::is_valid_student_number("123"), "Minimum length");
    expect(sis::is_valid_student_number(std::string(20, '1')), "Maximum length");
    expect(!sis::is_valid_student_number("12"), "Below minimum length");
    expect(!sis::is_valid_student_number(std::string(21, '1')), "Above maximum length");
    expect(!sis::is_valid_student_number("12@34"), "Invalid special character");
    expect(!sis::is_valid_student_number("12 34"), "Internal whitespace");
    expect(!sis::is_valid_student_number(""), "Empty student number");
}

void test_name() {
    expect(sis::is_valid_name("Test Student"), "Valid name");
    expect(sis::is_valid_name(std::string(100, 'A')), "Maximum name length");
    expect(!sis::is_valid_name(std::string(101, 'A')), "Name too long");
    expect(!sis::is_valid_name(""), "Empty name");
    expect(!sis::is_valid_name("   "), "Whitespace-only name");
}

void test_email() {
    expect(sis::is_valid_email("student@example.com"), "Valid email");
    expect(!sis::is_valid_email(""), "Empty email");
    expect(!sis::is_valid_email("student.example.com"), "Missing at sign");
    expect(!sis::is_valid_email("@example.com"), "Missing local part");
    expect(!sis::is_valid_email("student@@example.com"), "Multiple at signs");
    expect(!sis::is_valid_email("student@example"), "Missing domain dot");
    expect(!sis::is_valid_email("student@.com"), "Invalid domain");
    expect(!sis::is_valid_email("student@example."), "Missing domain suffix");
    expect(!sis::is_valid_email("stu dent@example.com"), "Email contains spaces");
}

void test_department() {
    expect(sis::is_valid_department("Computer Engineering"), "Valid department");
    expect(sis::is_valid_department(std::string(100, 'A')), "Maximum department length");
    expect(!sis::is_valid_department(std::string(101, 'A')), "Department too long");
    expect(!sis::is_valid_department(""), "Empty department");
    expect(!sis::is_valid_department("   "), "Whitespace-only department");
}

void test_enrollment_year() {
    expect(sis::is_valid_enrollment_year(1950), "Minimum enrollment year");
    expect(sis::is_valid_enrollment_year(2026), "Valid enrollment year");
    expect(sis::is_valid_enrollment_year(2100), "Maximum enrollment year");
    expect(!sis::is_valid_enrollment_year(1949), "Below minimum enrollment year");
    expect(!sis::is_valid_enrollment_year(2101), "Above maximum enrollment year");
}

void test_gpa() {
    expect(sis::is_valid_gpa(0.0), "Minimum GPA");
    expect(sis::is_valid_gpa(3.50), "Valid GPA");
    expect(sis::is_valid_gpa(4.0), "Maximum GPA");
    expect(!sis::is_valid_gpa(-0.01), "Negative GPA");
    expect(!sis::is_valid_gpa(4.01), "GPA above maximum");
    expect(!sis::is_valid_gpa(std::numeric_limits<double>::quiet_NaN()), "NaN GPA");
    expect(!sis::is_valid_gpa(std::numeric_limits<double>::infinity()), "Infinite GPA");
}

void test_validate_student() {
    auto student = valid_student();
    auto result = sis::validate_student(student);
    expect(result.valid && result.error.empty(), "Valid student record");

    student.student_number = "";
    result = sis::validate_student(student);
    expect(!result.valid && !result.error.empty(), "Reject invalid student number");

    student = valid_student();
    student.first_name = "";
    expect(!sis::validate_student(student).valid, "Reject invalid first name");

    student = valid_student();
    student.last_name = "";
    expect(!sis::validate_student(student).valid, "Reject invalid last name");

    student = valid_student();
    student.email = "invalid-email";
    expect(!sis::validate_student(student).valid, "Reject invalid email");

    student = valid_student();
    student.department = "";
    expect(!sis::validate_student(student).valid, "Reject invalid department");

    student = valid_student();
    student.enrollment_year = 1949;
    expect(!sis::validate_student(student).valid, "Reject invalid enrollment year");

    student = valid_student();
    student.gpa = 5.0;
    expect(!sis::validate_student(student).valid, "Reject invalid GPA");
}

}  // namespace

int main() {
    test_trim();
    test_student_number();
    test_name();
    test_email();
    test_department();
    test_enrollment_year();
    test_gpa();
    test_validate_student();

    std::cout << "\n===== UNIT TEST SUMMARY =====\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "Total:  " << passed + failed << '\n';

    return failed == 0 ? 0 : 1;
}
