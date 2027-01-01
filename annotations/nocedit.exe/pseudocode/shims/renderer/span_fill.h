#pragma once

// =============================================================================
// SPAN FILL — the software rasteriser's plainest row, drawn fast
// =============================================================================
//
// renderMMXPerspectiveScanline32's keep spells its MMX out a channel at a time.
// A row that is textured and lit but opaque, with no depth to test or write,
// needs little of that, and the front end's moon is made of them, up to the
// whole screen at the picked resolution. The pixels are the keep's own, so no
// toggle gates it.

#ifdef __cplusplus
extern "C" {
#endif

struct NocturneSpan32 {
    unsigned *pixels;
    int count;
    // An 8-bit texture and its 256 colours. The texel at (u, v) is the masked,
    // shifted u plus the masked, shifted v.
    const unsigned char *texels;
    const unsigned *palette;
    unsigned u;
    unsigned v;
    unsigned u_step;
    unsigned v_step;
    unsigned u_shift;
    unsigned v_shift;
    unsigned u_mask;
    unsigned v_mask;
    // The light on each of a pixel's four bytes, 16 signed bits apiece with
    // 0x8000 just past full, and its step a pixel. Once stepped it is held at
    // zero or above.
    unsigned long long light;
    unsigned long long light_step;
};

void nocturne_span_fill32(const struct NocturneSpan32 *span);

// The row renderMMXPerspectiveScanline32 has set up in the engine's globals,
// `count` pixels lit by `light` and `light_step`. Returns 0, and draws nothing,
// for a row that is more than textured, lit and opaque.
int nocturne_span_fill_row32(unsigned *pixels, int count, unsigned long long light,
                             unsigned long long light_step);

#ifdef __cplusplus
}
#endif
