#pragma once

#include "common/fwd.h"
#include "common/math/vector3i.h"
#include "core/fwd.h"
#include "platform/fwd.h"

namespace nocturne::core {

// The part of its texture a billboard shows, its edges in 8.24; most show all but its border.
struct SBillboardTexture {
    static constexpr int kNearEdge = 0x80000;
    static constexpr int kFarEdge = 0xf80000;

    int left = kNearEdge;
    int right = kFarEdge;
    int top = kNearEdge;
    int bottom = kFarEdge;
};

// How the scene camera sees billboards: the turn, 65536 to a full one, that faces it without
// leaning with it, and the normal toward it, in 16.16.
struct SBillboardView {
    common::CVector3i angles;
    common::CVector3i normal;
};

[[nodiscard]] SBillboardView getBillboardView(const SActorRenderOwners &owners);
// The camera or light the scene is drawn for; fatal outside a scene.
[[nodiscard]] CDemonCamera &getSceneCamera(const SActorRenderOwners &owners);
// Whether the point in the world is on the screen, whatever is in front of it. The vertex buffer's
// first entry takes it.
[[nodiscard]] bool isPointOnScreen(const SActorRenderOwners &owners,
                                   const common::CVector3f &position);
// Whether it is with nothing in front of it, likewise.
[[nodiscard]] bool isPointVisible(const SActorRenderOwners &owners,
                                  const common::CVector3f &position);
// What of a light shows through the fog at the point, 0xffff all of it, the fog's colour set for
// what is drawn there.
[[nodiscard]] int getShareThroughFog(const SActorRenderOwners &owners,
                                     const common::CVector3f &position);
// The vertex buffer's first four entries as a square in the renderer's current space, reaching
// this far from its centre each way.
void placeBillboard(const SActorRenderOwners &owners, float reach,
                    const SBillboardTexture &texture = {});
// As it does, lying flat, the bottom of its texture along the least z.
void placeGroundSquare(const SActorRenderOwners &owners, float reach);
// The square placed in one colour, unlit.
void colorBillboard(const SActorRenderOwners &owners, const CColor3i &color);
// The square placed, facing along the normal in its own space, or whichever way for one of zeros.
[[nodiscard]] platform::SMRGLHeaderPrimitive
getBillboardPrimitive(const common::CVector3i &normal = {});

} // namespace nocturne::core
