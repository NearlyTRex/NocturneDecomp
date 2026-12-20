#include "core/dcube/demoncubetriangle.h"

#include "common/serial/binaryreader.h"
#include "core/dtri/dtri.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace nocturne::core {

// The original kept pointers into the cube's vertices; these are the indices it built them from.
// nocedit 0x004551d0
void CDemonCubeTriangle::readFromFile(common::CBinaryReader &reader) {
    for (int &index : vertex_indices_) {
        index = reader.read<std::int32_t>();
    }
    plane_.normal.x = reader.read<float>();
    plane_.normal.y = reader.read<float>();
    plane_.normal.z = reader.read<float>();
    plane_.plane_distance = reader.read<float>();
    plane_.dominant_axis = reader.read<std::uint32_t>();
}

// unverified: the hit and the barycentric tests, worked in floats where the original kept the
//   x87's precision, against a machine-code oracle
// nocedit 0x00455460
// nocturne 0x00449150
// bw1 0x004560f0
// bw2 0x00444a40
// bw3 0x00452240
float CDemonCubeTriangle::rayTriangleIntersection(std::span<const common::CVector3f> vertices,
                                                  const common::CVector3f &ray_origin,
                                                  const common::CVector3f &ray_direction) const {
    const auto corner = [vertices](int index) -> const common::CVector3f & {
        return vertices[static_cast<std::size_t>(index)];
    };
    return rayMeetsTriangle(plane_, corner(vertex_indices_[0]), corner(vertex_indices_[1]),
                            corner(vertex_indices_[2]), ray_origin, ray_direction);
}

// unverified: floorUnderCylinder's lean and crossings worked in floats where the original kept
//   the x87's precision, against a machine-code oracle
// dropped: intersectVerticalCylinderSegment, floorUnderCylinder's rayEdgeHeightTest is the same
//   edge-against-circle quadratic
// nocedit 0x00456040
// nocturne 0x00449d30
// bw1 0x00456cd0
// bw2 0x00445620
// bw3 0x00452e20
bool CDemonCubeTriangle::triangleCylinderCollision(std::span<const common::CVector3f> vertices,
                                                   const common::CVector3f &cylinder_center,
                                                   float cylinder_radius, float &height) const {
    const auto corner = [vertices](int index) { return vertices[static_cast<std::size_t>(index)]; };
    return floorUnderCylinder(
        plane_,
        {corner(vertex_indices_[0]), corner(vertex_indices_[1]), corner(vertex_indices_[2])},
        cylinder_center, cylinder_radius, height);
}

// unverified: sweptCylinderMeetsTriangle worked in floats where the original kept the x87's
//   precision, against a machine-code oracle
// nocedit 0x00455a30
// nocturne 0x00449720
// bw1 0x004566c0
// bw2 0x00445010
// bw3 0x00452810
bool CDemonCubeTriangle::intersectsSweptCylinder(std::span<const common::CVector3f> vertices,
                                                 SIntersectXZCylinder &cylinder) const {
    const auto corner = [vertices](int index) { return vertices[static_cast<std::size_t>(index)]; };
    return sweptCylinderMeetsTriangle(
        plane_.normal,
        {corner(vertex_indices_[0]), corner(vertex_indices_[1]), corner(vertex_indices_[2])},
        cylinder);
}

const std::array<int, 3> &CDemonCubeTriangle::getVertexIndices() const {
    return vertex_indices_;
}

const common::CVector3f &CDemonCubeTriangle::getNormal() const {
    return plane_.normal;
}

float CDemonCubeTriangle::getPlaneDistance() const {
    return plane_.plane_distance;
}

std::uint32_t CDemonCubeTriangle::getDominantAxis() const {
    return plane_.dominant_axis;
}

} // namespace nocturne::core
