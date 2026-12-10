FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

# Install build and PostgreSQL C++ client dependencies
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    libpqxx-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy build configuration, SQL schema, and source files
COPY CMakeLists.txt ./
COPY include ./include
COPY src ./src
COPY sql ./sql

# Build the C++ application
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && \
    cmake --build build --parallel

# Run the compiled application
CMD ["./build/sis_app"]
