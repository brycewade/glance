#include "glance/test_pattern.h"

#include <algorithm>

namespace glance {
namespace {

constexpr int kMargin = 3;
constexpr int kSquare = 3;
constexpr int kSquareStep = kSquare + 2;
constexpr int kArrowY = 10;
constexpr int kArrowHead = 3;

void drawRamps(Canvas& canvas, int x0, int panel_width, int y0, int band) {
    const int span = panel_width - 3;
    for (int x = 1; x < panel_width - 1; ++x) {
        const auto level = static_cast<uint8_t>((x - 1) * 255 / span);
        canvas.fillRect(x0 + x, y0, 1, band, rgb565(level, 0, 0));
        canvas.fillRect(x0 + x, y0 + band, 1, band, rgb565(0, level, 0));
        canvas.fillRect(x0 + x, y0 + 2 * band, 1, band, rgb565(0, 0, level));
    }
}

}  // namespace

void drawTestPattern(Canvas& canvas, const DisplayGeometry& geometry) {
    const int pw = geometry.panel_width;
    const int ph = geometry.panel_height;
    const int band = std::max(1, ph / 16);

    canvas.fill(kBlack);
    for (int panel = 0; panel < geometry.chain_length; ++panel) {
        const int x0 = panel * pw;

        drawRamps(canvas, x0, pw, ph / 4, band);
        drawRamps(canvas, x0, pw, ph / 2 + ph / 4, band);

        for (int i = 1; i < std::min(pw, ph) - 1; ++i) {
            canvas.setPixel(x0 + i, i, kDiagonalColor);
        }

        for (int n = 0; n <= panel; ++n) {
            const int x = kMargin + n * kSquareStep;
            if (x + kSquare > pw - 1) {
                break;
            }
            canvas.fillRect(x0 + x, kMargin, kSquare, kSquare, kPanelNumberColor);
        }

        const int tip = x0 + pw - 1 - kMargin;
        canvas.fillRect(x0 + kMargin, kArrowY, tip - (x0 + kMargin), 1, kArrowColor);
        for (int k = 0; k <= kArrowHead; ++k) {
            canvas.fillRect(tip - k, kArrowY - k, 1, 2 * k + 1, kArrowColor);
        }

        canvas.strokeRect(x0, 0, pw, ph, kWhite);
    }
}

}  // namespace glance
