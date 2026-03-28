
//docker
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