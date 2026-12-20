# Glance display firmware

ESP32-S3 firmware for the Waveshare ESP32-S3 RGB Matrix board driving chained 64×64 HUB75 panels. M1 bring-up: test pattern and serial diagnostics, no network.

## Layout
- `lib/glance_display/`: portable rendering (canvas, display geometry, test pattern). No Arduino code, so it runs in unit tests and the emulator.
- `lib/glance_png/`: PNG output for the emulator.
- `src/device/`: board entry point and the canvas that draws to the HUB75 DMA driver.
- `src/emulator/`: desktop program that renders to PNG files.
- `test/`: Unity tests, run on this computer.

## Commands
Install PlatformIO once with `uv tool install platformio==6.2.0`, then from this folder:

```
pio test -e native
pio run -e emulator
.pio/build/emulator/program /tmp
pio run -e esp32s3
pio run -e esp32s3 -t upload
pio device monitor
```

The emulator writes `test-pattern-128x64.png` and `test-pattern-192x64.png` (two and three panels).

## Before first power-up
Check the panel driver chip markings and run `esptool flash_id` (see DECISIONS.md). The `SPIRAM_DMA_BUFFER` flag assumes octal PSRAM. Brightness starts at 32/255 until current draw is measured.
