cmake_minimum_required(VERSION 3.16)
project(StudentInformationSystem VERSION 0.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_library(PQXX_LIB pqxx REQUIRED)
find_library(PQ_LIB pq REQUIRED)

add_library(sis_core STATIC
    src/logger.cpp
    src/student.cpp
    src/database.cpp
)

target_include_directories(sis_core PUBLIC include)
target_link_libraries(sis_core PUBLIC ${PQXX_LIB} ${PQ_LIB})
target_compile_options(sis_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(sis_app
    src/main.cpp
)

target_link_libraries(sis_app PRIVATE sis_core)
target_compile_options(sis_app PRIVATE -Wall -Wextra -Wpedantic)

# Testing configuration
include(CTest)

if(BUILD_TESTING)
    add_executable(test_student
        tests/test_student.cpp
    )

    target_link_libraries(test_student PRIVATE sis_core)
    target_compile_options(test_student PRIVATE -Wall -Wextra -Wpedantic)

    add_test(NAME student_unit_tests COMMAND test_student)
    set_tests_properties(student_unit_tests PROPERTIES LABELS "unit")
endif()
