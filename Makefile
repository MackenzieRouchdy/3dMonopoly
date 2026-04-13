# docker
up:
	docker compose up -d

down:
	docker compose down

reset:
	docker compose down -v
	docker compose up -d

logs:
	docker compose logs -f

db:
	docker exec -it monopoly-db psql -U monopoly -d monopoly3d

# Server
all: build

build:
	mkdir -p build
	cd build && cmake .. && make -j

run: build
	openssl req -newkey rsa:2048 -nodes -keyout server.key -x509 -days 365 -out server.crt
	LSAN_OPTIONS=suppressions=$PWD/asan.supp DB_HOST=localhost ./build/MonopolyServer

test:
	LSAN_OPTIONS=suppressions=$PWD/asan.supp DB_HOST=localhost ./build/MonopolyTests

clean:
	rm -rf build
