#pragma once

#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>

#include "glance/canvas.h"

namespace glance {

// Canvas that draws straight into the HUB75 DMA frame buffer.
class Hub75Canvas : public Canvas {
public:
    explicit Hub75Canvas(MatrixPanel_I2S_DMA& matrix) : matrix_(matrix) {}

    int width() const override { return matrix_.width(); }
    int height() const override { return matrix_.height(); }

    void setPixel(int x, int y, Color color) override {
        if (x >= 0 && y >= 0 && x < width() && y < height()) {
            matrix_.drawPixel(static_cast<int16_t>(x), static_cast<int16_t>(y), color);
        }
    }

    void fill(Color color) override { matrix_.fillScreen(color); }

private:
    MatrixPanel_I2S_DMA& matrix_;
};

}  // namespace glance
