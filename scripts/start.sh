#!/usr/bin/env bash

set -euo pipefail

# Report unexpected errors
trap 'echo "Startup failed at line $LINENO" >&2' ERR

# Locate project directory
PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_DIR"

# Check environment configuration
if [[ ! -f .env ]]; then
    echo "Error: .env file not found."
    echo "Copy .env.example to .env and configure it."
    exit 1
fi

# Load environment variables
# shellcheck source=/dev/null
source .env

echo "Starting Student Information System..."

# Create Docker network if necessary
if ! docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    docker network create --driver bridge "$DOCKER_NETWORK"
fi

# Create persistent volume if necessary
if ! docker volume inspect "$DOCKER_VOLUME" >/dev/null 2>&1; then
    docker volume create "$DOCKER_VOLUME"
fi

# Start or create PostgreSQL container
if docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    docker start "$DB_CONTAINER" >/dev/null
else
    docker run -d \
        --name "$DB_CONTAINER" \
        --network "$DOCKER_NETWORK" \
        --env-file .env \
        -v "$DOCKER_VOLUME:/var/lib/postgresql" \
        postgres:latest
fi

# Wait for PostgreSQL readiness
echo "Waiting for PostgreSQL..."

for _ in {1..30}; do
    if docker exec "$DB_CONTAINER" pg_isready \
        -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
        echo "PostgreSQL is ready."
        exit 0
    fi

    sleep 2
done

echo "Error: PostgreSQL readiness timeout." >&2
exit 1
