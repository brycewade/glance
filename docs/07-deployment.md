# Deployment, operations and testing
Pi 5: Docker Compose or systemd, Mosquitto, Python backend, SQLite operational-state volume and connection to existing Docker-hosted InfluxDB 1.8 (see 09-data-storage.md). Do not deploy or upgrade InfluxDB automatically. Pi 3: native readsb and lightweight Python MQTT adapter under systemd; avoid heavy containers if resources constrained. Configure LAN DNS names or DHCP reservations. Bind broker to LAN/private interfaces, firewall, no anonymous access, separate credentials/ACLs, TLS with local CA where practical. Store secrets in restricted env files or mounted secrets; never bake into images. NTP on all hosts. OTA authenticated, signed where supported, rollback partition if available; physical USB recovery documented. Avoid OTA while display power unstable.

Backend tasks run independently with bounded queues, per-provider timeouts, exponential backoff, graceful shutdown. SQLite WAL, single writer or serialized transactions, migrations, daily backup and restore test. Log structured events with source, latency, quality, error category; redact credentials and precise coordinates. Health endpoint local only. Metrics: provider age/errors, MQTT reconnects, queue depth, scene generation latency, SDR message rate, RF overflow, display refresh/heap/PSRAM. Retention configurable; default raw observations not persisted except diagnostic opt-in. Store normalized history only as needed.

## Testing strategy
- Python unit tests for schema validation, conversions, event transitions, expiry, dedupe, geofence, rate limits and provider fixtures.
- Integration tests with ephemeral Mosquitto and synthetic publishers; assert retained desired state, ACL rejection, duplicate delivery, stale rejection, restart recovery and empty aircraft snapshots.
- Firmware tests for JSON parser, scene arbitration, scrolling and rendering; compile both target boards in CI; hardware-in-loop manual checklist.
- RF bench tests one module at a time, compare against RTL-SDR, then simultaneous reception, Wi-Fi load, queue overflow and 24h soak. Do not transmit test RF unless separately authorized; use recorded data or wired fixtures.
- Display soak 24h with Wi-Fi outage, broker restart, power cycle, max brightness current/temperature checks and clock DST simulation. No persistent flicker or crashes; record measured refresh and heap.
- Security tests malformed/oversized payloads, unauthorized topics, stale retained commands, invalid asset hashes, webhook replay, provider timeout.

## Deliverables per milestone
Source code, locked dependencies, example config, build/deploy instructions, tests, sample MQTT messages, measured hardware results, updated decisions and known limitations. M1 must be independently buildable with no Pi or broker. M2 adds local broker integration. M3/M4 use fixtures before credentials. CI must not require live APIs or hardware. Provide commands for local simulation and MQTT inspection (`mosquitto_sub` with secure credential configuration). Keep production secrets outside repository.

## Optional cloud and web deployment
Terraform manages AWS IoT Core policies/certificates and Lambda infrastructure; Alexa skill manifest/deployment may require ASK tooling and developer account setup. Keep private keys outside Terraform state where possible, restrict Lambda publish and Pi subscribe/ack topics to household/device namespace, rotate credentials. No inbound NAT or public LAN broker. FastAPI serves authenticated LAN UI; use TLS for credentials, CSRF protection for browser commands, no arbitrary URL redirects. Verify local DNS and phone connectivity. Cloud outage must not stop local display.

Provision via USB first; optional authenticated BLE after compatibility testing. Test NTP/RTC/TLS failures, credential recovery and offline diagnostics. Existing LAN DNS/DHCP reservations can use station MAC and unique hostname. No inbound provisioning service required.
