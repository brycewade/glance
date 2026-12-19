"""Container entry point: verify the schemas load, then exit. Services are added per milestone."""

from __future__ import annotations

from glance import __version__
from glance.schemas import CONTRACTS, schema_dir, validate


def main() -> None:
    validate("status", {"v": 1, "state": "offline"})
    print(f"glance-backend {__version__}: {len(CONTRACTS)} contracts loaded from {schema_dir()}")


if __name__ == "__main__":
    main()
