#pragma once

#include <cstdint>
#include <vector>

#include "glance/memory_canvas.h"

namespace glance {

// Encodes the canvas as an 8-bit RGB PNG using uncompressed deflate blocks.
// Files are a few times larger than a compressed PNG, which doesn't matter
// at panel resolutions, and it needs no zlib or third-party code.
std::vector<uint8_t> encodePng(const MemoryCanvas& canvas);

}  // namespace glance
