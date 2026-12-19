# Chart rendering specification
Charts are reusable local rendering primitives, not streamed bitmaps. M1 implements line, step and bar with synthetic fixtures; area and sparkline next, stacked bar, candlestick, gauge and scatter optional later. Chart elements may be embedded in future layout.v1.

## Payload example (scene data)
```json
{"type":"line","title":"Home Power","value":"1.42 kW","subtitle":"Last hour","x_axis":{"type":"time","start":"2026-12-17T20:00:00Z","step_s":600,"labels":["20:00","21:00"]},"y_axis":{"min":0,"max":5000,"unit":"W"},"series":[{"name":"Power","color":"#64CAFF","values":[420,380,null,2800,950,1400,1420]}],"options":{"fill":true,"grid":true,"show_latest":true}}
```
Uniform samples use start and step_s; irregular samples use explicit numeric x coordinates (elapsed seconds or numeric units) in each series, with equal-length x and values arrays. Axis bounds optional for auto-scale; fixed bounds clip values. All series share axes initially; incompatible units require separate charts or explicit normalization. Null breaks lines; never convert to zero. Step charts hold last value only across known valid intervals. Labels are optional, clipped, and must not imply a different time domain. Use local timezone labels supplied by backend or configured on device; UTC timestamps remain canonical. Maximum 4 series, 120 points each, 16 KiB total desired scene payload. Reject nonfinite values, invalid bounds and unsupported types. Constant ranges receive deterministic padding. Render within plot bounds using integer pixel coordinates; reserve space for title/current value and optional axes. Threshold lines optional. No animation required in M1.

## Backend composition
Query and aggregate for actual plot width; average for trends, min/max envelope for spikes, sum for interval energy, last for score/counters. Preserve chronological order and gaps; use explicit buckets and timestamps. Do not sum instantaneous watts or cumulative meter readings. Derive interval energy from counter deltas with reset handling or integrate power with gap checks. Configurable refresh, range, dwell, priority and expiry; rotate ranges as distinct scenes. Use stale indicators and do not extend expiry on failed queries. Chart configuration can reference an approved read-only query, never arbitrary MQTT-supplied query text.

## Acceptance
Golden framebuffer fixtures for negative/constant values, missing data, irregular timestamps, multiple series, out-of-range points and max payload. Verify step score changes and bar baseline; verify power spike survives max aggregation. Test 128x64 physical readability, reconnect, unchanged scene refresh, and chart expiry. Database outage leaves clock/current state functional.
