# Home information display — project specification
Status: proposed baseline, December 2026. Requirements are normative where MUST is used; SHOULD indicates a default that can be revised. Examples are synthetic, not live data.

## Goal
A 128×64 RGB LED dashboard that normally shows a clock, rotates through weather and other information, and interrupts for relevant aircraft, sports and user-defined events. The system is local-first, extensible and independent of any single external data provider.

## Scope and order
1. Display hardware and rendering; 2. clock; 3. weather; 4. sports; 5. Alexa controls; 6. now playing; 7. aircraft; 8. RF and utility telemetry; 9. RSS, price watches and other events; 10. web dashboard; 11. QR deep links. The first four milestones must not depend on SDR or CC1101 reception.

## Reading order
- [Architecture](docs/01-architecture.md)
- [Requirements and milestones](docs/02-requirements.md)
- [Hardware and RF](docs/03-hardware-rf.md)
- [MQTT contracts](docs/04-mqtt.md)
- [Display rendering](docs/05-display.md)
- [Data sources and events](docs/06-integrations.md)
- [Deployment and tests](docs/07-deployment.md)
- [Charts](docs/08-charts.md)
- [Time-series storage](docs/09-data-storage.md)
- [Voice and media](docs/10-voice-media.md)
- [Web dashboard and QR](docs/11-web-qr.md)
- [Decisions and open questions](DECISIONS.md)

## Existing equipment and assumptions
Waveshare ESP32-S3 RGB Matrix controller and two P2.5 64×64 HUB75 panels are the assumed ordered configuration; verify actual parts. Existing ESP-WROOM-32 development boards, four CC1101 modules, RTL-SDR R820T-class receiver, Raspberry Pi 3 and Pi 5, Ambient Weather WS-2902, Neptune R900 water and SCMplus gas meter observations, Corridor Energy Cooperative electric service and Sense integration are in scope. Actual RF module matching networks, frequencies and board revisions are unverified. Use the Pi 5 for backend/broker initially and Pi 3 for ADS-B; these roles may be combined if measured resources allow.

Existing backend infrastructure: Docker-hosted InfluxDB 1.8, confirmed by owner. Charts are first-class display content; M1 includes synthetic chart fixtures, without changing milestone order.

## Glance v4
Project name: Glance — Your world, at a glance. See [startup and provisioning](docs/12-boot-provisioning.md) and [assets](assets/README.md). Independent backend and emulator work may begin before hardware arrives.
