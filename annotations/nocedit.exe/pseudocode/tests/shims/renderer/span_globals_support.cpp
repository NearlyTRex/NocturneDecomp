// =============================================================================
// SPAN GLOBALS SUPPORT — the scanline's set-up, as its rasteriser leaves it
// =============================================================================
//
// The globals nocturne_span_fill_row32 reads, defined here because src/globals'
// files, which define them, pull in most of the game.

#include "nocturne.h"

_BIT_INTEGER32 g_RenderStateFlags = {};
uchar *g_CurrentTextureData = nullptr;
uint g_Hardware32BitPalette[256] = {};
int g_StartTextureU = 0;
int g_StartTextureV = 0;
int g_HardwareDeltaTextureU = 0;
int g_HardwareDeltaTextureV = 0;
_MMX_INTEGER g_TextureShift1 = {};
_MMX_INTEGER g_TextureShift2 = {};
_MMX_INTEGER g_TextureMask1 = {};
_MMX_INTEGER g_TextureMask2 = {};
