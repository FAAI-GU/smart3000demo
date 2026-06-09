FROM arm64v8/debian:bookworm-slim

WORKDIR /app

RUN apt-get update && \
    apt-get install -y --no-install-recommends build-essential cmake && \
    rm -rf /var/lib/apt/lists/*

COPY . /app

RUN mkdir -p build && cd build && cmake .. && make
