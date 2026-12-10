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

}  // namespace sis

#endif  // SIS_STUDENT_HPP
