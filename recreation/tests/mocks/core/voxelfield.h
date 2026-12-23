#pragma once

#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/dtrace/voxelgeometry.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <utility>

namespace nocturne::core {

// Voxels a unit a side from the origin, over ground whose columns stand at the ground's height,
// 0 unless a test sets it, or at their own where a test sets one; each is solid from its height
// down. It counts the heights asked.
class CVoxelField : public IVoxelGeometry {
public:
    [[nodiscard]] common::CVector3i
    worldPositionToVoxelCoords(const common::CVector3f &world_position) const override {
        return {.x = static_cast<int>(std::floor(world_position.x)),
                .y = static_cast<int>(std::floor(world_position.y)),
                .z = static_cast<int>(std::floor(world_position.z))};
    }

    [[nodiscard]] int
    getVoxelHeightAtVoxelCoords(const common::CVector3i &voxel_coords) const override {
        ++heights_asked_;
        const auto column = columns_.find({voxel_coords.x, voxel_coords.z});
        const int top = column == columns_.end() ? ground_ : column->second;
        return std::min(top, voxel_coords.y);
    }

    [[nodiscard]] bool testVoxelAtCoords(const common::CVector3i &voxel_coords) const override {
        const auto column = columns_.find({voxel_coords.x, voxel_coords.z});
        return voxel_coords.y <= (column == columns_.end() ? ground_ : column->second);
    }

    void setGround(int height) {
        ground_ = height;
    }

    void setColumn(int voxel_x, int voxel_z, int height) {
        columns_[{voxel_x, voxel_z}] = height;
    }

    [[nodiscard]] int getHeightsAsked() const {
        return heights_asked_;
    }

private:
    std::map<std::pair<int, int>, int> columns_;
    int ground_ = 0;
    mutable int heights_asked_ = 0;
};

} // namespace nocturne::core
