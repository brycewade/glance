# Hardware and RF receiver
## Display
Assume Waveshare ESP32-S3 RGB Matrix board with 32 MB flash/16 MB PSRAM and two P2.5 64×64 panels, 1/32 scan, 320×160 mm combined. Verify labels, actual driver IC, connector E pin and board revision before powering. Use manufacturer GPIO mapping and compatible DMA library; enable octal PSRAM DMA only if supported by pinned library/core. Configure 64×64 panel width/height and chain length 2 (or equivalent 128×64 mapping). Connect controller to IN, first OUT to second IN. Supply each panel separately from regulated 5 V supply with common ground, appropriate wire/fusing and strain relief. Nominal 10 A supply if panels rated 4 A each; verify peak current and thermal margin. Do not feed panel current through development board or breadboard. Start low brightness. Optional smoked acrylic, ventilation, nonconductive standoffs. Verify expansion connector pinout and GPIO45/46 boot straps before attaching I2C; avoid hard pullups until boot behavior verified. BH1750 optional, manual brightness required regardless.

## Four CC1101 roles (initial allocation)
| Module | Role | Candidate band | Notes |
|---|---|---|---|
| 1 | Water meter Neptune R900 | 915 MHz | Validate channel, FSK rate and packet format against SDR |
| 2 | Ambient WS-2902 outdoor station | 915 MHz | Confirm actual RF frequency/protocol; cloud fallback |
| 3 | Gas meter SCMplus | 915 MHz | Validate modulation/rate; may share settings with module 1 only if proven |
| 4 | Discovery / spare | 433.92 MHz if matched, otherwise 915 MHz | Own wireless sensors, door/temperature sensors, TPMS experiments; electric meter only if protocol proven |

CC1101 supports 300–348, 387–464, 779–928 MHz nominal chip bands, not 978/1090 MHz ADS-B. Module matching and antenna determine usable band. A module cannot listen to multiple frequencies/modulations simultaneously; scanning misses packets. Utility meter hopping, spread spectrum, encryption or high data rates may make CC1101 unsuitable. Do not assume electric meter RF or decodability. Preserve SDR as reference and compare capture rates. Only monitor owned/authorized sensors; filter unknown IDs and avoid collecting neighbors' data.

## One ESP-WROOM-32 candidate wiring
Shared SPI SCLK=18, MISO=19, MOSI=23; each module gets unique CS and GDO0. Proposed mapping (verify actual board, avoid flash pins 6–11 and straps):
| Module | CS | GDO0 | Optional GDO2 |
|---|---:|---:|---:|
| 1 | 25 | 34 | 32 |
| 2 | 26 | 35 | 33 |
| 3 | 27 | 36 | 16 |
| 4 | 14 | 39 | 17 |
GPIO34–39 input-only, no internal pullups; suitable for driven interrupt outputs. GPIO16/17 only if exposed and unused. CS pullups to 3.3V, all CS inactive before init; check MISO tri-state with CS high. 3.3V only, common ground, local 100nF + bulk decoupling per module, regulator sized for all radios and Wi-Fi peaks. Separate antennas physically; test interference. Do not assume onboard regulator capacity. Use short SPI wires and start conservative clock.

Firmware: one task owns SPI, serializes transactions; each GDO interrupt timestamps/enqueues work only. Use packet FIFO where supported; raw pulse protocols may require RMT or dedicated capture, verify channel availability and throughput. No SPI/MQTT in ISR. Track FIFO overflow, missed interrupts, queue drops, CRC failures, heap and per-radio receive counts. Use rtl_433 ESP32 port or RadioLib as candidates, not guaranteed multi-radio support; implement radio abstraction and decoder fixtures. Test one radio then concurrent replay/real reception. If four radios cannot meet measured capture targets, split 2+2 across existing boards, same MQTT contract. Target >=95% of single-radio reference detections in controlled concurrent tests; document limitations.

## ADS-B receiver
Pi 3 + RTL-SDR + 1090 MHz antenna near window/attic; short low-loss coax, optional filtered LNA if needed. Use readsb/dump1090, consume aircraft.json or Beast stream locally; adapter publishes snapshots every 2–5 seconds. 978 UAT requires separate receiver if desired. One SDR cannot continuously monitor both. Do not move existing utility SDR until CC1101 validated; a second SDR may be necessary. Set receiver location privately for range/CPR decoding; no public feed required.

RTC backup connector and battery assumptions, physical setup button and GPIO availability require verification; see 12-boot-provisioning.md. Do not attach CR2032 until polarity and noncharging circuit confirmed.
