# Build from the repository root: docker build -f backend/Dockerfile -t glance-backend .
FROM python:3.14-slim

COPY --from=ghcr.io/astral-sh/uv:0.11.17 /uv /usr/local/bin/uv

ENV UV_COMPILE_BYTECODE=1 \
    UV_LINK_MODE=copy \
    UV_PYTHON_DOWNLOADS=never \
    GLANCE_SCHEMA_DIR=/app/schemas/v1 \
    PATH="/app/backend/.venv/bin:$PATH"

WORKDIR /app/backend
COPY backend/pyproject.toml backend/uv.lock backend/README.md backend/.python-version ./
RUN uv sync --locked --no-dev --no-install-project
COPY backend/src ./src
RUN uv sync --locked --no-dev
COPY schemas/v1 /app/schemas/v1

RUN useradd --system --uid 10001 --no-create-home glance
USER glance

CMD ["python", "-m", "glance"]
