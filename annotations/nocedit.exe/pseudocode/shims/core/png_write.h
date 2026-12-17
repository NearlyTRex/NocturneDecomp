#pragma once

// =============================================================================
// PNG WRITE — an RGB image as a PNG file, with no compression library
// =============================================================================
//
// The deflate stream is stored blocks, which every reader takes: the file is
// the size of the pixels, as a BMP would be, and needs nothing linked in.

#include <cstdio>

// Writes `width` x `height` pixels of tightly packed RGB24, top row first, to
// `out` as a PNG, and flushes it. False when the write or the flush fails.
bool nocturne_png_write(std::FILE *out, const unsigned char *rgb, int width, int height);
