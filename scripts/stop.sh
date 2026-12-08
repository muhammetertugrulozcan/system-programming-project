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

echo "Stopping Student Information System..."

stop_container_if_running() {
    local container_name="$1"
    if docker container inspect "$container_name" >/dev/null 2>&1; then
        if [[ "$(docker inspect -f '{{.State.Running}}' "$container_name")" == "true" ]]; then
            echo "Stopping container: $container_name"
            docker stop "$container_name" >/dev/null
        else
            echo "Container is already stopped: $container_name"
        fi
    else
        echo "Container not found (already removed): $container_name"
    fi
}

stop_container_if_running "$APP_CONTAINER"
stop_container_if_running "$DB_CONTAINER"

echo "Student Information System stopped cleanly. Persistent volume '$DOCKER_VOLUME' preserved."
