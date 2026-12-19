# Architecture
```mermaid
flowchart TD
  subgraph RF[Passive RF collection]
    C1[CC1101 utility] --> W[ESP-WROOM-32 RF node]
    C2[CC1101 weather] --> W
    C3[CC1101 secondary utility/channel] --> W
    C4[CC1101 discovery/other sensors] --> W
    A[1090 MHz antenna] --> S[RTL-SDR]
    S --> P3[Pi 3: readsb + MQTT adapter]
  end
  subgraph PI[Pi 5: local services]
    M[(Mosquitto MQTT)]
    B[Python ingestion and provider adapters]
    DB[(SQLite operational state)]
    TS[(Existing InfluxDB 1.8)]
    C[Chart composer]
    B --> TS
    TS --> C
    C --> E
    E[Event rules and display composer]
    B <--> DB
    B --> E
    M --> B
    E --> M
  end
  W --> M
  P3 --> M
  AP[Weather / sports / flight enrichment / utility / Sense / RSS / prices] --> B
  M --> D[ESP32-S3 display firmware]
  D --> M
  D --> H[128x64 HUB75 DMA]
  L[Optional ambient light sensor] --> D
  N[NTP / RTC] --> D
```
The backend owns source-specific parsing, normalization, deduplication, units, geofencing, event generation and presentation intent. Display owns final layout, fonts, scroll timing, brightness and local fallback. Broker is transport, not database. SQLite holds last-good values, event deduplication, provider cache and operational state only; InfluxDB owns time-series history. RF nodes publish observations only; never select display modes. Display must not query third-party services. A second display subscribes to its own desired-state topic and shared broadcast topics if configured.

## Data flow
```mermaid
sequenceDiagram
 participant S as Source adapter
 participant B as MQTT broker
 participant P as Python rules/composer
 participant D as Display
 S->>B: raw observation (or internal adapter result)
 B->>P: observation
 P->>P: validate, normalize, dedupe, evaluate rules
 P->>B: retained normalized state + desired scene
 B->>D: desired scene with expiry
 D->>D: validate, arbitrate, render locally
 D->>B: reported state
```
Separate source acquisition schedules from display refresh. Render continuously with DMA, update content only when needed. Reconnect with exponential backoff and jitter; no busy loops. Local time is maintained independently of MQTT. No cloud dependency for basic display or local RF.

## Optional control and detail plane
```mermaid
flowchart LR
 Echo --> Skill[Alexa custom skill / Lambda]
 Skill --> Cloud[AWS IoT Core]
 Cloud <--> Relay[Pi outbound mTLS relay]
 Relay <--> Control[Local command handler]
 Control <--> MQTT[LAN MQTT]
 MQTT <--> Display[LED display]
 Sonos --> Media[Media adapters]
 EchoMeta[Optional Echo metadata adapter] --> Media
 Media --> Composer[Scene composer]
 Composer --> MQTT
 Browser <--> Web[FastAPI LAN dashboard]
 Web --> Control
 Web --> Store[(InfluxDB / cached state)]
 Composer --> Store
 Display -. QR short link .-> Browser
```
Cloud relay is optional and never carries raw private telemetry. Web reads shared backend state, not framebuffer pixels.

## Startup/control path
```mermaid
flowchart LR
  Phone -->|optional authenticated BLE| ESP32
  Serial --> ESP32
  RTC --> ESP32
  ESP32 -->|Wi-Fi DHCP DNS NTP| LAN
  ESP32 -->|validated TLS MQTT| Broker
  ESP32 -->|local boot diagnostics| Panel
  Emulator -->|fixture scenes| Renderer
```
BLE is disabled during normal operation; RTC and local diagnostics do not depend on the backend.
