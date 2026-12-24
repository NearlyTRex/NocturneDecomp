#include "core/dcube/demoncube.h"

#include "common/error/error.h"
#include "common/serial/binaryreader.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace nocturne::core {
namespace {

common::CVector3f readVector(common::CBinaryReader &reader) {
    common::CVector3f vector;
    vector.x = reader.read<float>();
    vector.y = reader.read<float>();
    vector.z = reader.read<float>();
    return vector;
}

// A cube's voxels are eight to a side; a voxel counted across the grid is at its count's
// remainder in the cube.
constexpr int kVoxelSide = 8;

// The row of the grid's voxels holding the voxel's bit.
std::uint8_t &voxelRow(SVoxelGrid &grid, const common::CVector3i &voxel) {
    return grid.voxels.at(static_cast<std::size_t>(voxel.z % kVoxelSide))
        .at(static_cast<std::size_t>(voxel.y % kVoxelSide));
}

std::uint8_t voxelBit(const common::CVector3i &voxel) {
    return static_cast<std::uint8_t>(1U << static_cast<unsigned>(voxel.x % kVoxelSide));
}

} // namespace

// nocedit 0x00456750
CDemonCube::CDemonCube() = default;

// dropped: CDemonCube::freeMemory, the vertices', triangles', ground types' and voxels' own
//   containers free them
// nocedit 0x00456790
CDemonCube::~CDemonCube() = default;

// The original read the vertices into a buffer it hadn't made when the cube had none of its own
// triangles; here they are kept.
// nocedit 0x00457530
void CDemonCube::load(common::CBinaryReader &reader) {
    min_bounds_ = readVector(reader);
    max_bounds_ = readVector(reader);
    const auto vertex_count = reader.read<std::int32_t>();
    const auto triangle_count = reader.read<std::int32_t>();
    if (triangle_count != 0) {
        allocGeometryMemory(vertex_count, triangle_count);
    }
    vertices_.resize(static_cast<std::size_t>(std::max(vertex_count, 0)));
    for (common::CVector3f &vertex : vertices_) {
        vertex = readVector(reader);
    }
    for (CDemonCubeTriangle &triangle : triangles_) {
        triangle.readFromFile(reader);
    }
    if (triangle_count == 0) {
        return;
    }
    for (std::uint8_t &ground_type : ground_types_) {
        ground_type = reader.read<std::uint8_t>();
    }
    SVoxelGrid voxels;
    for (std::array<std::uint8_t, 8> &row : voxels.voxels) {
        for (std::uint8_t &voxel : row) {
            voxel = reader.read<std::uint8_t>();
        }
    }
    voxel_buffers_ = SVoxelBuffers{.shadowed = voxels, .loaded = voxels};
}

// Both copies empty.
// nocedit 0x004567b0
// bw1 0x00457bc0
// bw2 0x00446510
// bw3 0x00453d10
void CDemonCube::allocVoxelMemory() {
    voxel_buffers_.emplace();
}

CDemonCube::SVoxelBuffers &CDemonCube::requireVoxels() {
    if (voxel_buffers_) {
        return *voxel_buffers_;
    }
    return voxel_buffers_.emplace();
}

void CDemonCube::setShadowVoxel(const common::CVector3i &voxel) {
    voxelRow(requireVoxels().shadowed, voxel) |= voxelBit(voxel);
}

void CDemonCube::restoreShadowVoxel(const common::CVector3i &voxel) {
    SVoxelBuffers &buffers = requireVoxels();
    const std::uint8_t bit = voxelBit(voxel);
    std::uint8_t &row = voxelRow(buffers.shadowed, voxel);
    row = static_cast<std::uint8_t>((row & ~bit) | (voxelRow(buffers.loaded, voxel) & bit));
}

// nocedit 0x00456840
// bw1 0x00457c40
// bw2 0x00446590
// bw3 0x00453d90
void CDemonCube::allocGeometryMemory(int vertex_count, int triangle_count) {
    if (vertex_count < 0) {
        common::displayErrorAndQuit("CDemonCube::allocMemory - Out of vertex memory");
    }
    if (triangle_count < 0) {
        common::displayErrorAndQuit("CDemonCube::allocMemory - Out of tri memory");
    }
    triangles_.resize(static_cast<std::size_t>(triangle_count));
    ground_types_.resize(static_cast<std::size_t>(triangle_count));
}

