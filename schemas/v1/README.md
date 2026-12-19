# Glance MQTT contracts, v1

JSON Schema 2020-12 for topics under `glance/v1`. The topic table, QoS and retain rules are in [docs/04-mqtt.md](../../docs/04-mqtt.md).

| Topic (relative to `glance/v1`) | Schema |
|---|---|
| `display/<id>/desired` | [desired.schema.json](desired.schema.json), scene data per template in [templates/](templates/) |
| `display/<id>/config` | [config.schema.json](config.schema.json) |
| `display/<id>/reported` | [reported.schema.json](reported.schema.json) |
| `display/<id>/command` | [command.schema.json](command.schema.json) |
| `display/<id>/ack` | [ack.schema.json](ack.schema.json) |
| `device/<id>/status` | [status.schema.json](status.schema.json) |
| `device/<id>/metrics` | [metrics.schema.json](metrics.schema.json) |

Schemas for source and state topics (`rf/`, `adsb/`, `state/`, `events/`) and the remaining templates (`aircraft.v1`, `utility.v1`, `ticker.v1`, `alert.v1`, `now_playing.v1`) are added with the milestone that first uses them.

## Conventions
- Changes within v1 are additive only. Schemas allow unknown properties so older consumers ignore new fields; a breaking change means `v: 2` and a new directory.
- Timestamps are UTC with a `Z` suffix. Unknown values are `null`, never zero.
- `desired` validates `data` only for the templates listed in [templates/](templates/). Scenes with other templates pass, and the display skips and reports them.

## Rules checked in code, not by the schemas
- Serialized `desired` payload ≤ 16 KiB (UTF-8); reduce samples or drop lower-priority charts, never truncate.
- Scene IDs unique within a `desired` set.
- `chart.v1`: each series' `x` and `values` arrays have equal length; `y_axis.min` < `y_axis.max` when both are set; publishers serialize without NaN or Infinity.
- `config.brightness.min` ≤ `max`.
- Command `expires_at` is after `issued_at`, and expired commands are rejected.

## Examples
`examples/valid/` must pass and `examples/invalid/` must fail; each invalid file has exactly one defect. File names start with the schema name (`desired.chart-uniform.json` → `desired.schema.json`). All values are synthetic.
