#!/usr/bin/env bash

set -euo pipefail

trap 'echo "Error: Image publication failed at line $LINENO." >&2' ERR

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_DIR"

if [[ ! -f .env ]]; then
    echo "Error: .env file not found." >&2
    exit 1
fi

# shellcheck source=/dev/null
source .env

: "${APP_IMAGE:?Missing APP_IMAGE}"
: "${DOCKERHUB_REPO:?Missing DOCKERHUB_REPO}"

if [[ $# -ne 1 ]]; then
    echo "Usage: $0 <version>" >&2
    echo "Example: $0 v1.0" >&2
    exit 1
fi

VERSION="$1"

if [[ ! "$VERSION" =~ ^v[0-9]+\.[0-9]+(\.[0-9]+)?$ ]]; then
    echo "Error: Invalid version format." >&2
    exit 1
fi

docker info >/dev/null

echo "Building application image..."

docker build \
    --build-arg BUILD_TESTING=OFF \
    --build-arg ENABLE_INTEGRATION_TESTS=OFF \
    -t "$APP_IMAGE" .

echo "Tagging image..."

docker tag "$APP_IMAGE" "$DOCKERHUB_REPO:$VERSION"
docker tag "$APP_IMAGE" "$DOCKERHUB_REPO:latest"

echo "Publishing version $VERSION..."

docker push "$DOCKERHUB_REPO:$VERSION"
docker push "$DOCKERHUB_REPO:latest"

echo "Image publication completed successfully."
echo "Version: $DOCKERHUB_REPO:$VERSION"
echo "Latest: $DOCKERHUB_REPO:latest"
