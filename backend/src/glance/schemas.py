"""Validation of MQTT payloads against the JSON Schemas in schemas/v1."""

from __future__ import annotations

import json
import os
from collections.abc import Iterator
from functools import cache
from pathlib import Path
from typing import Any

from jsonschema import Draft202012Validator, ValidationError
from referencing import Registry, Resource

SCHEMA_DIR_ENV = "GLANCE_SCHEMA_DIR"

# Contract names map to schemas/v1/<name>.schema.json.
CONTRACTS = ("desired", "config", "reported", "command", "ack", "status", "metrics")


def schema_dir() -> Path:
    """Locate schemas/v1: $GLANCE_SCHEMA_DIR in containers, else the repository checkout."""
    configured = os.environ.get(SCHEMA_DIR_ENV)
    if configured:
        return Path(configured)
    return Path(__file__).resolve().parents[3] / "schemas" / "v1"


def _load_all(directory: Path) -> dict[str, dict[str, Any]]:
    schemas: dict[str, dict[str, Any]] = {}
    for path in sorted(directory.rglob("*.schema.json")):
        schema = json.loads(path.read_text(encoding="utf-8"))
        Draft202012Validator.check_schema(schema)
        schemas[path.relative_to(directory).as_posix()] = schema
    if not schemas:
        raise FileNotFoundError(f"no *.schema.json files in {directory}")
    return schemas


@cache
def _validators(directory: Path) -> dict[str, Draft202012Validator]:
    schemas = _load_all(directory)
    registry: Registry[Any] = Registry().with_resources(
        (schema["$id"], Resource.from_contents(schema)) for schema in schemas.values()
    )
    return {
        name: Draft202012Validator(
            schemas[f"{name}.schema.json"],
            registry=registry,
            format_checker=Draft202012Validator.FORMAT_CHECKER,
        )
        for name in CONTRACTS
    }


def iter_errors(
    contract: str, payload: Any, directory: Path | None = None
) -> Iterator[ValidationError]:
    """Yield every schema violation of payload for the named contract."""
    validators = _validators(directory or schema_dir())
    if contract not in validators:
        raise KeyError(f"unknown contract {contract!r}; expected one of {CONTRACTS}")
    yield from validators[contract].iter_errors(payload)


def validate(contract: str, payload: Any, directory: Path | None = None) -> None:
    """Raise ValidationError for the first violation of the named contract."""
    for error in iter_errors(contract, payload, directory):
        raise error
