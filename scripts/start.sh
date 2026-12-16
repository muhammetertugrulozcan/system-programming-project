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

FORCE_BUILD=false
CHECK_ONLY=false
for arg in "$@"; do
    case "$arg" in
        --build) FORCE_BUILD=true ;;
        --check) CHECK_ONLY=true ;;
        *) echo "Error: Unknown option '$arg'" >&2; exit 1 ;;
    esac
done

if [[ ! -f .env ]]; then
    echo "Error: .env file not found." >&2
    exit 1
fi

# shellcheck source=/dev/null
source .env

echo "Starting Student Information System..."
if ! docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    docker network create --driver bridge "$DOCKER_NETWORK" >/dev/null
fi
if ! docker volume inspect "$DOCKER_VOLUME" >/dev/null 2>&1; then
    docker volume create "$DOCKER_VOLUME" >/dev/null
fi
if docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    if [[ "$(docker inspect -f '{{.State.Running}}' "$DB_CONTAINER")" != "true" ]]; then
        docker start "$DB_CONTAINER" >/dev/null
    fi
else
    docker run -d --name "$DB_CONTAINER" --network "$DOCKER_NETWORK" \
        --env-file .env -v "$DOCKER_VOLUME:/var/lib/postgresql" postgres:latest >/dev/null
fi

echo "Waiting for PostgreSQL..."
DB_READY=false
for _ in {1..30}; do
    if docker exec "$DB_CONTAINER" pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
        DB_READY=true; break
    fi
    sleep 2
done
[[ "$DB_READY" == "true" ]] || { echo "Error: PostgreSQL timeout." >&2; exit 1; }
echo "PostgreSQL is ready."

if [[ "$FORCE_BUILD" == "true" ]] || ! docker image inspect "$APP_IMAGE" >/dev/null 2>&1; then
    docker build -t "$APP_IMAGE" .
fi
if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    docker rm -f "$APP_CONTAINER" >/dev/null
fi

if [[ "$CHECK_ONLY" == "true" ]] || [[ ! -t 0 ]]; then
    docker run --rm --name "$APP_CONTAINER" --network "$DOCKER_NETWORK" --env-file .env \
        "$APP_IMAGE" ./build/sis_app --check
else
    docker run --rm -it --name "$APP_CONTAINER" --network "$DOCKER_NETWORK" --env-file .env \
        "$APP_IMAGE"
fi
echo "Student Information System startup completed successfully."
