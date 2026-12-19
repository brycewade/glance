# Display rendering and scheduling
Use local template rendering as primary protocol. A 128×64 RGB565 frame is 16 KiB; RGB888 24 KiB, before encoding. Streaming full frames wastes bandwidth and makes clock/scrolling dependent on network. Use Adafruit GFX-compatible primitives, fonts, icons, clipping and DMA driver. Maintain logical framebuffer and render dirty scenes at 20–30 FPS when animated, lower when static; DMA refresh independent. Double buffering if memory/refresh permit. Measure rather than assume.

## Template contract
| Template | Required data | Layout intent |
|---|---|---|
| clock.v1 | none (local time) | Large HH:MM, date, optional seconds |
| weather.v1 | temperature_c | Icon, temperature, condition, optional humidity |
| scoreboard.v1 | home, away, scores (nullable), status | Team abbreviations, large scores, period/clock |
| aircraft.v1 | callsign or ICAO, distance_km | Route if known, altitude, speed, bearing |
| utility.v1 | label, value, unit | Large value, trend/age |
| chart.v1 | type, series, x_axis, y_axis | Bounded local chart rendering; see 08-charts.md |
| ticker.v1 | title, text | Header and scrolling body |
| alert.v1 | title, text | High contrast, bounded duration |

Display size is not fixed: panel width, panel height, chain length and arrangement come from one geometry setting (default 128×64), stored in NVS and changed over the USB setup connection without reflashing. HUB75 is one-way, so panels cannot be detected; a wrong setting gives a scrambled image, not an error. Templates lay out from the canvas width and height, never literal pixel numbers. Fonts are fixed pixel sizes, so templates choose a layout by size range rather than scaling. On 128×64 (x=0..127, y=0..63), header y=0..10, main y=12..49, footer y=51..63 is a starting convention, not mandatory. Use actual font metrics. Team logos and airline icons optional; fallback to text. UTF-8 supported subset, replace unsupported glyphs safely. Never execute markup/scripts received from feeds.

## Scrolling
Each text region defines bounds, overflow mode (clip/ellipsis/marquee/wrap/page), alignment and speed. Default marquee only for text wider than region, 20 pixels/sec, 1000ms initial pause, 800ms end pause, then restart or loop with 12px gap. Clip to region so header/scores stay fixed. Use monotonic elapsed time, not frame counts or MQTT messages. Reset offset only when content changes or scene re-enters; unchanged heartbeat must not reset. Long multi-line content paginates with configurable dwell; cap input at 512 characters per field. For critical numeric values choose smaller font/abbreviation rather than marquee.

## Optional custom layout and assets (after M4)
Declarative `layout.v1` supports bounded text/rect/line/icon/image elements with x,y,w,h (validated against the display's reported size), RGB color, font ID and overflow. Max 32 elements, validate bounds and sizes. No arbitrary code. Asset manifest contains ID, SHA256, format, dimensions and size; download over authenticated local HTTP(S) from allowlisted host, verify hash, cache in flash/SD, LRU eviction. RGB565 little-endian or indexed palette with explicit transparency; optional PNG decoded offline/on backend. Max image 128×64 initially. MQTT sends asset ID, not base64 unless diagnostic fixture. Optional full-screen bitmap mode for special artwork, not video. Fonts/icons must have documented licenses.

## Arbitration
Local clock always eligible. Default priorities: critical 100, aircraft 80, live sports 60, notifications 40, weather 20, utility 20, clock 0. Configurable. Higher priority interrupts after minimum dwell except critical immediate; expired scenes removed immediately. Aircraft minimum 8s, maximum continuous 20s before allowing another eligible scene; live sports can rotate with aircraft, clock and weather according to configured schedule. Normal idle rotation clock 20s, weather 10s, utility 10s; only valid enabled scenes. Equal priority round robin, prevent starvation via max continuous dwell. Quiet hours suppress noncritical interruptions and dim display. Use monotonic dwell timers, UTC expiry; if UTC unknown, reject time-sensitive retained scenes until sync. Stale weather can be explicitly labeled if configured. Local button/web configuration optional later. No dependence on broker for clock or manual brightness.

## Test fixtures
Test all templates with max-length strings, missing fields, zero scores, negative temperatures, unknown route, long ticker, expired scenes and invalid assets. Generate desktop reference images or framebuffer dumps for golden tests at 128×64 and 192×64 so hard-coded sizes fail; physical tests for seam, scan mapping, ghosting, flicker and brightness. Verify scrolling at variable frame rates and unchanged MQTT refresh.

## Additional templates
`now_playing.v1`: title/artist marquee, room/source, optional album art and progress. Advance progress using monotonic time only while playing; reconcile on updates, clamp to duration, stop on stale state. `show_details` is a temporary local overlay of active scene, not a new permanent rotation entry. QR: black modules on white, four-module quiet zone, integer scaling, no antialiasing, no animation, default 30 seconds, restore prior rotation policy. If no link, report unavailable. See 11-web-qr.md.

Boot template is local, logo left and diagnostic pages right; see 12-boot-provisioning.md and assets. Native framebuffer emulator should support startup faults and normal scene fixtures. Mockups are illustrative, not pixel-exact acceptance references.
