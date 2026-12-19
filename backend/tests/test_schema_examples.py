"""Every example in schemas/v1/examples must match its expected outcome."""

from __future__ import annotations

import json
from pathlib import Path
from typing import Any

import pytest

from glance.schemas import CONTRACTS, iter_errors, schema_dir

EXAMPLES = schema_dir() / "examples"


def _cases(kind: str) -> list[Any]:
    paths = sorted((EXAMPLES / kind).glob("*.json"))
    assert paths, f"no {kind} examples found in {EXAMPLES / kind}"
    return [pytest.param(path, id=path.stem) for path in paths]


def _contract(path: Path) -> str:
    contract = path.name.split(".", 1)[0]
    assert contract in CONTRACTS, f"{path.name} does not start with a known contract name"
    return contract


def _load(path: Path) -> Any:
    return json.loads(path.read_text(encoding="utf-8"))


@pytest.mark.parametrize("path", _cases("valid"))
def test_valid_example_passes(path: Path) -> None:
    errors = [error.message for error in iter_errors(_contract(path), _load(path))]
    assert errors == []


@pytest.mark.parametrize("path", _cases("invalid"))
def test_invalid_example_fails(path: Path) -> None:
    assert list(iter_errors(_contract(path), _load(path))), f"{path.name} unexpectedly passed"


def test_unknown_contract_is_rejected() -> None:
    with pytest.raises(KeyError):
        list(iter_errors("nonexistent", {}))
