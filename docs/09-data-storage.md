# Time-series storage: existing InfluxDB 1.8
Owner already runs InfluxDB 1.8 in Docker on backend Pi. Use InfluxQL over HTTP API (normally port 8086) with Python `influxdb` package, pin and test against chosen Python version. If legacy client compatibility fails, implement same adapter using HTTP requests. Do not assume Flux, v2 tokens or SQL. Existing service endpoint, auth and schema must be discovered with owner approval; no new container or automatic upgrade. Connect via shared Docker network or private LAN endpoint, not localhost from a separate container. Never expose database publicly.

## Separation and permissions
Proposed database `display` for new data, existing telemetry read-only via separate credentials where auth is enabled. InfluxDB 1.x permissions are database-level, not measurement-level. Use separate reader and writer accounts where practical; provisioning requires owner/admin approval. Secrets via environment or mounted secret. SQLite remains operational state only (event dedupe, revisions, cache); no duplicate time-series storage. Back up existing database before any approved changes. Do not alter existing retention policies. Verify auth is enabled; otherwise network isolation is essential.

## Adapter
Expose write_points, query_series and health operations behind a Python interface. Batch writes, bounded retries/queues, preserve source timestamps in UTC, handle duplicate point identity (measurement + tags + timestamp), avoid unbounded tag cardinality. Numeric field types consistent; missing fields omitted. Use configurable mappings to existing measurements; do not force migration. Query timeouts and bounded result size; failed queries do not block event processing. Validate query identifiers against trusted config and use parameter binding where supported. No query text from untrusted MQTT or feeds.

## Proposed measurements (new database only)
| Measurement | Tags | Fields |
|---|---|---|
| weather | station, source | temperature_c, humidity_pct, pressure_hpa |
| electric_power | meter, device | watts |
| electric_energy | meter, source | interval_kwh |
| gas_meter / water_meter | meter | cumulative_quantity |
| sports_game | game_id, team | score, win_probability, elapsed_s |
| stock_quote | symbol, currency | price, volume |
| battery | device | voltage, temperature_c |
| product_price | product_id, retailer, currency | price, shipping_cost |

Store units in schema/config, preserve source identity; avoid unique packet IDs as tags. Aircraft history opt-in and short-lived. Suggested new retention policies: high-frequency 7 days, hourly aggregates 365 days, low-frequency history configurable. These are defaults for review, not commands to execute. Use application rollups or approved continuous queries; verify storage budget and late-data behavior. Existing retention unchanged.

## Example InfluxQL
```sql
SELECT mean("watts") AS "value" FROM "electric_power"
WHERE time >= now() - 24h AND time <= now()
GROUP BY time(12m) fill(null)
```
This is illustrative; actual measurement and retention policy must be configured. Align query bounds to buckets or trim partial buckets; 24h / 12m = 120 nominal samples, enforce actual plot-width cap. Use max/min for peaks, sum for interval energy, last for score; query irregular game events separately when needed. Backend formats chart payload and labels. Validate query against fixtures and existing read-only data before deployment.

## Tests
Mock client and optional isolated InfluxDB 1.8 test instance (not production). Verify authentication, timestamps, empty buckets, duplicates, field types, counter resets, downsampling, outage fallback and existing database read-only behavior. Document actual version, network, database mappings and retention approvals in deployment configuration.
