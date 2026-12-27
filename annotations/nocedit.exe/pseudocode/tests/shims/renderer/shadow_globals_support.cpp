// =============================================================================
// SHADOW GLOBALS SUPPORT — implementation
// =============================================================================
//
// The globals as src/globals defines them, whose files pull in most of the game.
// A world position here is already the point the light sees, so a test says where
// a pixel falls in the light by writing it there.

#include "shadow_globals_support.h"

#include "net/rng.h"

#include <algorithm>
#include <cstring>

CDemonRenderer *g_CDemonRendererPtr2 = nullptr;
int g_DitherPatternTable[256] = {};
int g_CoronaLeftExtent[240] = {};
int g_CoronaRightExtent[240] = {};
int g_CoronaDepthBuffer[240][320] = {};
char g_CoronaBlurOutputBuffer[241][320] = {};
CVector3f g_PrecomputedSurfaceNormals[241][320] = {};
CVector3i g_PrecomputedWorldPositions[77120] = {};
CVector3i g_TempWorldPositions[241][320] = {};
uint *g_ZBufferScanlineArray[GAME_SCREEN_MAX_HEIGHT] = {};
_BIT_INTEGER32 g_CameraDownscaleIterations = {};
int g_BackdropSaveActive = 0;

namespace shadow_support {

int alpha_mask = 0;
int beam_row = 0;
int beam_left = 0;
int beam_right = 0;
int beam_depth = 0;
int beams_drawn = 0;

void reset() {
    alpha_mask = 0;
    beam_row = 0;
    beam_left = 0;
    beam_right = 0;
    beam_depth = 0;
    beams_drawn = 0;
    g_BackdropSaveActive = 0;
    memset(&g_CameraDownscaleIterations, 0, sizeof(g_CameraDownscaleIterations));
    memset(g_DitherPatternTable, 0, sizeof(g_DitherPatternTable));
    memset(g_CoronaBlurOutputBuffer, 0, sizeof(g_CoronaBlurOutputBuffer));
    memset(g_CoronaDepthBuffer, 0, sizeof(g_CoronaDepthBuffer));
    std::fill_n(&g_PrecomputedSurfaceNormals[0][0], 241 * 320, CVector3f{0.0f, 0.0f, 0.0f});
    std::fill_n(&g_TempWorldPositions[0][0], 241 * 320, CVector3i{0, 0, 0});
    std::fill_n(g_PrecomputedWorldPositions, 77120, CVector3i{0, 0, 0});
}

} // namespace shadow_support

int __cdecl engine_drender_cpp_CDemonRenderer_getAlphaMask_FUN_0048ce00(CDemonRenderer *) {
    return shadow_support::alpha_mask;
}

void __cdecl core_dlight_cpp_CDemonLight_renderCoronaGeometry_FUN_004736c0(CDemonLight *) {
    using namespace shadow_support;
    beams_drawn++;
    g_CoronaLeftExtent[beam_row] = beam_left;
    g_CoronaRightExtent[beam_row] = beam_right;
    std::fill_n(&g_CoronaDepthBuffer[beam_row][0], 320, beam_depth);
}

CVector3i *__stack2_esi core_dcamera_cpp_CDemonCamera_worldToScreenWithFrustumCull_FUN_0044d7d0(
    CDemonCamera *, CVector3i *input_ptr, CVector3i *output_ptr) {
    *output_ptr = *input_ptr;
    return output_ptr;
}

extern "C" unsigned int nocturne_rng_fx(void) {
    return 0x1234;
}
