# Glance backend

Python service for provider adapters, rules and the scene composer. See [docs/07-deployment.md](../docs/07-deployment.md).

Requires [uv](https://docs.astral.sh/uv/). From this directory:

```
uv sync
uv run pytest
uv run ruff check
uv run ruff format --check
uv run mypy
```

Container image, built from the repository root so it can include `schemas/`:

```
docker build -f backend/Dockerfile -t glance-backend .
docker run --rm glance-backend
```
