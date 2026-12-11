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
