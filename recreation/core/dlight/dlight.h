#pragma once

#include "common/fwd.h"
#include "core/fwd.h"
#include "engine/fwd.h"

#include <cstddef>

namespace nocturne::core {

// The spotlights' master depths share one budget, which a camera change starts over.
void resetRestoreMemoryAllocator(SCameraTables &tables);
// Takes that many depths from the budget, and a little over, as the original's pool aligned each
// allotment; past the budget is fatal.
void getRestoreMemory(SCameraTables &tables, std::size_t pixel_count);
// Loads the headlight's and the flare sprites' textures; the fuzz is loaded as it is drawn.
void captureLightTextures(engine::CDemonRenderer &renderer, SLightGlowTextures &glow);
// A light's cone, from its place along its turn: rings of quads from the light out to the falloff,
// spreading wider the narrower the field of view, fading out as they reach it. Not drawn in the
// shadow pass.
void renderConeLightGeometry(const SActorRenderOwners &owners, const common::CVector3f &position,
                             const common::CVector3f &rotation, float fov, float falloff);

} // namespace nocturne::core
