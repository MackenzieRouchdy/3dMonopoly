FROM ubuntu:22.04

RUN apt update && apt install -y \
    libssl-dev \
    g++ \
    cmake \
    make \
    pkg-config \
    libpqxx-dev \
    libpq-dev \
    ccache \
    mold \
    libunittest++-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

RUN openssl req -new -newkey rsa:2048 -days 365 -nodes -x509 \
    -subj "/C=FR/ST=GrandEst/L=Strasbourg/O=Monopoly/CN=localhost" \
    -keyout server.key -out server.crt

ARG CACHEBUST=1778581679

COPY . .

RUN cmake -S . -B build -DUSE_ASAN=OFF -DUSE_TEST_MODE=ON
RUN cmake --build build --target MonopolyServer -j$(nproc)
RUN cmake --build build --target MonopolyTests -j$(nproc)

CMD ["./build/MonopolyServer"]
