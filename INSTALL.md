# Installation Guide

## 1. System Requirements

- Ubuntu Linux or a compatible Linux environment
- Docker Engine
- Git
- Bash
- Internet connection for image downloads
- ShellCheck for script validation

Recommended resources:

- 2 CPU cores
- 4 GB RAM
- 10 GB available disk space

The application is built inside an Ubuntu 24.04 Docker image.
Installing a C++ compiler or libpqxx on the host is not required
for Docker-based execution.

Docker Compose is not required or used.

## 2. Install Required Tools

On Ubuntu:

    sudo apt-get update
    sudo apt-get install -y git docker.io shellcheck

Enable Docker:

    sudo systemctl enable --now docker

Allow the current user to execute Docker commands:

    sudo usermod -aG docker "$USER"

Log out and log back in to apply the group membership.

Note: Docker group membership grants root-equivalent privileges.
Only trusted users should be added to this group.

Verify the installation:

    git --version
    docker --version
    docker info
    shellcheck --version
    docker run --rm hello-world

## 3. Clone the Repository

    git clone https://github.com/muhammetertugrulozcan/system-programming-project.git
    cd system-programming-project

## 4. Configure Environment Variables

Create the local environment file:

    cp .env.example .env
    chmod 600 .env
    nano .env

Default configuration:

| Variable | Default Value |
| --- | --- |
| POSTGRES_DB | sis_db |
| POSTGRES_USER | sis_user |
| POSTGRES_PASSWORD | change_me |
| DB_HOST | sis-postgres |
| DB_PORT | 5432 |
| DOCKER_NETWORK | sis-network |
| DOCKER_VOLUME | sis-db-data |
| DB_CONTAINER | sis-postgres |
| APP_CONTAINER | sis-app |
| APP_IMAGE | sis-project-app |
| DOCKERHUB_REPO | muhammetertugrulozcan1/sis-project-app |

Replace the default password before starting the system.

Use a strong password compatible with Bash environment files.

Never commit the .env file or share database credentials.

The PostgreSQL password is initialized when a new database
volume is created. Changing the environment variable alone
does not change an existing database user's password.

## 5. Start the Application

Build the application image and start the system:

    ./scripts/start.sh --build

The startup script automatically:

1. Creates the private Docker network if required.
2. Creates the persistent database volume if required.
3. Starts the PostgreSQL container.
4. Waits for database readiness using pg_isready.
5. Builds the C++ application image.
6. Starts the application container.
7. Displays the interactive application menu.

The database schema is initialized automatically.

For subsequent executions:

    ./scripts/start.sh

## 6. Verify the Installation

Run the database connectivity check:

    ./scripts/start.sh --check

The output includes:

- Database connection status
- PostgreSQL server version
- Current student record count

Inspect Docker resources:

    ./scripts/status.sh

## 7. Stop the System

    ./scripts/stop.sh

This removes application and database containers and the
project network while preserving the persistent database volume.

Student records remain available after restarting the system.

## 8. Reset the System

WARNING: Reset permanently deletes stored database records.

    ./scripts/reset.sh

Type RESET when prompted to confirm the operation.

For intentional non-interactive reset:

    ./scripts/reset.sh --force

Do not use reset for normal shutdown.

## 9. Run Automated Tests

### Bash Validation

    shellcheck scripts/*.sh

### Build the Test Image

    docker build \
      --build-arg BUILD_TESTING=ON \
      --build-arg ENABLE_INTEGRATION_TESTS=ON \
      -t sis-project-test .

### Run Unit Tests

    docker run --rm sis-project-test \
      ctest --test-dir build -L unit \
      --output-on-failure --no-tests=error -V

### Prepare an Isolated Integration Test Database

Use a dedicated test database, never the production database.

    docker network create sis-test-network

    docker run -d \
      --name sis-test-postgres \
      --network sis-test-network \
      -e POSTGRES_DB=sis_test_db \
      -e POSTGRES_USER=sis_test_user \
      -e POSTGRES_PASSWORD=sis_test_password \
      postgres:latest

Check database readiness:

    docker exec sis-test-postgres pg_isready \
      -h 127.0.0.1 \
      -U sis_test_user -d sis_test_db

Repeat the readiness check until PostgreSQL accepts connections.

### Run All Test Suites

    docker run --rm \
      --network sis-test-network \
      -e DB_HOST=sis-test-postgres \
      -e DB_PORT=5432 \
      -e POSTGRES_DB=sis_test_db \
      -e POSTGRES_USER=sis_test_user \
      -e POSTGRES_PASSWORD=sis_test_password \
      sis-project-test \
      ctest --test-dir build \
      --output-on-failure --no-tests=error -V

Expected results:

- Student validation: 53 successful checks
- Logger: 8 successful checks
- PostgreSQL integration: 44 successful checks
- Total: 105 successful checks
- CTest: 3/3 suites passed

### Clean Up Test Resources

    docker rm -fv sis-test-postgres
    docker network rm sis-test-network

These commands remove the isolated test resources only.

## 10. Docker Hub Image

Public repository:

https://hub.docker.com/r/muhammetertugrulozcan1/sis-project-app

To download the published image:

    docker pull muhammetertugrulozcan1/sis-project-app:latest

To use the downloaded image, set APP_IMAGE in .env to:

    APP_IMAGE=muhammetertugrulozcan1/sis-project-app:latest

Then run:

    ./scripts/start.sh

Do not use --build when intending to run the downloaded image.

## 11. Publish a Release Image

This operation is intended for the repository owner.

Authenticate with Docker Hub:

    docker login

Build and publish the release:

    ./scripts/push.sh v1.0

The script builds the production image and publishes both
the specified version and the latest tag.

## 12. Troubleshooting

### Docker Permission Denied

Verify Docker service status and group membership:

    sudo systemctl status docker
    groups

Log out and log back in after changing group membership.

### Missing Environment File

    cp .env.example .env
    chmod 600 .env

Configure the password before startup.

### PostgreSQL Connection Failure

    ./scripts/status.sh
    docker logs sis-postgres

Check the database hostname, credentials and network configuration.

### Application Image Is Outdated

    ./scripts/start.sh --build

### Native libpqxx Compatibility

Native integration testing on Ubuntu 26.04 with libpqxx 7.10.0
has encountered a shutdown-related issue.

The supported and validated environment is the Ubuntu 24.04
Docker application image, where all three CTest suites pass.

## 13. Additional Documentation

- README.md: Project overview and architecture
- MANUAL.md: Application usage and CRUD operations
- GitHub Wiki: Weekly development progress
