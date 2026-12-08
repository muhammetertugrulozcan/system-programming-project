#!/usr/bin/env bash

set -euo pipefail

cleanup_on_error() {
    local exit_code=$?
    echo "Error: Startup failed at line $1 (exit code: $exit_code)." >&2
    exit "$exit_code"
}
trap 'cleanup_on_error $LINENO' ERR

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_DIR"

if [[ ! -f .env ]]; then
    echo "Error: .env file not found." >&2
    echo "Copy .env.example to .env and configure it." >&2
    exit 1
fi

# shellcheck source=/dev/null
source .env

echo "Starting Student Information System..."

# 1. Ensure private Docker network exists
if ! docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    echo "Creating Docker network: $DOCKER_NETWORK"
    docker network create --driver bridge "$DOCKER_NETWORK" >/dev/null
else
    echo "Docker network already exists: $DOCKER_NETWORK"
fi

# 2. Ensure persistent Docker volume exists
if ! docker volume inspect "$DOCKER_VOLUME" >/dev/null 2>&1; then
    echo "Creating Docker volume: $DOCKER_VOLUME"
    docker volume create "$DOCKER_VOLUME" >/dev/null
else
    echo "Docker volume already exists: $DOCKER_VOLUME"
fi

# 3. Start or create PostgreSQL container (idempotent)
if docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    if [[ "$(docker inspect -f '{{.State.Running}}' "$DB_CONTAINER")" == "true" ]]; then
        echo "PostgreSQL container is already running: $DB_CONTAINER"
    else
        echo "Starting existing PostgreSQL container: $DB_CONTAINER"
        docker start "$DB_CONTAINER" >/dev/null
    fi
else
    echo "Creating and starting PostgreSQL container: $DB_CONTAINER"
    docker run -d \
        --name "$DB_CONTAINER" \
        --network "$DOCKER_NETWORK" \
        --env-file .env \
        -v "$DOCKER_VOLUME:/var/lib/postgresql" \
        postgres:latest >/dev/null
fi

# 4. Wait for PostgreSQL readiness
echo "Waiting for PostgreSQL..."
DB_READY=false
for _ in {1..30}; do
    if docker exec "$DB_CONTAINER" pg_isready \
        -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
        DB_READY=true
        break
    fi
    sleep 2
done

if [[ "$DB_READY" != "true" ]]; then
    echo "Error: PostgreSQL readiness timeout." >&2
    exit 1
fi
echo "PostgreSQL is ready."

# 5. Build C++ application image if missing (or if --build is passed)
if [[ "${1:-}" == "--build" ]] || ! docker image inspect "$APP_IMAGE" >/dev/null 2>&1; then
    echo "Building application image: $APP_IMAGE"
    docker build -t "$APP_IMAGE" .
else
    echo "Application image already exists: $APP_IMAGE"
fi

# 6. Remove any stale app container and run the C++ application
if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    docker rm -f "$APP_CONTAINER" >/dev/null
fi

echo "Running C++ application container: $APP_CONTAINER"
docker run --rm \
    --name "$APP_CONTAINER" \
    --network "$DOCKER_NETWORK" \
    --env-file .env \
    "$APP_IMAGE"

echo "Student Information System startup completed successfully."
