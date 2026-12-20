#pragma once

#include "glance/canvas.h"
#include "glance/geometry.h"

namespace glance {

constexpr Color kPanelNumberColor = rgb565(255, 255, 0);
constexpr Color kArrowColor = rgb565(0, 255, 255);
constexpr Color kDiagonalColor = rgb565(255, 0, 255);

// DISP-01 bring-up pattern, drawn per panel:
// - white outline: corners, and a double line at each seam (missing or shifted columns)
// - panel number as yellow squares (1 = first panel after the controller)
// - cyan arrow in the chain direction (a panel mounted upside down points the wrong way)
// - magenta diagonal: a break or step shows a row-addressing fault
// - red, green and blue ramps in both halves (each half has its own color pins)
void drawTestPattern(Canvas& canvas, const DisplayGeometry& geometry);

}  // namespace glance
