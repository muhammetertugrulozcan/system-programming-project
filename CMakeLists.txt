cmake_minimum_required(VERSION 3.16)
project(StudentInformationSystem VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_library(PQXX_LIB pqxx REQUIRED)
find_library(PQ_LIB pq REQUIRED)

add_executable(sis_app
    src/main.cpp
)

target_include_directories(sis_app PRIVATE include)
target_link_libraries(sis_app PRIVATE ${PQXX_LIB} ${PQ_LIB})
