#pragma once

#include <vector>

#include "glance/canvas.h"

namespace glance {

// Canvas backed by an RGB565 buffer: used by the emulator and unit tests.
class MemoryCanvas : public Canvas {
public:
    MemoryCanvas(int width, int height)
        : width_(width), height_(height), pixels_(static_cast<size_t>(width * height), kBlack) {}

    int width() const override { return width_; }
    int height() const override { return height_; }

    void setPixel(int x, int y, Color color) override {
        if (x >= 0 && y >= 0 && x < width_ && y < height_) {
            pixels_[static_cast<size_t>(y * width_ + x)] = color;
        }
    }

    Color pixel(int x, int y) const { return pixels_[static_cast<size_t>(y * width_ + x)]; }

private:
    int width_;
    int height_;
    std::vector<Color> pixels_;
};

}  // namespace glance
