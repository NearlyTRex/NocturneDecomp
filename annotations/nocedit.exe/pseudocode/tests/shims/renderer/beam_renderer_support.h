#pragma once

// =============================================================================
// BEAM RENDERER SUPPORT — the renderer under the flashlight's beam
// =============================================================================

#include "nocturne.h"

#include <array>
#include <vector>

namespace beam_support {

// A picture drawn: where it was centred, the layer the renderer had been told it
// is of and how far short of the scenery it fades, the blend mode, and its
// corners, each placed where it was before the projection.
struct Drawn {
    CVector3f centre;
    int layer;
    float reach;
    int blend_mode;
    std::array<SRenderVertex, 4> corners;
};

extern std::vector<Drawn> drawn;

// Where the camera is, and whether there is a GL renderer.
extern CVector3f camera;
extern int renderer_ready;

// What was last set, and the transforms not yet taken off.
extern int layer;
extern float reach;
extern int blend_mode;
extern int transforms;
extern const SMRGLTextureBasic *texture;

// Hardware rendering with the high halo setting and no fog, nothing drawn.
void reset();

} // namespace beam_support
