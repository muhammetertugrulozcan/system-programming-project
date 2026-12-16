#!/usr/bin/env bash

set -euo pipefail

trap 'echo "Error: Stop failed at line $LINENO." >&2' ERR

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

docker info >/dev/null

echo "Stopping Student Information System..."

stop_and_remove_container() {
    local name="$1"

    if docker container inspect "$name" >/dev/null 2>&1; then
        if [[ "$(docker inspect -f '{{.State.Running}}' "$name")" == "true" ]]; then
            docker stop "$name" >/dev/null
            echo "Stopped container: $name"
        fi

        if docker container inspect "$name" >/dev/null 2>&1; then
            docker rm "$name" >/dev/null
            echo "Removed container: $name"
        else
            echo "Container automatically removed: $name"
        fi
    else
        echo "Container already absent: $name"
    fi
}

stop_and_remove_container "$APP_CONTAINER"
stop_and_remove_container "$DB_CONTAINER"

if docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    docker network rm "$DOCKER_NETWORK" >/dev/null
    echo "Removed network: $DOCKER_NETWORK"
else
    echo "Network already absent: $DOCKER_NETWORK"
fi

echo "System stopped successfully."
echo "Persistent volume '$DOCKER_VOLUME' preserved."
