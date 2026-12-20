#include <unity.h>

#include "glance/geometry.h"
#include "glance/memory_canvas.h"
#include "glance/test_pattern.h"

using glance::DisplayGeometry;
using glance::MemoryCanvas;

namespace {

DisplayGeometry withChain(uint8_t chain) {
    DisplayGeometry geometry;
    geometry.chain_length = chain;
    return geometry;
}

MemoryCanvas render(const DisplayGeometry& geometry) {
    MemoryCanvas canvas(geometry.width(), geometry.height());
    glance::drawTestPattern(canvas, geometry);
    return canvas;
}

int countRuns(const MemoryCanvas& canvas, int x0, int x1, int y, glance::Color color) {
    int runs = 0;
    bool inside = false;
    for (int x = x0; x < x1; ++x) {
        const bool match = canvas.pixel(x, y) == color;
        if (match && !inside) {
            ++runs;
        }
        inside = match;
    }
    return runs;
}

void checkPattern(uint8_t chain) {
    const DisplayGeometry geometry = withChain(chain);
    const MemoryCanvas canvas = render(geometry);
    const int w = canvas.width();
    const int h = canvas.height();
    const int pw = geometry.panel_width;
    const int ph = geometry.panel_height;

    TEST_ASSERT_EQUAL(64 * chain, w);
    TEST_ASSERT_EQUAL(64, h);

    TEST_ASSERT_EQUAL_HEX16(glance::kWhite, canvas.pixel(0, 0));
    TEST_ASSERT_EQUAL_HEX16(glance::kWhite, canvas.pixel(w - 1, 0));
    TEST_ASSERT_EQUAL_HEX16(glance::kWhite, canvas.pixel(0, h - 1));
    TEST_ASSERT_EQUAL_HEX16(glance::kWhite, canvas.pixel(w - 1, h - 1));

    for (int panel = 0; panel < chain; ++panel) {
        const int x0 = panel * pw;
        TEST_ASSERT_EQUAL_HEX16(glance::kWhite, canvas.pixel(x0, ph / 2));
        TEST_ASSERT_EQUAL_HEX16(glance::kWhite, canvas.pixel(x0 + pw - 1, ph / 2));

        TEST_ASSERT_EQUAL(panel + 1, countRuns(canvas, x0, x0 + pw, 4, glance::kPanelNumberColor));

        TEST_ASSERT_EQUAL_HEX16(glance::kArrowColor, canvas.pixel(x0 + pw - 4, 10));
        TEST_ASSERT_EQUAL_HEX16(glance::kArrowColor, canvas.pixel(x0 + pw - 7, 7));

        TEST_ASSERT_EQUAL_HEX16(glance::kDiagonalColor, canvas.pixel(x0 + 40, 40));

        for (int top : {ph / 4, ph / 2 + ph / 4}) {
            TEST_ASSERT_EQUAL_HEX16(glance::kBlack, canvas.pixel(x0 + 1, top));
            TEST_ASSERT_EQUAL_HEX16(glance::rgb565(255, 0, 0), canvas.pixel(x0 + pw - 2, top));
            TEST_ASSERT_EQUAL_HEX16(glance::rgb565(0, 255, 0), canvas.pixel(x0 + pw - 2, top + 4));
            TEST_ASSERT_EQUAL_HEX16(glance::rgb565(0, 0, 255), canvas.pixel(x0 + pw - 2, top + 8));
        }
    }
}

void test_pattern_two_panels() { checkPattern(2); }

void test_pattern_three_panels() { checkPattern(3); }

void test_fill_rect_clips_to_canvas() {
    MemoryCanvas canvas(4, 3);
    canvas.fillRect(-2, -2, 4, 4, glance::kWhite);
    TEST_ASSERT_EQUAL_HEX16(glance::kWhite, canvas.pixel(0, 0));
    TEST_ASSERT_EQUAL_HEX16(glance::kWhite, canvas.pixel(1, 1));
    TEST_ASSERT_EQUAL_HEX16(glance::kBlack, canvas.pixel(2, 1));
    TEST_ASSERT_EQUAL_HEX16(glance::kBlack, canvas.pixel(1, 2));
    canvas.setPixel(4, 0, glance::kWhite);
    canvas.setPixel(0, -1, glance::kWhite);
}

void test_rgb565_packing() {
    TEST_ASSERT_EQUAL_HEX16(0xF800, glance::rgb565(255, 0, 0));
    TEST_ASSERT_EQUAL_HEX16(0x07E0, glance::rgb565(0, 255, 0));
    TEST_ASSERT_EQUAL_HEX16(0x001F, glance::rgb565(0, 0, 255));
}

}  // namespace

void setUp() {}
void tearDown() {}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_pattern_two_panels);
    RUN_TEST(test_pattern_three_panels);
    RUN_TEST(test_fill_rect_clips_to_canvas);
    RUN_TEST(test_rgb565_packing);
    return UNITY_END();
}
