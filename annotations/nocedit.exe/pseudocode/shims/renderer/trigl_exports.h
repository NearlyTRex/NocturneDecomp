#pragma once

// =============================================================================
// TRIGL EXPORTS — what the shims ask of the renderer beside its export table
// =============================================================================
//
// The table itself is reached through builtin_dll.h.

#ifdef __cplusplus
extern "C" {
#endif

// How much deeper the depth buffer reads for something `further` behind a point
// at eye depth `eye_z`, both in the engine's 256ths of a foot, on the depth curve
// draws are using. 0 past the draw distance, where everything reads alike.
float nocturne_trigl_depth_between(float eye_z, float further);

#ifdef __cplusplus
}
#endif
