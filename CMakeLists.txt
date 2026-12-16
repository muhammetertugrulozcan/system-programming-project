cmake_minimum_required(VERSION 3.16)
project(StudentInformationSystem VERSION 1.0.0 LANGUAGES CXX)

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

# PostgreSQL integration testing
option(ENABLE_INTEGRATION_TESTS
    "Enable PostgreSQL integration tests" OFF)

if(BUILD_TESTING AND ENABLE_INTEGRATION_TESTS)
    add_executable(test_database
        tests/test_database.cpp
    )

    target_link_libraries(test_database PRIVATE sis_core)
    target_compile_options(test_database PRIVATE -Wall -Wextra -Wpedantic)

    add_test(NAME database_integration_tests COMMAND test_database)

    set_tests_properties(database_integration_tests PROPERTIES
        LABELS "integration"
        WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
        TIMEOUT 60
    )
endif()

# Logger unit testing
if(BUILD_TESTING)
    add_executable(test_logger
        tests/test_logger.cpp
    )

    target_link_libraries(test_logger PRIVATE sis_core)
    target_compile_options(test_logger PRIVATE -Wall -Wextra -Wpedantic)

    add_test(NAME logger_unit_tests COMMAND test_logger)
    set_tests_properties(logger_unit_tests PROPERTIES LABELS "unit")
endif()
