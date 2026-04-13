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

RUN cmake -S . -B build
RUN cmake --build build --target MonopolyServer

RUN openssl req -new -newkey rsa:2048 -days 365 -nodes -x509 \
    -subj "/C=FR/ST=GrandEst/L=Strasbourg/O=Monopoly/CN=localhost" \
    -keyout server.key -out server.crt

CMD ["./build/MonopolyServer"]
