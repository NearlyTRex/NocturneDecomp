#pragma once

#include "common/math/vector3f.h"
#include "core/fwd.h"

namespace nocturne::core {

// A cylinder swept across the floor plan, and the nearest thing found in its way. Its foot's
// middle moves by the sweep; it stands from its bottom to its top.
struct SIntersectXZCylinder {
    // How far along the sweep a cylinder that has met nothing has met it.
    static constexpr float kNothingMet = 1.01F;

    float center_x = 0.0F;
    float center_z = 0.0F;
    float dir_x = 0.0F;
    float dir_z = 0.0F;
    float radius = 0.0F;
    float bottom_y = 0.0F;
    float top_y = 0.0F;
    // The sweep's way, of length 1; none when it doesn't move.
    float normal_x = 0.0F;
    float normal_z = 0.0F;
    // The reach along the sweep, as distances along it times its length, a triangle must come
    // into for the cylinder to meet it.
    float sweep_slab_near = 0.0F;
    float sweep_slab_far = 0.0F;
    // How far along the sweep, 0 to 1, the nearest thing is met; past 1 while none is.
    float closest_t = kNothingMet;
    // The way the nearest thing pushes the cylinder back, of no set length.
    common::CVector3f push_normal;
    // The edge being tested, across the floor plan.
    float edge_x1 = 0.0F;
    float edge_z1 = 0.0F;
    float edge_x2 = 0.0F;
    float edge_z2 = 0.0F;
    // Where the edge is met, how far along the edge, 0 to 1, and how far along the sweep.
    float intersect_x = 0.0F;
    float intersect_z = 0.0F;
    float param_clamped = 0.0F;
    float param_t = 0.0F;
};

// The cylinder from the start, swept by the direction, having met nothing.
[[nodiscard]] SIntersectXZCylinder initIntersectionCylinder(float start_x, float start_z,
                                                            float dir_x, float dir_z, float radius,
                                                            float bottom_y, float top_y);

} // namespace nocturne::core
