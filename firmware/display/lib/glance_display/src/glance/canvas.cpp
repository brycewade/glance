#include "glance/canvas.h"

#include <algorithm>

namespace glance {

void Canvas::fill(Color color) {
    fillRect(0, 0, width(), height(), color);
}

void Canvas::fillRect(int x, int y, int w, int h, Color color) {
    const int x0 = std::max(x, 0);
    const int y0 = std::max(y, 0);
    const int x1 = std::min(x + w, width());
    const int y1 = std::min(y + h, height());
    for (int py = y0; py < y1; ++py) {
        for (int px = x0; px < x1; ++px) {
            setPixel(px, py, color);
        }
    }
}

void Canvas::strokeRect(int x, int y, int w, int h, Color color) {
    if (w <= 0 || h <= 0) {
        return;
    }
    fillRect(x, y, w, 1, color);
    fillRect(x, y + h - 1, w, 1, color);
    fillRect(x, y, 1, h, color);
    fillRect(x + w - 1, y, 1, h, color);
}

}  // namespace glance
