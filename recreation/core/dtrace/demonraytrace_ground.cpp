#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/dcube/demoncube.h"
#include "core/dtrace/demonraytrace.h"
#include "core/dtrace/dtrace.h"

#include <cstdint>

namespace nocturne::core {
namespace {

// How far above and below the point the ground is looked for.
constexpr float kGroundSearchAbove = 2.0F;
constexpr float kGroundSearchBelow = -10.0F;
// What a search that meets nothing finds: the bottom of its reach, level, of the first type.
constexpr common::CVector3f kLevel{.x = 0.0F, .y = 1.0F, .z = 0.0F};
constexpr int kNoGroundType = 1;
// Lower than any ground, for the first triangle met to raise.
constexpr float kBelowEverything = -1e30F;

// The cell an offset into the grid falls in at the inverse of the cells' size, chopped as the
// CRT's round does with the x87 set to chop.
int chopToCell(float offset, const common::CExtendedFloat &inverse_size) {
    return (common::CExtendedFloat(offset) * inverse_size).truncateToInt();
}

common::CExtendedFloat inverseOf(float size) {
    return common::CExtendedFloat(1.0) / common::CExtendedFloat(size);
}

} // namespace

// From the slab of cubes 2 above the point down to the one 10 below it, the first slab with a
// triangle under the cylinder gives the highest of them there; the cylinder is tested from 2
// above the point.
// unverified: the inverse of the cells' depth kept as a float, and the others at the x87's
//   precision, against a machine-code oracle
// deferred: the met triangle's corners kept for the collision's drawing (the original's
//   g_TempNormal0 to 2), with CCharacter::renderCollision
// nocedit 0x00496950
// nocturne 0x004687e0
// bw1 0x0048c010
// bw2 0x00473b20
// bw3 0x00474b90
CDemonRaytrace::SGround CDemonRaytrace::cylinderGroundCheck(const common::CVector3f &pos,
                                                            float radius) const {
    const common::CVector3f top{.x = pos.x, .y = pos.y + kGroundSearchAbove, .z = pos.z};
    const float bottom = pos.y + kGroundSearchBelow;
    const common::CExtendedFloat inverse_y = inverseOf(cell_size_.y);
    const common::CExtendedFloat inverse_x = inverseOf(cell_size_.x);
    const common::CExtendedFloat inverse_z(inverseOf(cell_size_.z).toFloat());
    const float offset_x = top.x - bbox_min_.x;
    const float offset_z = top.z - bbox_min_.z;
    const int lowest_y = chopToCell(bottom - bbox_min_.y, inverse_y);
    const int first_x = chopToCell(offset_x - radius, inverse_x);
    const int first_z = chopToCell(offset_z - radius, inverse_z);
    const int last_x = chopToCell(offset_x + radius, inverse_x);
    const int last_z = chopToCell(offset_z + radius, inverse_z);
    SGround ground{.height = kBelowEverything, .normal = kLevel, .ground_type = kNoGroundType};
    for (int grid_y = chopToCell(top.y - bbox_min_.y, inverse_y); grid_y >= lowest_y; --grid_y) {
        bool met = false;
        for (int grid_x = first_x; grid_x <= last_x; ++grid_x) {
            for (int grid_z = first_z; grid_z <= last_z; ++grid_z) {
                const CDemonCube *cube = getCubeAt(grid_x, grid_y, grid_z);
                std::uint32_t material = 0;
                if (cube != nullptr && cube->testCylinderGroundCollision(top, radius, ground.height,
                                                                         ground.normal, material)) {
                    ground.ground_type = static_cast<int>(material);
                    met = true;
                }
            }
        }
        if (met) {
            return ground;
        }
    }
    return {.height = bottom, .normal = kLevel, .ground_type = kNoGroundType};
}

// unverified: worked at the x87's precision, against a machine-code oracle
// deferred: the met triangle's corners cleared first, for the collision's drawing (the
//   original's g_TempNormal0 to 2), with CCharacter::renderCollision
// nocedit 0x00496c60
// nocturne 0x00468af0
// bw1 0x0048c300
// bw2 0x00473e10
// bw3 0x00474e80
void CDemonRaytrace::testCylinderCollision(SIntersectXZCylinder &cylinder) const {
    struct SCells {
        int first = 0;
        int last = 0;
    };
    // The cells from a radius behind the sweep's start to a radius past its end, on one axis.
    const auto cells = [radius = cylinder.radius](float center, float sweep, float grid_min,
                                                  float cell_size) {
        const common::CExtendedFloat inverse = inverseOf(cell_size);
        common::CExtendedFloat start(center);
        common::CExtendedFloat end(center);
        if (sweep <= 0.0F) {
            start = start + common::CExtendedFloat(sweep);
        } else {
            end = end + common::CExtendedFloat(sweep);
        }
        const common::CExtendedFloat low(grid_min);
        const common::CExtendedFloat margin(radius);
        return SCells{.first = ((start - low - margin) * inverse).truncateToInt(),
                      .last = ((end - low + margin) * inverse).truncateToInt()};
    };
    const SCells across = cells(cylinder.center_x, cylinder.dir_x, bbox_min_.x, cell_size_.x);
    const SCells deep = cells(cylinder.center_z, cylinder.dir_z, bbox_min_.z, cell_size_.z);
    const common::CExtendedFloat inverse_y = inverseOf(cell_size_.y);
    const auto layer = [&](float height) {
        return ((common::CExtendedFloat(height) - common::CExtendedFloat(bbox_min_.y)) * inverse_y)
            .truncateToInt();
    };
    const int lowest_y = layer(cylinder.bottom_y);
    const int highest_y = layer(cylinder.top_y);
    for (int grid_x = across.first; grid_x <= across.last; ++grid_x) {
        for (int grid_y = lowest_y; grid_y <= highest_y; ++grid_y) {
            for (int grid_z = deep.first; grid_z <= deep.last; ++grid_z) {
                const CDemonCube *cube = getCubeAt(grid_x, grid_y, grid_z);
                if (cube != nullptr) {
                    cube->testCylinderCollision(cylinder);
                }
            }
        }
    }
}

// The column of cubes the point is in, from the one 2 above it down to the one 10 below it, is
// walked for the first that a ray straight down over that reach meets.
// unverified: the cells worked at the x87's precision, against a machine-code oracle
// deferred: the met triangle's corners kept, and cleared when none is met, for the collision's
//   drawing (the original's g_TempNormal0 to 2), with CCharacter::renderCollision
// nocedit 0x004966f0
// nocturne 0x00468580
// bw1 0x0048bdc0
// bw2 0x004738d0
// bw3 0x00474940
CDemonRaytrace::SGround CDemonRaytrace::getGroundHeight(const common::CVector3f &pos) const {
    const common::CVector3f top{.x = pos.x, .y = pos.y + kGroundSearchAbove, .z = pos.z};
    const float bottom = pos.y + kGroundSearchBelow;
    const common::CVector3f down{.x = 0.0F, .y = bottom - top.y, .z = 0.0F};
    const common::CExtendedFloat inverse_y = inverseOf(cell_size_.y);
    const int grid_x =
        (common::CExtendedFloat(top.x - bbox_min_.x) / common::CExtendedFloat(cell_size_.x))
            .truncateToInt();
    const int grid_z =
        (common::CExtendedFloat(top.z - bbox_min_.z) / common::CExtendedFloat(cell_size_.z))
            .truncateToInt();
    const int lowest_y = chopToCell(bottom - bbox_min_.y, inverse_y);
    for (int grid_y = chopToCell(top.y - bbox_min_.y, inverse_y); grid_y >= lowest_y; --grid_y) {
        const CDemonCube *cube = getCubeAt(grid_x, grid_y, grid_z);
        if (cube == nullptr) {
            continue;
        }
        SGround ground{.height = 0.0F, .normal = kLevel, .ground_type = kNoGroundType};
        std::uint32_t material = kNoGroundType;
        const float along = cube->rayIntersectTriangles(top, down, ground.normal, material);
        if (along <= 1.0F) {
            ground.height = (along * down.y) + top.y;
            ground.ground_type = static_cast<int>(material);
            return ground;
        }
    }
    return {.height = bottom, .normal = kLevel, .ground_type = kNoGroundType};
}

} // namespace nocturne::core
