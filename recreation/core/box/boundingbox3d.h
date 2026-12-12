#pragma once

#include "common/fwd.h"
#include "common/math/vector3f.h"
#include "core/fwd.h"

#include <cstdint>

namespace nocturne::core {

class CBoundingBox3D {
public:
    common::CVector3f min;
    common::CVector3f max;

    // Grows the box to take in the point.
    void expand(const common::CVector3f &point);
    // One of the eight corners: each of the index's lowest three bits takes the max for its axis,
    // x, y and z from the lowest up, and the min when clear.
    [[nodiscard]] common::CVector3f getCorner(std::uint32_t corner_index) const;
    // Whether some of the box, in the renderer's current space, is in view of the camera it is
    // drawn for, passes its depths and is not lost in its fog. Its corners take the vertex
    // buffer's first eight entries.
    [[nodiscard]] bool isVisible(const SActorRenderOwners &owners) const;
    // How many pixels tall the box looks from its centre's depth; 99999 for a centre not in front
    // of the eye. The vertex buffer's last entry takes the centre.
    [[nodiscard]] float getBoundingBoxScreenSize(const SActorRenderOwners &owners) const;
    // Where the segment from ray_origin to ray_origin + ray_direction enters the box, as a fraction
    // of ray_direction: -1 when it misses, 0 when it starts inside. out_normal, when given, takes
    // the face it enters by, or the reversed direction normalised when it starts inside.
    [[nodiscard]] float doesRayIntersect(const common::CVector3f &ray_origin,
                                         const common::CVector3f &ray_direction,
                                         common::CVector3f *out_normal) const;
    void reset();
    // Whether the boxes overlap on every axis, touching counting.
    [[nodiscard]] bool doesBoxIntersect(const CBoundingBox3D &other) const;
    // The largest of the max corner's coordinates.
    [[nodiscard]] float getMaximumBound() const;
    // Halfway between the corners.
    [[nodiscard]] common::CVector3f getCentre() const;
    // Its six faces drawn with the renderer, in its current space.
    void render(const SActorRenderOwners &owners) const;
    // The point moved in onto the box along each axis.
    [[nodiscard]] common::CVector3f clampPoint(const common::CVector3f &point) const;
    int doesSphereIntersect(common::CVector3f *sphere_center, float radius);

    static constexpr std::uint32_t kCorners = 8;

private:
    [[nodiscard]] bool isVisibleWithCamera(const SActorRenderOwners &owners) const;
    // In the shadow pass, whether the screen rectangle around the eight corners the camera test
    // projected, a corner off the screen taken to the edges it is past, covers a map entry the
    // camera saw; any box passes outside a spotlight's pass.
    [[nodiscard]] static bool isVisibleWithShadow(const SActorRenderOwners &owners);

    static constexpr std::uint32_t kCornerMaxX = 1;
    static constexpr std::uint32_t kCornerMaxY = 2;
    static constexpr std::uint32_t kCornerMaxZ = 4;
};

} // namespace nocturne::core
