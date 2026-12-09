#pragma once

#include "common/math/vector3f.h"
#include "core/dtrace/raygeometry.h"

#include <limits>

namespace nocturne::core {

// Geometry that is only a floor, flat at a height and facing up, which a ray meets going down
// from on or above it to below it. With no height given there is none to meet.
class CFloorGeometry : public IRayGeometry {
public:
    static constexpr float kNoFloor = -std::numeric_limits<float>::infinity();

    explicit CFloorGeometry(float height = kNoFloor) : height_(height) {}

    [[nodiscard]] float rayVoxelIntersection(const common::CVector3f &ray_start,
                                             const common::CVector3f &ray_end,
                                             common::CVector3f *out_normal,
                                             int * /*out_ground_type*/) const override {
        if (ray_start.y < height_ || ray_end.y >= height_) {
            return kMissed;
        }
        if (out_normal != nullptr) {
            *out_normal = {.x = 0.0F, .y = 1.0F, .z = 0.0F};
        }
        return (ray_start.y - height_) / (ray_start.y - ray_end.y);
    }

    void setHeight(float height) {
        height_ = height;
    }

private:
    static constexpr float kMissed = -1.0F;

    float height_;
};

} // namespace nocturne::core
