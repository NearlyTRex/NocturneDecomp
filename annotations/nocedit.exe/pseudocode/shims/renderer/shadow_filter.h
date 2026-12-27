#pragma once

// =============================================================================
// SHADOW FILTER — soft shadow edges, and no stripes on sloping ground
// =============================================================================
//
// Gated by NOCTURNE_AUTHENTIC_SHADOW_FILTER, which says what the game did. A
// light's shadow map is 256 texels across, and a pixel was lit or not by one of
// them, half a unit of tolerance either way. Here a pixel is lit by the share of
// the texels round it that reach it, and each is compared with the depth the
// pixel's own surface has there, so a surface the light grazes no longer shades
// itself.
//
// Projected points are as CDemonCamera::worldToScreenWithFrustumCull leaves
// them: texels in 16.16, depth in 1/256ths. Normals are the backdrop's, which
// point into the surface.

struct CDemonCamera;
struct CDemonLight;
struct CVector3f;
struct CVector3i;

#ifdef __cplusplus
extern "C" {
#endif

// The hooks. The first two stand in for the whole of the CDemonCamera function
// that calls them.

// renderLightCoronas: the light's beam over what it reaches.
void nocturne_shadow_render_beam(const struct CDemonCamera *camera, struct CDemonLight *light);

// addLightmapToCorona: a set light over the pixels precomputeLight found in it.
void nocturne_shadow_add_set_light(const struct CDemonCamera *camera,
                                   const struct CDemonLight *light);

// At the end of precomputeLight, takes each surface's slope off the depth just
// stored for it, for nocturne_shadow_add_set_light to compare.
void nocturne_shadow_allow_for_slopes(const struct CDemonCamera *camera, struct CDemonLight *light);

// What they are made of.

// The share of a beam reaching `point`, 0 to 256. A texel at `max_depth` or
// past it has nothing drawn in it, and is dark. With `normal`, which may be
// null, the light also fades out where it only just grazes the surface.
int nocturne_shadow_beam_share(const struct CDemonLight *light, const struct CVector3i *point,
                               const struct CVector3f *normal, int max_depth);

// How far, in depth, a surface may slope away within the texels a set light's
// pixel is compared with: what to allow for besides the game's own tolerance.
int nocturne_shadow_slope(const struct CDemonLight *light, const struct CVector3i *point,
                          const struct CVector3f *normal);

// `level` dimmed to the share of the texels round `texel`, one of the light's
// shadow map, that a set light's pixel at `depth` is no further than.
int nocturne_shadow_set_light(const struct CDemonLight *light, const unsigned short *texel,
                              unsigned int depth, int level);

#ifdef __cplusplus
}
#endif
