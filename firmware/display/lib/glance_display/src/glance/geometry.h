#pragma once

#include <cstdint>

namespace glance {

// Panels chained left to right from the controller. HUB75 is one-way, so this
// can't be detected and must come from configuration (docs/05-display.md).
struct DisplayGeometry {
    uint16_t panel_width = 64;
    uint16_t panel_height = 64;
    uint8_t chain_length = 2;

    int width() const { return panel_width * chain_length; }
    int height() const { return panel_height; }
};

}  // namespace glance
