#!/usr/bin/env bash

set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_DIR"

if [[ ! -f .env ]]; then
    echo "Error: .env file not found." >&2
    exit 1
fi

# shellcheck source=/dev/null
source .env

echo "=== Student Information System Status ==="

if docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    echo "Network ($DOCKER_NETWORK): ACTIVE"
else
    echo "Network ($DOCKER_NETWORK): NOT FOUND"
fi

if docker volume inspect "$DOCKER_VOLUME" >/dev/null 2>&1; then
    echo "Volume ($DOCKER_VOLUME): PRESENT"
else
    echo "Volume ($DOCKER_VOLUME): NOT FOUND"
fi

if docker image inspect "$APP_IMAGE" >/dev/null 2>&1; then
    echo "Image ($APP_IMAGE): BUILT"
else
    echo "Image ($APP_IMAGE): NOT BUILT"
fi

print_container_status() {
    local label="$1"
    local container_name="$2"
    if docker container inspect "$container_name" >/dev/null 2>&1; then
        local state
        state="$(docker inspect -f '{{.State.Status}}' "$container_name")"
        echo "$label ($container_name): $state"
    else
        echo "$label ($container_name): not created"
    fi
}

print_container_status "Database Container" "$DB_CONTAINER"
print_container_status "App Container" "$APP_CONTAINER"

if docker container inspect "$DB_CONTAINER" >/dev/null 2>&1 && \
   [[ "$(docker inspect -f '{{.State.Running}}' "$DB_CONTAINER")" == "true" ]]; then
    if docker exec "$DB_CONTAINER" pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
        echo "PostgreSQL Health: READY"
    else
        echo "PostgreSQL Health: NOT READY"
    fi
else
    echo "PostgreSQL Health: OFFLINE"
fi