const common::CVector3f &CDemonCube::getMinBounds() const {
    return min_bounds_;
}

const common::CVector3f &CDemonCube::getMaxBounds() const {
    return max_bounds_;
}

std::span<const common::CVector3f> CDemonCube::getVertices() const {
    return vertices_;
}

std::span<const CDemonCubeTriangle> CDemonCube::getTriangles() const {
    return triangles_;
}

// The first of two triangles met as near is kept. The original also checked each was met within
// the ray, which the triangle's own test already makes so.
// deferred: the met triangle's corners kept for the collision's drawing (the original's
//   g_TempNormal0 to 2), with CCharacter::renderCollision
// nocedit 0x004578f0
// nocturne 0x0044b290
// bw1 0x00458210
// bw2 0x00446b60
// bw3 0x00454360
float CDemonCube::rayIntersectTriangles(const common::CVector3f &ray_origin,
                                        const common::CVector3f &ray_direction,
                                        common::CVector3f &hit_normal,
                                        std::uint32_t &hit_material) const {
    float nearest = kNoTriangleMet;
    std::optional<std::size_t> met;
    for (std::size_t i = 0; i < triangles_.size(); ++i) {
        const float along =
            triangles_[i].rayTriangleIntersection(vertices_, ray_origin, ray_direction);
        if (along >= 0.0F && along < nearest) {
            met = i;
            nearest = along;
        }
    }
    if (met) {
        const common::CVector3f &normal = triangles_[*met].getNormal();
        hit_normal = {.x = -normal.x, .y = -normal.y, .z = -normal.z};
        hit_material = ground_types_[*met];
    }
    return nearest;
}

// deferred: the last triangle met's corners kept for the collision's drawing (the original's
//   g_TempNormal0 to 2), with CCharacter::renderCollision
// nocedit 0x00457a90
// nocturne 0x0044b430
// bw1 0x004583d0
// bw2 0x00446d20
// bw3 0x00454520
void CDemonCube::testCylinderCollision(SIntersectXZCylinder &cylinder) const {
    for (const CDemonCubeTriangle &triangle : triangles_) {
        static_cast<void>(triangle.intersectsSweptCylinder(vertices_, cylinder));
    }
}

// Every triangle is tested, each raising the height it is tested against.
// deferred: the met triangle's corners kept for the collision's drawing (the original's
//   g_TempNormal0 to 2), with CCharacter::renderCollision
// nocedit 0x00457b60
// nocturne 0x0044b500
// bw1 0x004584a0
// bw2 0x00446df0
// bw3 0x004545f0
bool CDemonCube::testCylinderGroundCollision(const common::CVector3f &cylinder_center,
                                             float cylinder_radius, float &height,
                                             common::CVector3f &normal,
                                             std::uint32_t &material) const {
    std::optional<std::size_t> met;
    for (std::size_t i = 0; i < triangles_.size(); ++i) {
        if (triangles_[i].triangleCylinderCollision(vertices_, cylinder_center, cylinder_radius,
                                                    height)) {
            met = i;
        }
    }
    if (!met) {
        return false;
    }
    const common::CVector3f &met_normal = triangles_[*met].getNormal();
    normal = {.x = -met_normal.x, .y = -met_normal.y, .z = -met_normal.z};
    material = ground_types_[*met];
    return true;
}

std::span<const std::uint8_t> CDemonCube::getGroundTypes() const {
    return ground_types_;
}

std::optional<SVoxelGrid> CDemonCube::getVoxelBuffer1() const {
    if (!voxel_buffers_) {
        return std::nullopt;
    }
    return voxel_buffers_->shadowed;
}

std::optional<SVoxelGrid> CDemonCube::getVoxelBuffer2() const {
    if (!voxel_buffers_) {
        return std::nullopt;
    }
    return voxel_buffers_->loaded;
}

} // namespace nocturne::core
