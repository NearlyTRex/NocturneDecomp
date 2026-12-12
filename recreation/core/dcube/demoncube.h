#pragma once

#include "common/fwd.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/dcube/demoncubetriangle.h"
#include "core/fwd.h"

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nocturne::core {

// A cube's voxels, eight by eight.
struct SVoxelGrid {
    std::array<std::array<std::uint8_t, 8>, 8> voxels{};

    bool operator==(const SVoxelGrid &) const = default;
};

// One cell of the set's raytrace grid: its bounds, and the geometry and voxels inside it.
// deferred: the frustum clip stages' 16-vertex buffers, with clipTriangleToFrustum
// nocedit 0x00454720
class CDemonCube {
public:
    // What rayIntersectTriangles gives when the ray meets no triangle.
    static constexpr float kNoTriangleMet = 1.0001F;

    CDemonCube();
    ~CDemonCube();
    CDemonCube(const CDemonCube &) = delete;
    CDemonCube &operator=(const CDemonCube &) = delete;
    CDemonCube(CDemonCube &&) = delete;
    CDemonCube &operator=(CDemonCube &&) = delete;

    void allocVoxelMemory();
    // Sets the voxel's bit in the first copy, at the voxel's place in its cube, making both
    // copies first if the cube has none. The voxel is counted across the whole grid.
    void setShadowVoxel(const common::CVector3i &voxel);
    // Puts the voxel's bit in the first copy back as the second has it, making both copies first
    // if the cube has none.
    void restoreShadowVoxel(const common::CVector3i &voxel);
    // The bounds, the vertices, the triangles, each triangle's ground type and the voxels, the
    // last three only when the cube has triangles. A negative count where memory is needed is
    // fatal, as the allocation it asked for failed.
    void load(common::CBinaryReader &reader);
    // The cube's triangles drawn in solid colour into the depth, each coloured by its normal:
    // the corners projected into the renderer's buffer, and clipped only when one is off the
    // screen.
    void rotateVertices(const SCubeDrawOwners &owners) const;
    // How far along the ray, 0 to 1, it first meets one of the cube's triangles, that
    // triangle's normal turned to face the ray and its ground type given; just past 1, outputs
    // untouched, when it meets none.
    [[nodiscard]] float rayIntersectTriangles(const common::CVector3f &ray_origin,
                                              const common::CVector3f &ray_direction,
                                              common::CVector3f &hit_normal,
                                              std::uint32_t &hit_material) const;
    // Each of the cube's triangles is tested against the swept cylinder, which keeps the nearest
    // met.
    void testCylinderCollision(SIntersectXZCylinder &cylinder) const;
    // Whether one of the cube's triangles stands under the cylinder down from its center, no
    // lower than height, which then becomes the highest one stands; the last met gives its
    // normal, turned to face up, and its ground type.
    [[nodiscard]] bool testCylinderGroundCollision(const common::CVector3f &cylinder_center,
                                                   float cylinder_radius, float &height,
                                                   common::CVector3f &normal,
                                                   std::uint32_t &material) const;

    [[nodiscard]] const common::CVector3f &getMinBounds() const;
    [[nodiscard]] const common::CVector3f &getMaxBounds() const;
    [[nodiscard]] std::span<const common::CVector3f> getVertices() const;
    [[nodiscard]] std::span<const CDemonCubeTriangle> getTriangles() const;
    [[nodiscard]] std::span<const std::uint8_t> getGroundTypes() const;
    // Both empty for a cube with no triangles.
    [[nodiscard]] std::optional<SVoxelGrid> getVoxelBuffer1() const;
    [[nodiscard]] std::optional<SVoxelGrid> getVoxelBuffer2() const;

private:
    // The voxels with the shadows actors cast, and as the cube loaded them; commitShadowBuffer
    // copies the second over the first.
    struct SVoxelBuffers {
        SVoxelGrid shadowed;
        SVoxelGrid loaded;
    };

    void allocGeometryMemory(int vertex_count, int triangle_count);
    // The cube's voxels, both copies made empty first if it has none.
    SVoxelBuffers &requireVoxels();

    common::CVector3f min_bounds_;
    common::CVector3f max_bounds_;
    std::vector<common::CVector3f> vertices_;
    std::vector<CDemonCubeTriangle> triangles_;
    std::vector<std::uint8_t> ground_types_;
    std::optional<SVoxelBuffers> voxel_buffers_;
};

} // namespace nocturne::core
