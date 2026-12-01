FROM ubuntu:24.04

# Install development dependencies
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    libpqxx-dev \
    && rm -rf /var/lib/apt/lists/*

# Set application working directory
WORKDIR /app

# Copy project files
COPY . .

# Temporary command for initial setup
CMD ["/bin/bash"]
