# AI coding assistant instructions
Read README.md and all numbered specifications before coding. Implement milestones in order; do not implement later integrations as prerequisites. Treat MQTT contracts as versioned interfaces. Use small reviewable commits, tests, linting, reproducible builds and example configuration without secrets. Never invent hardware pinouts, RF protocol compatibility, provider endpoints or credentials. Record verified board revisions, dependency versions and provider limitations in DECISIONS.md. Ask before changing public contracts or purchasing hardware. Use synthetic fixtures until live integrations are validated. Do not transmit RF; receivers are passive only. Do not expose MQTT or device management to the internet.

Suggested repository layout:
```
firmware/display/       # ESP32-S3, PlatformIO/Arduino C++
firmware/rf-node/       # ESP-WROOM-32, PlatformIO/Arduino C++
backend/               # Python package, pyproject.toml, tests
schemas/v1/            # JSON Schema contracts
config/                # example YAML, broker ACLs
deploy/               # Compose/systemd examples
assets/                # licensed fonts/icons and build tools
 docs/                 # specifications
```
Use Python 3.12+ initially, Poetry or equivalent locked dependencies, pytest, ruff, type checking; choose a supported ESP32 Arduino core and pin the HUB75 library revision. Keep firmware hardware abstraction separate from rendering and transport. Do not log secrets or commit real meter IDs, coordinates or tokens. Update milestone checklist and document any deviations.

Use existing InfluxDB 1.8 via InfluxQL and the Python `influxdb` package behind a storage adapter. Do not modify existing databases or retention policies without approval. SQLite is only for operational state. Implement basic chart rendering in M1 using fixtures; no database dependency until data integrations.

Read 10-voice-media.md and 11-web-qr.md. M5 voice commands precede M6 media, M7 aircraft, M8 telemetry, M9 events, M10 web and M11 QR. Reserve additive detail links and control contracts early but do not implement later milestones prematurely. Echo metadata is a feasibility task, not a guaranteed official API. Never expose LAN services publicly or automate credential scraping.

Read 12-boot-provisioning.md. Milestones are acceptance priorities; independent backend/API/emulator work may proceed in parallel. Embed native boot logo, use nonblocking startup and test failure states. USB setup required; BLE optional pending framework compatibility. Never bypass TLS validation or connect unverified RTC batteries.
