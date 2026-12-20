// Desktop emulator: renders the bring-up test pattern at the default size and
// with a third panel, so layouts are checked at more than one display size.
// Usage: program <output-dir>

#include <cstdio>
#include <fstream>
#include <string>

#include "glance/geometry.h"
#include "glance/memory_canvas.h"
#include "glance/png.h"
#include "glance/test_pattern.h"

int main(int argc, char** argv) {
    if (argc != 2) {
        std::fprintf(stderr, "usage: %s <output-dir>\n", argv[0]);
        return 2;
    }
    const std::string out_dir = argv[1];

    for (uint8_t chain : {2, 3}) {
        glance::DisplayGeometry geometry;
        geometry.chain_length = chain;
        glance::MemoryCanvas canvas(geometry.width(), geometry.height());
        glance::drawTestPattern(canvas, geometry);

        const std::string path = out_dir + "/test-pattern-" + std::to_string(geometry.width()) +
                                 "x" + std::to_string(geometry.height()) + ".png";
        const auto png = glance::encodePng(canvas);
        std::ofstream file(path, std::ios::binary);
        file.write(reinterpret_cast<const char*>(png.data()), static_cast<std::streamsize>(png.size()));
        if (!file) {
            std::fprintf(stderr, "failed to write %s\n", path.c_str());
            return 1;
        }
        std::printf("wrote %s\n", path.c_str());
    }
    return 0;
}
