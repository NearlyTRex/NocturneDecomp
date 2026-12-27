#pragma once

// =============================================================================
// POLYGON FACING — which way a clipped polygon faces
// =============================================================================
//
// Support for NOCTURNE_AUTHENTIC_CLIPPED_FACING (see shim_config_authentic.h),
// which has why the shipped test drops polygons that face the viewer.

struct SRenderVertex;

#ifdef __cplusplus
extern "C" {
#endif

// The hook, in place of calculateTriangleWindingOrder on a polygon's first three
// corners. 1 when the polygon faces the viewer under g_CullingMode (1 or 2),
// going by the area all its corners enclose on the screen, 0 when it faces away
// or encloses nothing.
int nocturne_polygon_faces_viewer(const struct SRenderVertex *vertices, int count);

#ifdef __cplusplus
}
#endif
