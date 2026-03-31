FROM ubuntu:22.04

RUN apt update && apt install -y \
    libssl-dev \
    g++ \
    cmake \
    make \
    pkg-config \
    libpqxx-dev \
    libpq-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY . .

RUN cmake -S . -B build -DBUILD_TESTS=ON
RUN cmake --build build

RUN openssl req -new -newkey rsa:2048 -days 365 -nodes -x509 \
    -subj "/C=FR/ST=GrandEst/L=Strasbourg/O=Monopoly/CN=localhost" \
    -keyout server.key -out server.crt

CMD ["./build/MonopolyServer"]
