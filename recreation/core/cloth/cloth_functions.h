#pragma once

#include "common/math/vector3f.h"
#include "core/fwd.h"
#include "platform/fwd.h"

#include <array>
#include <optional>
#include <span>
#include <vector>

namespace nocturne::core {

struct SClothBone;
struct SLodMesh;
struct SVert;

// A rough reciprocal square root: the float's bits halved and taken from a magic number, with no
// refining step, so it is exact only at powers of four.
[[nodiscard]] float fastInvSqrt(float dist_sq);

// Where a point inside the bone, given in the bone's own frame (across it, up it, along it), is
// pushed out to: onto the bone's surface, straight out from its axis. A point on the axis goes
// across. Nothing for a point on or outside it, or past its ends.
[[nodiscard]] std::optional<common::CVector3f> pushOutOfBone(const SClothBone &bone,
                                                             const common::CVector3f &local);

// The body vertex where the pose's bones take it.
[[nodiscard]] common::CVector3f skinVertex(const SVert &vertex, const SPose &pose);

// The bone a body vertex mostly follows.
[[nodiscard]] int mainBone(const SVert &vertex);

// A triangle of the body the cloth is kept off: its corners, the way it faces, and the sphere
// round it that rules it out for a point too far away.
struct SBodyTriangle {
    std::array<common::CVector3f, 3> corners;
    common::CVector3f normal;
    common::CVector3f centre;
    float radius = 0.0F;
};

// The triangle through the three corners; none when they make no area.
[[nodiscard]] std::optional<SBodyTriangle> makeBodyTriangle(const common::CVector3f &a,
                                                            const common::CVector3f &b,
                                                            const common::CVector3f &c);

// The mesh's triangles as the pose has them that cloth on the bones is kept off: those with two
// corners or more mostly following one of the bones, and some area. A triangle naming a vertex
// the mesh hasn't is left out.
[[nodiscard]] std::vector<SBodyTriangle> bodyTrianglesOn(const SLodMesh &mesh, const SPose &pose,
                                                         std::span<const int> bones);

// The point of the triangle nearest the point.
[[nodiscard]] common::CVector3f closestOnTriangle(const common::CVector3f &point,
                                                  const SBodyTriangle &triangle);

// Where a point less than the reach from the nearest of the triangles, and inside it or less than
// the clearance outside, is put: the clearance out from it. The way it was pushed comes with it.
// Nothing for a point clear of them all, or too deep in.
struct SBodyPush {
    common::CVector3f position;
    common::CVector3f normal;
};
[[nodiscard]] std::optional<SBodyPush> pushOffTriangles(const common::CVector3f &point,
                                                        std::span<const SBodyTriangle> triangles,
                                                        float reach, float clearance);

// The velocity without what it had against the way given, which is of unit length.
[[nodiscard]] common::CVector3f stopMovingAgainst(const common::CVector3f &velocity,
                                                  const common::CVector3f &way);

// The vertices moved the distance toward the viewer along their lines of sight, in eye-space
// units, so they stay where they are on screen and on the same side of each screen edge for the
// clipper; a vertex within twice the distance of the viewer stays where it is.
void pullNearer(std::span<platform::SRenderVertex> vertices, int distance);

} // namespace nocturne::core
