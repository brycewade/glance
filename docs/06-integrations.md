# Provider adapters and event rules
Provider URLs, auth, quotas and terms must be verified before implementation; links below are starting points, not verified current contracts. Each adapter implements fetch/parse/normalize/health, timeout, retry with jitter, cache and fixture tests. Use conditional HTTP requests where supported, honor Retry-After and rate limits. Never block display on provider failure.

## Weather (M3)
Start with existing Ambient Weather WS-2902 cloud uploads. Candidate Ambient Weather API (https://ambientweather.com/), API/application keys as required; Weathercloud or Weather Underground only if authorized API available. Poll 60–120s or use supported push. Local CC1101 weather later; compare timestamps and prefer fresh local readings, fall back to cloud. For forecast/conditions use NWS API https://www.weather.gov/documentation/services-web-api (US), cache forecast 15–30 min, use required User-Agent. Do not derive condition from temperature alone. Display Fahrenheit locally, canonical Celsius in state.

## Sports (M4)
Configure favorite teams by stable provider IDs (initial Iowa Hawkeyes football, men's/women's basketball and wrestling where coverage exists). Candidate ESPN public-site JSON endpoints are unofficial and may change; evaluate licensed alternatives if reliability/coverage insufficient. No assumption of public MCP or official API. Provider interface `list_games(team_ids, start, end)` and `get_game(game_id)`; normalize scheduled_at UTC, status scheduled/live/halftime/delayed/postponed/final/canceled, scores nullable, period and clock as supplied. Discover schedule daily (next 7 days) and refresh on restart; poll upcoming games hourly, within 30 min of scheduled start every 1–2 min, live every 15–30s if quota allows, final once more after 5–15 min for corrections. Provider status, not scheduled time alone, determines live. Generate event on transition to live, score change, final; dedupe by game ID and state revision. Keep scoreboard eligible while live, expire after 2 min without fresh data or label stale, final score eligible 30 min configurable. Handle overtime, delayed starts, doubleheaders and wrestling dual vs individual bouts; no fabricated game clock. Configurable game filters, quiet hours and favorite team priority. Fixture simulates whole game including postponement and corrections.

## ADS-B (M7)
Read local receiver snapshots; compute great-circle distance to configured home coordinates and bearing; optional slant range if altitude reference known. Initial enter radius 10 mi, exit 12 mi hysteresis, max position age 15s; configurable altitude and approach filters. Select nearest valid aircraft, avoid rapid switching (hold 8s unless stale/clearly closer). Display callsign/ICAO, altitude, ground speed, bearing, distance. Enrich aircraft type/airline via local aircraft database or authorized OpenSky/other provider; route origin/destination via authorized flight API if available, cache positive/negative results and respect quotas. Unknown route stays unknown. No flight data API required for basic tracking. Do not publish home location or local aircraft feed externally by default.

## Utility and electric meter (M8)
Water Neptune R900 and gas SCMplus already observed on RTL-SDR; verify units and counter multipliers against physical meter/bill before calculating usage. Track rollover/reset, gaps, duplicate frames and implausible jumps. Rate = delta / elapsed time only when scale known; mark interval-derived rates as estimates. Do not treat cumulative counters as instantaneous flow.
Electric meter has not been observed over SDR. Possible PLC, mesh, hopping, encryption or different band; no assumption of RF protocol. Inspect meter model/FCC ID and utility documentation, ask Corridor Energy Cooperative about customer HAN or data export. Prefer existing hourly utility usage API if authorized; verify endpoint/auth, timezone, interval boundaries, import/export and units. Poll hourly after expected publication lag, backfill last 48h for corrections. Hourly kWh is not real-time kW; average kW = kWh / interval hours. Consider Green Button export if offered. No meter tampering, bypass or RF transmission.

## Sense
Sense home energy monitor cloud integration: evaluate official supported export/API first (https://sense.com/). Community Python libraries such as sense-energy are candidates, not guaranteed supported; verify maintenance, MFA/auth and terms. Do not assume local API. Use separate adapter and secrets; poll real-time power 10–30s only if permitted, otherwise slower; cache daily totals. Normalize power_w, energy_kwh, device estimates, timestamp, quality. Keep Sense instantaneous estimates distinct from utility billing-grade interval energy; never add them together. If auth unavailable, use manual export or optional local CT monitor (future, professionally installed if mains work required). No credential scraping or bypass.

## RSS and price watches (M9)
RSS/Atom adapter uses feedparser, conditional GET, 5–15 min default, allowlisted URLs, strip HTML, cap size, disable external XML entities, dedupe GUID or canonical URL/content hash. Rules match title/source/keywords, publish ticker event with TTL and quiet hours. Do not display full article or fetch arbitrary URLs from feed. Price watch config includes product ID/URL, merchant, currency, target price, availability, shipping/tax treatment, cooldown. Prefer merchant API, authorized feed or user-provided price tracker webhook; no bypass of CAPTCHA/login or unsupported scraping. Compare like-for-like SKU/condition, distinguish delivered price from item price, notify only threshold crossing or meaningful drop, dedupe 24h. No automatic purchases. Generic webhook endpoint authenticated with HMAC/token, replay protection, rate limits and schema validation; can accept alerts from home automation, CI, calendar, etc. No inbound internet exposure by default.

Example configuration (synthetic):
```yaml
sports:
  teams: [{provider: example, id: iowa-football, priority: 60}]
aircraft: {enter_radius_mi: 10, exit_radius_mi: 12, max_position_age_s: 15}
feeds:
  - {id: tech, url: 'https://example.org/feed.xml', keywords: ['release'], ttl_s: 3600}
price_watches:
  - {id: gadget, provider: webhook, currency: USD, target_price: 99.00, cooldown_s: 86400}
```
Event plugin contract: normalized event envelope, stable dedupe key, priority, expiry, template mapping, optional acknowledgement. Persist last seen state in SQLite, bound retention (default 30 days), allow manual disable per adapter. Never display secrets or private sensor identifiers.

## Historical data and stocks
Persist normalized numeric weather, utility, sports and price observations in InfluxDB as configured. Sports score progression uses elapsed game time where available, with step interpolation; otherwise label observation time explicitly. Win probability is optional provider data, never fabricated. Add stock quote adapter after M4 (default M9); validate authorized provider, market hours, currency, delayed quotes, rate limits and historical data rights. Price alerts use configured thresholds and dedupe; chart timestamps must reflect source observations, not polling time when known.

## Voice, media and web
See 10-voice-media.md for Alexa command relay and independent Sonos/Echo metadata adapters; see 11-web-qr.md for web resource links. Do not assume custom skills can read Echo music playback. Validate Amazon Music metadata on actual devices.
