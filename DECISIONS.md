# Decisions and validation backlog
Proposed, not yet verified against delivered hardware or live provider APIs.

| Decision | Rationale / validation |
|---|---|
| 128×64, two chained panels | More room for dashboards; confirm ordered models and driver chips |
| Local templates + JSON | Low bandwidth, offline clock, smooth scroll; optional assets later |
| Pi 5 backend, Pi 3 ADS-B | Reuse hardware; benchmark and revise if needed |
| MQTT 3.1.1 baseline, Mosquitto | Broad embedded support; expiry in payload |
| One ESP-WROOM-32 for four CC1101 | Shared SPI candidate mapping; validate module matching, GPIO and capture concurrency; split if needed |
| Water/weather/gas/discovery allocation | Existing known targets; fourth radio experimental, not promised electric reception |
| Weather cloud first | Avoid RF dependency for milestone 3 |
| Sports schedule-driven polling | No assumption of official ESPN API; verify coverage and quotas |
| Utility hourly API + Sense adapter | Electric RF not observed; verify authorized access and units |
| Local-first, no public services | Privacy and reliability |

## Open questions before implementation
- Exact ordered panel/controller models, pinouts, driver IC, supply and enclosure dimensions; confirm DMA PSRAM compatibility.
- CC1101 module band/matching, weather station actual frequency, water/gas modulation/rates, electric meter model and utility API access. Existing SDR cannot serve both ADS-B and utility simultaneously.
- Ambient Weather API credentials, Sense supported access/MFA, sports provider and Iowa wrestling coverage, flight enrichment source and permitted quotas.
- Preferred brightness, display placement, quiet hours, aircraft radius, team selection, whether local MQTT already exists, desired data retention.
- Whether expansion GPIO45/46 can safely support I2C with board pull-downs/strapping; do not assume.

References to verify: https://github.com/mrcodetastic/ESP32-HUB75-MatrixPanel-DMA ; https://www.waveshare.com/esp32-s3-rgb-matrix.htm ; https://www.ti.com/product/CC1101 ; https://github.com/merbanan/rtl_433 ; https://github.com/rtl-433/rtl_433_ESP (verify repository/current fork) ; https://github.com/wiedehopf/readsb ; https://mosquitto.org/ ; https://openskynetwork.github.io/opensky-api/ . No live research or hardware validation was performed for this specification. Record verified sources and dates during implementation.

## Revision: charts and existing InfluxDB
Owner confirmed InfluxDB 1.8 in Docker. Reuse it; InfluxQL and Python `influxdb` client are baseline. SQLite remains only for operational cache/dedupe/revisions, not time-series. Proposed new database `display`, subject to owner approval. Existing database names, measurements, auth, retention, network and client compatibility are unverified. No automatic schema migration or retention changes. Basic chart fixtures in M1; data integration follows existing milestones.

## v3 additions
Owner requested web and QR at lower priority, Alexa immediately after sports, then Sonos/Echo now playing. Proposed defaults: FastAPI LAN UI, AWS IoT Core outbound relay, SoCo, short local redirect links, 30s QR overlay. Validate Alexa skill invocation and household authorization, Echo metadata access, local DNS, QR physical readability and media device mapping. No provider API or hardware validation performed. Web/QR placed after other existing milestones; reorder with owner if desired.

## v4
Glance branding accepted for project; startup diagnostics and SSID/MAC agreed. Proposed defaults: 3s ready screen, 5min BLE window, serial fallback, MAC suffix identity with collision handling, optional BLE after compatibility test. RTC battery circuit, connector polarity, board revision, provisioning app/security compatibility and physical button remain unverified. Mockups are illustrative. Parallel backend/emulator work allowed.

