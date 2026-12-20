// M1 bring-up: drive the panels, show the test pattern and print serial
// diagnostics. No network.

#include <Arduino.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <esp_system.h>

#include "glance/geometry.h"
#include "glance/test_pattern.h"
#include "hub75_canvas.h"

namespace {

// Out of 255. Kept low until current draw is measured (docs/03-hardware-rf.md).
constexpr uint8_t kStartupBrightness = 32;
constexpr uint32_t kStatsIntervalMs = 10000;

MatrixPanel_I2S_DMA* matrix = nullptr;
uint32_t last_stats_ms = 0;

void printStats() {
    Serial.printf("stats uptime_ms=%lu heap_free=%lu heap_min=%lu psram_free=%lu refresh_hz=%d\n",
                  static_cast<unsigned long>(millis()),
                  static_cast<unsigned long>(ESP.getFreeHeap()),
                  static_cast<unsigned long>(ESP.getMinFreeHeap()),
                  static_cast<unsigned long>(ESP.getFreePsram()),
                  matrix ? matrix->calculated_refresh_rate : 0);
}

}  // namespace

void setup() {
    Serial.begin(115200);

    // Defaults until the geometry setting is stored in NVS (set over USB).
    const glance::DisplayGeometry geometry;

    Serial.printf("glance-display %s reset_reason=%d\n", GLANCE_FIRMWARE_VERSION,
                  static_cast<int>(esp_reset_reason()));
    Serial.printf("flash_bytes=%lu psram_bytes=%lu\n",
                  static_cast<unsigned long>(ESP.getFlashChipSize()),
                  static_cast<unsigned long>(ESP.getPsramSize()));
    Serial.printf("geometry panel=%ux%u chain=%u display=%dx%d\n", geometry.panel_width,
                  geometry.panel_height, geometry.chain_length, geometry.width(), geometry.height());

    // Pins come from the board variant (pins_arduino.h), which matches Waveshare's docs.
    const HUB75_I2S_CFG::i2s_pins pins = {
        WS_HUB75_R1_PIN, WS_HUB75_G1_PIN, WS_HUB75_B1_PIN, WS_HUB75_R2_PIN, WS_HUB75_G2_PIN,
        WS_HUB75_B2_PIN, WS_HUB75_A_PIN,  WS_HUB75_B_PIN,  WS_HUB75_C_PIN,  WS_HUB75_D_PIN,
        WS_HUB75_E_PIN,  WS_HUB75_LAT_PIN, WS_HUB75_OE_PIN, WS_HUB75_CLK_PIN};
    const HUB75_I2S_CFG config(geometry.panel_width, geometry.panel_height, geometry.chain_length,
                               pins);

    matrix = new MatrixPanel_I2S_DMA(config);
    if (!matrix->begin()) {
        Serial.println("error display_init_failed (frame buffer allocation or bad config)");
        delete matrix;
        matrix = nullptr;
        return;
    }
    matrix->setBrightness8(kStartupBrightness);

    glance::Hub75Canvas canvas(*matrix);
    glance::drawTestPattern(canvas, geometry);
    printStats();
}

void loop() {
    const uint32_t now = millis();
    if (now - last_stats_ms >= kStatsIntervalMs) {
        last_stats_ms = now;
        printStats();
    }
    delay(10);
}
