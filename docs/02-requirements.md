# Requirements and delivery milestones
All timings are initial engineering targets, configurable and subject to hardware/provider validation.

| ID | Requirement | Acceptance |
|---|---|---|
| DISP-01 | Drive 128×64 RGB using DMA; support two chained 64×64 panels or equivalent; panel size and chain length are one setting so panels can be added | Test pattern verifies corners, seam, RGB, row addressing and shows each panel's number and an arrow, so a wrong panel count or arrangement is obvious; no persistent flicker; emulator renders templates at 128×64 and 192×64 |
| DISP-02 | Render text, primitives, icons and clipped scrolling regions | Fixture screenshots and physical demo |
| DISP-03 | Configurable brightness, safe boot blanking, optional auto-dim | No startup flash; manual override works |
| CLK-01 | Local clock with NTP, timezone America/Chicago, DST, optional RTC | Clock runs offline after sync; DST tests; unknown time indicated |
| NET-01 | MQTT reconnect, status, bounded queues, OTA with authentication | Broker outage/restart test; invalid update rejected |
| WX-01 | Current temperature, conditions, humidity and optional forecast | Fixture plus live source; stale indicator on failure |
| SPORT-01 | Configured teams/leagues, scheduled/live/final states, scores and clock | Synthetic Iowa game lifecycle, postponement and correction tests |
| AIR-01 | Local ADS-B tracking, closest relevant aircraft, optional enrichment | Replay fixture; stale aircraft removed; geofence tested |
| RF-01 | Four independent CC1101 receive roles, one ESP32 preferred | Concurrent reception benchmark; split nodes if loss unacceptable |
| UTIL-01 | Normalize water/gas/electric/Sense readings without inventing units | Known meter fixtures; reset/rollover tests; unknown scale flagged |
| EVT-01 | Extensible event adapters, RSS and price watch rules | Duplicate suppression, TTL, quiet hours and acknowledgement tests |
| SEC-01 | Local broker ACLs, unique credentials, secrets outside repo | Unauthorized publish rejected; no public ports |
| OPS-01 | Health, counters, logs, reproducible deploy and backups | Restart recovery and documented restore |

## Milestones
- [ ] M1: physical display, test patterns, local rendering, serial diagnostics. No network required. Measure current, refresh, heap, PSRAM and temperature; aim for >=100 Hz panel refresh if feasible, document actual color-depth tradeoff. If a TF card is present, record soak telemetry CSV and framebuffer screenshots to it.
- [ ] M2: clock, NTP/RTC, timezone, Wi-Fi/MQTT, scene fixture, brightness and fallback. Run overnight.
- [ ] M3: weather adapter using existing station cloud data first, stale handling, clock/weather rotation. RF weather later.
- [ ] M4: sports adapter, team configuration, scheduled polling and live game scene. Test without waiting for a real game.
- [ ] M4.5: authenticated OTA updates (NET-01) with rollback; offline update from a signed image on the TF card; USB recovery documented.
- [ ] M5: Alexa custom skill, authenticated cloud relay, local control commands, acknowledgements; use fixture QR action until M11.
- [ ] M6: Sonos now playing, then Echo metadata feasibility and adapter; do not block Sonos on Echo.
- [ ] M7: Pi ADS-B receiver, geofence, flight enrichment and priority interruption.
- [ ] M8: CC1101 prototype one module at a time, then four; utility and weather normalization, electric/Sense adapters.
- [ ] M9: RSS/price/custom event plugins, quiet hours, multi-display, enclosure refinement.

Out of scope initially: mobile app, cloud hosting, arbitrary remote code execution, full video streaming, public flight feed, RF transmission. Do not block early milestones on these.

## Chart and history requirements
- CH-01: M1 MUST render synthetic line, step and bar charts offline; test physical readability, clipping, missing values and constant series.
- CH-02: Backend MUST query existing InfluxDB 1.8 and compose bounded chart scenes; display MUST NOT query database directly.
- CH-03: Support configurable ranges, aggregation, multiple series, fixed/automatic scales and stale indicators.
- CH-04: M3 adds weather history, M4 sports score history and optional provider win probability; later integrations add utilities, stocks and product prices.
- CH-05: Database outage MUST NOT prevent clock or current-state display. See 08-charts.md and 09-data-storage.md for acceptance tests.

## Voice, media and web requirements
- M10: responsive authenticated LAN dashboard, independent live detail views and historical charts.
- M11: on-demand QR overlay, short redirect URLs, physical phone scan tests.
- VOICE-01: hold/resume, select scene, brightness and details commands; authenticated, expiring, idempotent commands and truthful acknowledgement. Test cloud outage and duplicate delivery.
- MEDIA-01: room mapping, track/artist/album, optional artwork, playback state and progress; stale or unavailable metadata must not be represented as playing. Test pause, seek, grouping and track changes.
- WEB-01: stable resource links and independent browser updates; no public exposure by default. Test phone and desktop, authentication and display rotation independence.
- QR-01: resolve the scene visible when command is handled, hold temporarily, restore rotation; scan real panel with multiple phones. See 10 and 11.

## Startup and provisioning requirements
- BOOT-01 (M1): embedded logo, live diagnostics, native framebuffer emulator and fault fixtures.
- BOOT-02 (M2): full station MAC, SSID, network/clock/TLS/MQTT/backend state; offline recovery and local diagnostics.
- PROV-01 (M2): serial setup and deliberate reset; optional authenticated BLE provisioning with timeout and credential protection.
- CLK-02 (M2): RTC validity, NTP source/age, UTC persistence, fail-closed TLS. See 12-boot-provisioning.md.
