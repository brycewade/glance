#pragma once

#include <cstdint>

namespace glance {

using Color = uint16_t;  // RGB565, the HUB75 driver's native pixel format

constexpr Color rgb565(uint8_t r, uint8_t g, uint8_t b) {
    return static_cast<Color>(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

constexpr Color kBlack = rgb565(0, 0, 0);
constexpr Color kWhite = rgb565(255, 255, 255);

// Drawing surface shared by the panel driver and the desktop emulator, so
// templates render the same way on both. Templates must size themselves from
// width() and height(), never from literal pixel counts.
class Canvas {
public:
    virtual ~Canvas() = default;

    virtual int width() const = 0;
    virtual int height() const = 0;

    // Pixels outside the canvas are ignored.
    virtual void setPixel(int x, int y, Color color) = 0;

    virtual void fill(Color color);
    void fillRect(int x, int y, int w, int h, Color color);
    void strokeRect(int x, int y, int w, int h, Color color);
};

}  // namespace glance
