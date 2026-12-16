#!/usr/bin/env bash

set -euo pipefail

trap 'echo "Error: Reset failed at line $LINENO." >&2' ERR

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_DIR"

if [[ ! -f .env ]]; then
    echo "Error: .env file not found." >&2
    exit 1
fi

# shellcheck source=/dev/null
source .env

: "${APP_CONTAINER:?Missing APP_CONTAINER}"
: "${DB_CONTAINER:?Missing DB_CONTAINER}"
: "${DOCKER_NETWORK:?Missing DOCKER_NETWORK}"
: "${DOCKER_VOLUME:?Missing DOCKER_VOLUME}"

if [[ $# -gt 1 ]] || [[ $# -eq 1 && "$1" != "--force" ]]; then
    echo "Usage: $0 [--force]" >&2
    exit 1
fi

docker info >/dev/null

echo "WARNING: Reset permanently deletes database records."
echo "Target volume: $DOCKER_VOLUME"

if [[ "${1:-}" != "--force" ]]; then
    read -r -p "Type RESET to continue: " confirmation
    if [[ "$confirmation" != "RESET" ]]; then
        echo "Reset cancelled."
        exit 0
    fi
fi

remove_container() {
    local name="$1"

    if docker container inspect "$name" >/dev/null 2>&1; then
        docker rm -f "$name" >/dev/null
        echo "Removed container: $name"
    else
        echo "Container already absent: $name"
    fi
}

remove_container "$APP_CONTAINER"
remove_container "$DB_CONTAINER"

if docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    docker network rm "$DOCKER_NETWORK" >/dev/null
    echo "Removed network: $DOCKER_NETWORK"
else
    echo "Network already absent: $DOCKER_NETWORK"
fi

if docker volume inspect "$DOCKER_VOLUME" >/dev/null 2>&1; then
    docker volume rm "$DOCKER_VOLUME" >/dev/null
    echo "Removed volume: $DOCKER_VOLUME"
else
    echo "Volume already absent: $DOCKER_VOLUME"
fi

echo "Student Information System reset completed."
