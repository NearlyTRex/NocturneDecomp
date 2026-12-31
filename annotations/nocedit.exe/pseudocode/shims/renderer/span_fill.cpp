// =============================================================================
// SPAN FILL — implementation
// =============================================================================
//
// See span_fill.h. The vector types are the compiler's own, which every lane's
// clang turns into the processor's.

#include "renderer/span_fill.h"

#include "nocturne.h"

#include <cstring>

namespace {

// A pixel's four bytes, and the same four widened.
typedef unsigned char Bytes __attribute__((vector_size(4)));
typedef short Shorts __attribute__((vector_size(8)));
typedef int Ints __attribute__((vector_size(16)));

// PMULHW as the original scales it: a byte up by 4 bits and its light down by
// 3, which full light leaves within a byte.
const int kByteScale = 4;
const int kLightScale = 3;
const int kProductScale = 16;

Shorts at_least_zero(Shorts light) {
    return light & (light > 0);
}

unsigned lit(unsigned colour, Shorts light) {
    Bytes bytes;
    std::memcpy(&bytes, &colour, sizeof(bytes));
    const Ints scaled = __builtin_convertvector(bytes, Ints) << kByteScale;
    const Shorts by = at_least_zero(light) >> kLightScale;
    bytes = __builtin_convertvector((scaled * __builtin_convertvector(by, Ints)) >> kProductScale,
                                    Bytes);
    std::memcpy(&colour, &bytes, sizeof(colour));
    return colour;
}

} // namespace

extern "C" void nocturne_span_fill32(const struct NocturneSpan32 *span) {
    const NocturneSpan32 s = *span;
    Shorts light;
    Shorts light_step;
    std::memcpy(&light, &s.light, sizeof(light));
    std::memcpy(&light_step, &s.light_step, sizeof(light_step));
    unsigned u = s.u;
    unsigned v = s.v;
    for (int i = 0; i < s.count; i++) {
        const unsigned texel = ((u >> s.u_shift) & s.u_mask) + ((v >> s.v_shift) & s.v_mask);
        s.pixels[i] = lit(s.palette[s.texels[texel]], light);
        u += s.u_step;
        v += s.v_step;
        light = at_least_zero(light + light_step);
    }
}

extern "C" int nocturne_span_fill_row32(unsigned *pixels, int count, unsigned long long light,
                                        unsigned long long light_step) {
    const unsigned kDecides =
        RENDER_TEX_ENABLE | RENDER_DEPTH_TEST | RENDER_DEPTH_WRITE | RENDER_SOLID_ALPHA_BLEND;
    if ((g_RenderStateFlags.dword & kDecides) != RENDER_TEX_ENABLE)
        return 0;
    NocturneSpan32 span;
    span.pixels = pixels;
    span.count = count;
    span.texels = g_CurrentTextureData;
    span.palette = g_Hardware32BitPalette;
    span.u = (unsigned)g_StartTextureU;
    span.v = (unsigned)g_StartTextureV;
    span.u_step = (unsigned)g_HardwareDeltaTextureU;
    span.v_step = (unsigned)g_HardwareDeltaTextureV;
    span.u_shift = g_TextureShift1.u32[0];
    span.v_shift = g_TextureShift2.u32[0];
    span.u_mask = g_TextureMask1.u32[0];
    span.v_mask = g_TextureMask2.u32[0];
    span.light = light;
    span.light_step = light_step;
    nocturne_span_fill32(&span);
    return 1;
}
