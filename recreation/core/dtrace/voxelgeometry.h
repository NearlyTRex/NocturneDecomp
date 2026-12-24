#pragma once

#include "common/math/vector3f.h"
#include "common/math/vector3i.h"

namespace nocturne::core {

// The set's voxels: the voxel a position is in, and the solid voxel under one.
class IVoxelGeometry {
public:
    // The height with no solid voxel under it.
    static constexpr int kNoVoxelHeight = -999;

    virtual ~IVoxelGeometry() = default;

    // The voxel the position is in, counted from the grid's corner; outside the grid, a voxel
    // outside it.
    [[nodiscard]] virtual common::CVector3i
    worldPositionToVoxelCoords(const common::CVector3f &world_position) const = 0;
    // The height, in voxels, of the highest solid voxel at or below the voxel; kNoVoxelHeight
    // where there's none.
    [[nodiscard]] virtual int
    getVoxelHeightAtVoxelCoords(const common::CVector3i &voxel_coords) const = 0;
    // Whether the voxel is solid; none outside the grid is.
    [[nodiscard]] virtual bool testVoxelAtCoords(const common::CVector3i &voxel_coords) const = 0;
};

} // namespace nocturne::core
