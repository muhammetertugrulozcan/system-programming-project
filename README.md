
# Student Information System

## Project Overview

This project is an individual term project for the
System Programming course.

The aim is to develop a command-line Student Information
System using C++, PostgreSQL, Docker and Bash scripting.

## Project Objectives

- Add, list, update and delete student records.
- Manage database connections and transactions.
- Run application and database containers using Docker.
- Automate container management with Bash scripts.
- Implement testing and continuous integration.

## Technologies

- Ubuntu Linux
- C++
- PostgreSQL
- libpqxx
- Docker
- Bash
- CMake
- Git and GitHub
- GitHub Actions

## Planned System Architecture

The system will consist of two Docker containers:

- Application Container: C++ CLI application.
- Database Container: PostgreSQL database.

Both containers will communicate through a private
Docker network. Database data will be stored in a
persistent Docker volume.

## Project Structure

- src/ - C++ source files
- include/ - Header files
- scripts/ - Bash scripts
- tests/ - Unit and integration tests
- docs/ - Additional documentation

## Development Roadmap

- Week 1: Project setup and planning.
- Week 2: Docker and Bash orchestration.
- Week 3: C++ development, testing and documentation.

## Current Status

The development environment and initial repository
structure have been prepared.

The project is currently in the initial development phase.

## License

This project is licensed under the MIT License.
