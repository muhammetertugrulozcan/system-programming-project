# Student Information System

![CI](https://github.com/muhammetertugrulozcan/system-programming-project/actions/workflows/ci.yml/badge.svg)

## Project Overview

Student Information System is an individual term project
developed for the System Programming course.

It is a C++17 command-line application that manages student
records in a PostgreSQL database. The application and database
run in separate Docker containers managed through Bash scripts.

Docker Compose is not used.

## Features

- Add, list, search, update and delete student records.
- PostgreSQL connectivity through libpqxx.
- Parameterized SQL queries.
- Transaction management with commit and rollback.
- Input validation and exception handling.
- Timestamped application logging.
- Persistent database storage.
- Idempotent Docker orchestration.
- Automated unit and integration tests.
- GitHub Actions continuous integration.
- Versioned Docker Hub image publication.

## Technologies

- Ubuntu Linux
- C++17
- PostgreSQL
- libpqxx
- Docker
- Bash
- CMake and CTest
- Git and GitHub
- GitHub Actions

## System Architecture

    User / Terminal
           |
       Bash Scripts
           |
    C++ Application Container (sis-app)
           |
    Private Docker Bridge Network (sis-network)
           |
    PostgreSQL Container (sis-postgres)
           |
    Persistent Named Volume (sis-db-data)

The application communicates with PostgreSQL through a private
Docker bridge network. PostgreSQL data is stored in a named
volume and survives container removal and recreation.

Database credentials and Docker resource names are configured
through a local .env file.

## Project Structure

    system-programming-project/
    |-- .github/workflows/ci.yml
    |-- include/
    |   |-- database.hpp
    |   |-- logger.hpp
    |   `-- student.hpp
    |-- src/
    |   |-- database.cpp
    |   |-- logger.cpp
    |   |-- main.cpp
    |   `-- student.cpp
    |-- scripts/
    |   |-- start.sh
    |   |-- stop.sh
    |   |-- reset.sh
    |   |-- status.sh
    |   `-- push.sh
    |-- sql/init.sql
    |-- tests/
    |   |-- test_database.cpp
    |   |-- test_logger.cpp
    |   `-- test_student.cpp
    |-- docs/
    |-- .env.example
    |-- .dockerignore
    |-- .gitignore
    |-- CMakeLists.txt
    |-- Dockerfile
    |-- INSTALL.md
    |-- MANUAL.md
    |-- LICENSE
    `-- README.md

## Quick Start

Clone the repository:

    git clone https://github.com/muhammetertugrulozcan/system-programming-project.git
    cd system-programming-project

Create the local configuration:

    cp .env.example .env
    chmod 600 .env
    nano .env

Replace the default PostgreSQL password before the first startup.

Build and start the application:

    ./scripts/start.sh --build

Check system status:

    ./scripts/status.sh

Stop the system:

    ./scripts/stop.sh

For detailed installation instructions, see [INSTALL.md](INSTALL.md).

## Application Menu

    === Student Information System ===
    1. Add Student
    2. List All Students
    3. Search Students
    4. Update Student
    5. Delete Student
    0. Exit

Student records contain:

- Automatically generated database ID
- Unique student number
- First name
- Last name
- Unique email address
- Department
- Enrollment year (1950-2100)
- GPA (0.00-4.00)

For detailed usage instructions, see [MANUAL.md](MANUAL.md).

## Bash Orchestration

| Script | Description |
| --- | --- |
| start.sh | Creates required resources, waits for PostgreSQL and runs the application |
| stop.sh | Stops and removes containers and network while preserving the database volume |
| reset.sh | Removes containers, network and persistent database volume |
| status.sh | Displays Docker resources and PostgreSQL readiness |
| push.sh | Builds, tags and publishes the application image |

Additional commands:

    ./scripts/start.sh --check
    ./scripts/start.sh --build
    ./scripts/reset.sh
    ./scripts/push.sh v1.0

WARNING: reset.sh permanently deletes stored student records.
Use stop.sh for normal shutdown.

## Database and Transaction Management

The database schema is initialized automatically from sql/init.sql.

The database layer uses libpqxx and parameterized SQL operations.
Transactions protect database consistency and support rollback
when operations fail.

Database constraints enforce unique student numbers and email
addresses, required fields, valid enrollment years and GPA ranges.

## Testing

The automated test suite contains three CTest suites.

| Test Category | Successful Checks |
| --- | ---: |
| Student validation | 53 |
| Logger | 8 |
| PostgreSQL integration | 44 |
| Total | 105 |

All 105 checks passed in the Ubuntu 24.04 Docker environment.

Integration tests cover CRUD operations and transaction rollback.

Bash orchestration validation also confirmed:

- Repeated startup without errors.
- Repeated stop without errors.
- Repeated reset without errors.
- Database persistence after container recreation.
- PostgreSQL readiness checks.
- Successful ShellCheck validation for all five scripts.

Run ShellCheck:

    shellcheck scripts/*.sh

Detailed test execution instructions are provided in INSTALL.md.

## Continuous Integration

GitHub Actions automatically runs on pushes and pull requests
targeting main and develop.

The workflow includes:

1. Bash syntax validation and ShellCheck.
2. C++ compilation and automated unit/integration tests.
3. Production Docker image build verification.

The integration tests use an isolated PostgreSQL database.

All three CI jobs passed in Pull Request #29.

## Docker Hub

Public application image repository:

https://hub.docker.com/r/muhammetertugrulozcan1/sis-project-app

Initial published version: v0.1.

Final release published: v1.0 and latest.

The final release image is published using:

    ./scripts/push.sh v1.0

## Known Limitations

Native PostgreSQL integration testing on Ubuntu 26.04 with
libpqxx 7.10.0 has encountered a shutdown-related issue.

The supported and validated execution environment is the
Ubuntu 24.04 Docker application image.

All three CTest suites pass inside Docker.

The application uses an interactive terminal menu rather than
separate CRUD command-line subcommands.

## Project Management

Development follows a Git Flow-like branch strategy:

- main: stable releases
- develop: integrated development
- feature/*: individual development tasks

Changes are integrated through Pull Requests with self-review
checklists.

GitHub Issues, milestones, Projects and Wiki are used to track
development progress and technical decisions.

## Development Roadmap

- Week 1: Environment setup and project planning.
- Week 2: Docker infrastructure and Bash orchestration.
- Week 3: C++ development, testing, CI and final documentation.

## References

- Docker documentation: https://docs.docker.com/
- PostgreSQL documentation: https://www.postgresql.org/docs/
- libpqxx: https://github.com/jtv/libpqxx
- CMake documentation: https://cmake.org/documentation/
- GitHub Actions documentation: https://docs.github.com/en/actions

## Author

Muhammet Ertugrul Ozcan

Individual System Programming Term Project, 2026.

## License

This project is licensed under the MIT License.
See LICENSE for details.