## Owner answers, 2026-12-17
| Topic | Decision |
|---|---|
| Repository | One public monorepo on the owner's personal GitHub, layout per AGENTS.md |
| MQTT prefix | `glance/v1` (replaces `homeinfo/v1`; no code existed yet) |
| Deployment | All Pi services in Docker so OS upgrades don't break them; Pi 3 readsb in Docker too, subject to a resource check |
| Emulator | Native (desktop) build of the same C++ rendering code, PNG framebuffer output for golden tests |
| Broker | Existing Mosquitto container on the Pi; reuse it |
| TLS / auth | Existing self-signed local CA; devices authenticate with client certificates (mTLS), as in the owner's other project |
| Network | ASUS RT-AX3000: DHCP reservations and local hostnames available; 2.4 GHz WPA2-PSK available; Pi is the local NTP server |
| OTA | New milestone M4.5 |
| Buttons | Board has only RESET and BOOT; no dedicated user button. Serial is the local diagnostics/reset path unless BOOT (GPIO0) proves safe to read after startup |
| Weather credentials | Owner will create Ambient Weather API and application keys before M3 |
| Sports | Iowa Hawkeyes: football, men's and women's basketball, baseball, men's and women's wrestling (if a provider covers it). Unofficial ESPN endpoints accepted |
| QR links | Uppercase short links for alphanumeric mode; revisit after physical scan tests |
| Desired revision | Self-healing persisted counter (uint32). Backend starts at 1 + max(SQLite value, retained `desired` revision, display's reported revision). Display rule stays "higher revision wins"; display reports `rejected_revision` so a stall is visible. Chosen over per-start generation IDs, which need clock-based ordering on the display |
| Schema conventions | JSON Schema 2020-12 in `schemas/v1`; unknown properties allowed so v1 changes stay additive; per-template `data` schemas only for implemented templates (clock, weather, scoreboard, chart), others added with their milestone. Config carries both IANA and POSIX timezone (firmware has no tz database). `weather.v1` adds an optional `icon` code. Rules JSON Schema can't express (16 KiB cap, unique scene IDs, chart array lengths) are enforced in code |
| TF (microSD) card | Optional: the display runs normally with no card or a failed one. Uses: asset/image cache (LRU) and rotating, size-capped diagnostic logs, flushed periodically rather than per line. Fonts and boot logo stay embedded in firmware (needed to report a card error). No secrets on the card; logs follow the same redaction rules as MQTT (no passwords, setup codes, precise coordinates or real meter IDs). Planned uses: M1 soak-test telemetry CSV (refresh, heap, PSRAM, board temperature) and framebuffer screenshots for comparison with emulator golden images; M4.5 offline firmware update from a signed image on the card (same signature check as OTA). Not used for settings files. Card pins per Waveshare docs CLK=1 CMD=44 D0=17; confirm GPIO44 (UART0 RX) doesn't conflict with the USB serial console |
| Python tooling | uv (locked dependencies), ruff (lint/format), mypy (type checking), pytest; backend runs in Docker |
| Measurement | Bench supply reports amps at the board's 5 V input; IR thermometer for surface temperature only (approximate) |
| License | MIT for the repository (GPL-2.0/3.0 compatible if GPL decoders such as rtl_433 are ever linked; such firmware binaries would then be GPL). Glance name and logo were generated with ChatGPT; OpenAI's Terms of Use assign any rights in output to the user, but wholly AI-generated art is likely not copyrightable, so the logo is effectively free for anyone to use. Hand-drawn icons are the owner's, under MIT |
| Fonts | UI text: X11 misc-fixed BDF 4x6, 5x7, 5x8, 6x10/6x12 (public domain; take from rpi-rgb-led-matrix `fonts/`, excluding non-public-domain `helvR12`/`clR6x12`). Clock digits: Spleen 16x32, fallback 12x24 (BSD-2-Clause; keep notice). Convert 0x20–0xFF to GFXfont; firmware maps UTF-8 to Latin-1 before drawing. Avoid Picopixel/Org_01 (no license) and unvetted u8g2 fonts |
| Display size | 128×64 is the starting size, not a fixed one; owner may add a third panel. HUB75 is one-way, so panels can't be detected: panel size, chain length and arrangement are one setting stored in NVS (default 128×64), changed over USB setup; the test pattern numbers each panel to catch a wrong setting; templates lay out from canvas size; emulator golden tests run at 128×64 and 192×64. Display reports its pixel size in `status.display`; backend sizes charts from it. `chart.v1` cap raised to 256 points per series so a wider display needs no contract change. Wider (more chained panels) is the easy direction; taller (2×2) needs the HUB75 library's virtual-matrix mode and new layouts. A third panel lowers refresh/color depth and adds supply current: measure before buying |

Still open: InfluxDB inventory (owner researching existing setup); exact panel/controller parts (Amazon listings B0GTQ6SSRQ and B0GYDRPTV4, hardware due ~2026-12-21); later-milestone items deferred until reached.

## Firmware toolchain research, 2026-12-18 (proposed; verify on the delivered board)
| Topic | Finding / proposed default |
|---|---|
| PlatformIO platform | Official `platform = espressif32 @ 8.0.0` (Arduino-ESP32 3.3.12, ESP-IDF 5.5.5); it has a `waveshare_esp32_s3_rgb_matrix` board definition. Defer 9.0.0 / Arduino 4.0.0 (released 2026-11-19) to a separate upgrade. pioarduino (55.03.313 = Arduino 3.3.13) is the fallback; pin by release URL, never `stable` |
| HUB75 library | ESP32-HUB75-MatrixPanel-DMA 3.1.3 (MIT), pinned. 64×64, chain 2, `gpio.e = 9`; octal-PSRAM frame buffer via `-DSPIRAM_DMA_BUFFER`. 3.1.1 fixed S3 blackouts during Wi-Fi/TLS/flash writes; flash writes still briefly stall PSRAM DMA |
| Panel driver IC | Must be a supported shift-register type (e.g. ICN2037, FM6126A, ICN2038S, DP3246). PWM-type chips (ICN2053, FM6353, DP3364, MBI5051) are not supported: check panel chip markings on arrival before further work |
| Board (Waveshare SKU 34422) | Docs: docs.waveshare.com/ESP32-S3-RGB-Matrix; github.com/waveshareteam/ESP32-S3-RGB-Matrix (Apache-2.0, schematic). HUB75: R1=4 G1=5 B1=6 R2=7 G2=15 B2=16 A=18 B=8 C=3 D=42 E=9 LAT=40 OE=2 CLK=41. I2C SDA=47 SCL=48: PCF85063A RTC, QMI8658 IMU, SHTC3 temperature/humidity (usable for M1 board temperature). Also ES8311/ES7210 audio + 2 mics, microSD. Buttons RST and BOOT (GPIO0). No documented revisions |
| Flash/PSRAM mode | Schematic names ESP32-S3-WROOM-2-N32R16V (octal flash + octal PSRAM), but board files declare `qio_opi`. Run `esptool flash_id` on arrival and fix the memory mode before relying on it. Octal PSRAM uses GPIO35–37 |
| MQTT client | ESP-IDF esp-mqtt (Apache-2.0) behind a thin project wrapper: mTLS with PEM certs, configurable buffers for 16 KiB retained payloads, own task |
| BLE provisioning | WiFiProv wrapper supports Security 1 (proof of possession) only; Security 2 needs `network_prov_mgr_*` directly. Always set security explicitly; free BLE memory after provisioning. Espressif ESP BLE Provisioning apps support Security 1/2 |
| Native emulator | Adafruit GFX doesn't build natively. Render through a small project canvas interface using GFXfont-format fonts; device backend draws to the DMA driver, native backend writes PNG (lodepng or stb_image_write) for Unity golden tests |
| Python InfluxDB client | `influxdb` 5.3.2 (MIT) is archived/unmaintained; pure Python, test on 3.12+, keep the HTTP fallback adapter ready |
| GPL dependencies | rtl_433 (GPL-2.0), rtl_433_ESP (GPL-3.0), readsb (GPL-3.0-or-later). readsb runs as a separate process (no linking). RF-node firmware that links rtl_433_ESP is distributed as GPL-3.0; RadioLib (MIT) avoids this |

## Display firmware skeleton, 2026-12-19 (builds; not yet run on hardware)
| Topic | Decision |
|---|---|
| Verified versions | PlatformIO Core 6.2.0 (uv tool); `platformio/espressif32 @ 8.0.0` installs Arduino-ESP32 3.3.12 (package 4.30312.261116); HUB75 library 3.1.3; `platformio/native @ 1.2.1`; Unity 2.6.1. `pio run -e esp32s3` builds cleanly against them |
| HUB75 pins | Taken from the board variant's `WS_HUB75_*` macros, which match Waveshare's documented pins |
| Rendering | Templates draw through `glance::Canvas` (RGB565). The driver is built with `NO_GFX`, so Adafruit GFX isn't a dependency; text will use our own GFXfont renderer |
| Emulator | Writes PNGs with a small built-in encoder (uncompressed deflate) instead of lodepng/stb: no third-party code, files are small at panel sizes |
| Startup brightness | 32/255 until current draw is measured |
| Not yet | Geometry from NVS (defaults for now), boot logo, fonts, board temperature, TF card soak logging, golden images |

## Future event source ideas (M9, not scheduled)
| Idea | Notes |
|---|---|
| Approval alerts | Claude Code `Notification` hook publishes "approval needed" to the broker (client cert, short timeout so it never blocks); prompt/tool hooks publish a clear. GitHub PR review requests and Actions waiting for approval come from the backend polling the GitHub API with a read-only token (no webhooks: they need a public endpoint). Show the source only, never command text. Work-account repos need a work token on the home Pi: check employer policy first. Needs `alert.v1` |
