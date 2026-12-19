# MQTT v1 contracts
Broker Mosquitto on LAN, MQTT 3.1.1 baseline (v5 optional). Prefix `glance/v1`. UTF-8 JSON, UTC RFC3339 timestamps, stable IDs, SI canonical units unless explicitly named. Unknown values null, never zero by default. Reject unsupported major versions, malformed or oversized payloads. All examples synthetic. QoS 1 duplicates possible; consumers deduplicate by source + boot_id + seq or event_id. QoS 0 for high-rate snapshots. Retain state, never raw observations or transient commands. MQTT 3.1.1 has no expiry property; enforce payload expiry. Use TLS where feasible, unique credentials and ACLs even on isolated LAN.

| Topic (relative to prefix) | Publisher | QoS | Retain |
|---|---|---:|---|
| `rf/<node>/observation` | RF node | 1 | no |
| `adsb/<receiver>/snapshot` | Pi adapter | 0 | no |
| `state/weather/<station>` | backend | 1 | yes |
| `state/utility/<meter>` | backend | 1 | yes |
| `state/sports/<league>/<game>` | backend | 1 | yes |
| `state/aircraft/nearby` | backend | 1 | yes |
| `events/<type>` | backend | 1 | no |
| `display/<id>/desired` | composer | 1 | yes |
| `display/<id>/config` | backend/admin | 1 | yes |
| `display/<id>/reported` | display | 1 | yes |
| `device/<id>/status` | device/service | 1 | yes |
| `device/<id>/metrics` | device/service | 0 | no |

## RF observation
```json
{"v":1,"source":"rf01","boot_id":"b7f2","seq":42,"observed_at":"2026-12-17T20:00:00Z","uptime_ms":42000,"radio":1,"frequency_hz":915000000,"protocol":"Neptune-R900","sensor_id":"water01","rssi_dbm":-71,"crc_ok":true,"data":{"consumption_raw":14058000,"scale":null,"unit":null}}
```
Frequency is tuned center, not measured carrier; protocol and CRC may be null if unknown. Map real IDs to local aliases. If clock not synced use observed_at null and uptime; backend stamps received_at. Weather data example: `{"temperature_c":-2.1,"humidity_pct":75,"wind_speed_mps":3.2,"rain_total_mm":null}`. Gas raw counters retain original units/scale metadata. Optional bounded diagnostic raw hex field only when enabled; never continuous raw RF over MQTT. Queue max 128 observations, drop oldest on overflow, count drops; no persistent flash writes per packet. Publish with QoS1, backoff, stable seq for retries.

## ADS-B snapshot
```json
{"v":1,"source":"adsb01","boot_id":"a2","seq":15,"observed_at":"2026-12-17T20:00:00Z","aircraft":[{"icao":"abc123","callsign":"UAL1842","lat":41.8,"lon":-91.6,"altitude_baro_ft":35000,"ground_speed_kt":423,"track_deg":90,"position_age_s":2,"message_age_s":1,"rssi_dbfs":-18}]}
```
Adapter reads readsb JSON, maps field names and preserves nulls, validates positions and timestamps. Snapshot is complete for configured receiver scope; empty list is valid. Cap payload at 64 KiB by filtering configured radius or splitting with documented snapshot IDs if necessary. Backend rejects stale positions, computes distance/bearing, adds optional route/type enrichment. Do not infer route from callsign alone. No raw IQ transport.

## Normalized state
```json
{"v":1,"source":"ambient-cloud","observed_at":"2026-12-17T20:00:00Z","received_at":"2026-12-17T20:00:03Z","expires_at":"2026-12-17T20:15:00Z","quality":"ok","data":{"temperature_c":-2.1,"humidity_pct":75,"condition":null}}
```
Same envelope for utility (meter alias, cumulative quantity/unit, optional interval usage and power_w), sports (game_id, teams, scores, status, period, clock, scheduled_at), aircraft (list of enriched tracks). Quality enum ok/stale/estimated/unknown; do not silently merge conflicting sources. Expired state can remain cached but not presented as current.

