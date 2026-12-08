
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

## PostgreSQL Infrastructure

The PostgreSQL infrastructure is managed through Bash scripts
without using Docker Compose.

### Infrastructure Components

- PostgreSQL official Docker image
- Private bridge network: sis-network
- Persistent named volume: sis-db-data
- Database container: sis-postgres
- Environment-based configuration
- Database readiness check using pg_isready

### Starting the Database

Create the local environment configuration:

    cp .env.example .env

Replace the default password in the .env file with a secure password.

Start the PostgreSQL infrastructure:

    ./scripts/start.sh

Check database readiness:

    docker exec sis-postgres pg_isready -U sis_user -d sis_db

### Validation Results

- PostgreSQL container startup: Passed
- Network creation: Passed
- Volume configuration: Passed
- SQL connection test: Passed
- Repeated startup execution: Passed
- Container and network recreation: Passed
- ShellCheck validation: Passed

The C++ application container integration and remaining
orchestration scripts are planned for the next development stage.

## Bash Orchestration Scripts

All container lifecycle operations are automated using pure Bash
scripts and Docker CLI commands (without Docker Compose).

### Available Scripts

- `./scripts/start.sh` — Ensures the private network (`sis-network`) and persistent volume (`sis-db-data`) exist, starts or creates `sis-postgres`, waits for `pg_isready`, builds `sis-project-app` if missing (or with `--build`), and runs the C++ application container (`sis-app`).
- `./scripts/stop.sh` — Stops running application and database containers cleanly while preserving the persistent volume.
- `./scripts/status.sh` — Displays live status for the Docker network, persistent volume, application image, containers, and PostgreSQL health.

### Orchestration Validation Results

- ShellCheck validation (`start.sh`, `stop.sh`, `status.sh`): Passed (exit code 0)
- Repeated (idempotent) `./scripts/start.sh` execution: Passed
- Repeated (idempotent) `./scripts/stop.sh` execution: Passed
- `./scripts/status.sh` running and offline checks: Passed
- Clean container and network recreation with volume preservation: Passed

## Docker Hub Image

The application Docker image is published publicly on Docker Hub:

- Repository: https://hub.docker.com/r/muhammetertugrulozcan1/sis-project-app
- Tags: `v0.1`, `latest`

Pull the image:

    docker pull muhammetertugrulozcan1/sis-project-app:latest

### Data Persistence and Infrastructure Validation

- Named volume (`sis-db-data`) persistence across PostgreSQL container removal and recreation: Passed
- C++ container (`sis-app`) to PostgreSQL (`sis-postgres`) connectivity over private `sis-network`: Passed
- Docker Hub image publication (`v0.1` and `latest`): Passed
