#include <unity.h>

#include <vector>

#include "glance/memory_canvas.h"
#include "glance/png.h"

namespace {

uint32_t readU32(const std::vector<uint8_t>& data, size_t offset) {
    return (uint32_t{data[offset]} << 24) | (uint32_t{data[offset + 1]} << 16) |
           (uint32_t{data[offset + 2]} << 8) | uint32_t{data[offset + 3]};
}

void test_header_and_size() {
    glance::MemoryCanvas canvas(192, 64);
    const auto png = glance::encodePng(canvas);
    const uint8_t signature[] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
    TEST_ASSERT_EQUAL_UINT8_ARRAY(signature, png.data(), 8);
    TEST_ASSERT_EQUAL_UINT32(13, readU32(png, 8));
    TEST_ASSERT_EQUAL_UINT32(192, readU32(png, 16));
    TEST_ASSERT_EQUAL_UINT32(64, readU32(png, 20));
}

// IEND has no body, so its chunk bytes are fixed; this checks the CRC.
void test_iend_chunk() {
    glance::MemoryCanvas canvas(1, 1);
    const auto png = glance::encodePng(canvas);
    const uint8_t iend[] = {0, 0, 0, 0, 'I', 'E', 'N', 'D', 0xAE, 0x42, 0x60, 0x82};
    TEST_ASSERT_EQUAL_UINT8_ARRAY(iend, png.data() + png.size() - 12, 12);
}

}  // namespace

void setUp() {}
void tearDown() {}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_header_and_size);
    RUN_TEST(test_iend_chunk);
    return UNITY_END();
}
