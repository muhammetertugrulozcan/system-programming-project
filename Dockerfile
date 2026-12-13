FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

# Install build and PostgreSQL C++ client dependencies
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    libpqxx-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Build configuration
ARG BUILD_TESTING=OFF
ARG ENABLE_INTEGRATION_TESTS=OFF

# Copy project files
COPY CMakeLists.txt ./
COPY include ./include
COPY src ./src
COPY sql ./sql
COPY tests ./tests

# Build application and optional tests
RUN cmake -S . -B build \
    -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_TESTING=${BUILD_TESTING} \
    -DENABLE_INTEGRATION_TESTS=${ENABLE_INTEGRATION_TESTS} \
    && cmake --build build --parallel 2

CMD ["./build/sis_app"]