## Events and desired display
```json
{"v":1,"event_id":"sports:game123:start","type":"sports.live","created_at":"2026-12-17T20:00:00Z","expires_at":"2026-12-17T23:00:00Z","priority":60,"dedupe_key":"game123:live","data":{"game_id":"game123"}}
```
```json
{"v":1,"revision":103,"generated_at":"2026-12-17T20:00:00Z","scenes":[{"id":"game123","template":"scoreboard.v1","priority":60,"expires_at":"2026-12-17T20:02:00Z","min_dwell_ms":8000,"data":{"home":"IOWA","away":"NEB","home_score":24,"away_score":10,"period":"Q4","clock":"03:42","status":"live"}},{"id":"weather","template":"weather.v1","priority":20,"expires_at":"2026-12-17T20:15:00Z","min_dwell_ms":8000,"data":{"temperature_c":-2.1,"condition":"Cloudy"}}]}
```
Desired is a complete scene set, replacing previous set atomically, max 16 scenes and 16 KiB. Backend publishes on meaningful change and heartbeat before expiry; revision is a uint32 counter persisted in SQLite; on startup the backend resumes at 1 + the highest of the persisted value, the retained desired revision and the display's reported revision, so a lost database cannot stall the display. Device rejects older revisions, handles reboot by accepting current retained valid snapshot, discards expired scenes, falls back to local clock. Unknown template skipped and reported. Config includes timezone, brightness, quiet hours, priorities, rotation duration; validate bounds. Report revision, rejected_revision (last refused, null if none), skipped unknown-template scenes, active_scene, firmware_version, error and timestamp. Status retained online with offline LWT; metrics include uptime, heap, RSSI, drops. ACLs: RF only own observation/status; ADS-B only own snapshot/status; display read own desired/config, write own reported/status; backend read sources, write state/events/desired; admin config only. No wildcard write for devices.

## Chart scenes
`chart.v1` uses the existing desired scene envelope and expiry/revision rules. See 08-charts.md for payload. Maximum 120 points per series, four series per chart, and existing 16 KiB total desired-state limit (including all scenes). Composer MUST reduce samples or omit lower-priority charts if serialized UTF-8 payload exceeds limit; never truncate JSON. Use null for missing samples. No database credentials or queries in MQTT messages.

## Control, media and deep links (additive v1)
Relative topics: `display/<id>/command` (backend command handler only, QoS1 non-retained), `display/<id>/ack` (display only, QoS1 non-retained), `state/media/<source>/<device>` (backend, QoS1 retained). Extend ACLs accordingly. Example command:
```json
{"v":1,"command_id":"c123","issued_at":"2026-12-17T20:00:00Z","expires_at":"2026-12-17T20:00:10Z","action":"show_details","args":{"duration_s":30}}
```
Actions: show_details, hold, resume, select_scene (scene_id), set_brightness (0–100). Reject expired, unauthorized, unknown or malformed commands; deduplicate command IDs across reconnects within expiry. Ack includes command_id, status (applied/rejected/unavailable), reason, active_scene and timestamp. Cloud reply distinguishes accepted from applied; never claim success without ack. Desired scenes may include optional `detail_url` (LAN URL) and `resource_id`; reported state includes active scene and revision. Resolve details against the actually rendered scene at command receipt, not the next scheduled scene. No retained commands.
```json
{"v":1,"source":"sonos","observed_at":"2026-12-17T20:00:00Z","expires_at":"2026-12-17T20:01:00Z","data":{"device_id":"living-room","room":"living-room","state":"playing","track":"Example","artist":"Example Artist","album":null,"duration_ms":240000,"position_ms":30000,"artwork_id":null}}
```
Media state uses normal expiry rules; unknown fields null. `now_playing.v1` scene carries normalized metadata and optional cached artwork reference. No credentials or arbitrary remote image URLs in firmware messages.

## Additive diagnostic fields
Device status may include station_mac, hostname, firmware_version, build_sha, configured_ssid, connected_ssid, wifi_state, ip, rssi_dbm, clock_state, rtc_valid, ntp_state, last_sync_at, tls_state, mqtt_state, backend_state, reset_reason and display (pixel width and height). Unknown values null; detailed counters in metrics. Never publish passwords or BLE proof. Add control actions show_diagnostics, show_network_status, show_system_status using existing command envelope and acknowledgements; local fallback independent of MQTT.
