#include "core/dlight/shadowfilter.h"

#include "common/math/matrix3x3i.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "engine/2d/2d.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>

namespace nocturne::core {
namespace {

// An entry, and 1, in 16.16.
constexpr float kOneFixed = 65536.0F;
constexpr int kFixedShift = 16;
constexpr int kFractionMask = 0xffff;
// The game's own tolerance, and the most a slope adds to it: half a foot and 3 feet.
constexpr float kTolerance = 128.0F;
constexpr float kMaxSlope = 768.0F;
// The cosine of the light's angle to a surface that lights it in full.
constexpr float kFullCosine = 0.1F;
// A normal comes from bytes, so one this short was never written.
constexpr float kNoNormal = 0.5F;
// An entry's middle from its edge, and the far edge of the entry beside it.
constexpr float kHalfEntry = 0.5F;
constexpr float kNextEntryEdge = 1.5F;

[[nodiscard]] float dot(const common::CVector3f &a, const common::CVector3f &b) {
    return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
}

[[nodiscard]] common::CVector3f unscaleAxis(int x, int y, int z) {
    const common::CVector3f axis{
        .x = static_cast<float>(x), .y = static_cast<float>(y), .z = static_cast<float>(z)};
    const float scale = kOneFixed / dot(axis, axis);
    return {.x = axis.x * scale, .y = axis.y * scale, .z = axis.z * scale};
}

// How much nearer than the point its surface comes where the reciprocal of its depth has risen by
// the share.
[[nodiscard]] float getNearer(float depth, float rise) {
    return rise <= 0.0F ? 0.0F : std::min(depth * rise / (1.0F + rise), kMaxSlope);
}

// Where a map so wide keeps the entry.
[[nodiscard]] std::size_t getEntry(int row, int column, int width) {
    return (static_cast<std::size_t>(row) * static_cast<std::size_t>(width)) +
           static_cast<std::size_t>(column);
}

} // namespace

CShadowFilter::CShadowFilter(const common::CMatrix3x3i &transform,
                             const engine::SProjectionParams &projection,
                             std::span<const std::uint16_t> shadow_map, int width, int height)
    : across_(unscaleAxis(transform.m[0].x, transform.m[1].x, transform.m[2].x)),
      down_(unscaleAxis(transform.m[0].y, transform.m[1].y, transform.m[2].y)),
      ahead_(unscaleAxis(transform.m[0].z, transform.m[1].z, transform.m[2].z)),
      projection_(projection), shadow_map_(shadow_map), width_(width), height_(height) {}

CShadowFilter::SSurface CShadowFilter::getSurface(const common::CVector3i &point,
                                                  const common::CVector3f &normal) const {
    const float length = normal.length();
    if (length < kNoNormal) {
        return {};
    }
    const float x = dot(normal, across_);
    const float y = dot(normal, down_);
    // The point's ray, at a depth of 1.
    const auto half_width = static_cast<float>(projection_.half_width_fixed);
    const auto half_height = static_cast<float>(projection_.neg_half_height_fixed);
    const float ray_x = static_cast<float>(point.x - projection_.center_x_fixed) / half_width;
    const float ray_y = static_cast<float>(point.y - projection_.center_y_fixed) / half_height;
    const float facing = (x * ray_x) + (y * ray_y) + dot(normal, ahead_);
    const float cosine = facing / (length * std::sqrt((ray_x * ray_x) + (ray_y * ray_y) + 1.0F));
    if (cosine <= 0.0F) {
        return {.cosine = cosine};
    }
    return {.x = x * kOneFixed / (half_width * facing),
            .y = y * kOneFixed / (half_height * facing),
            .cosine = cosine};
}

// The entries under a square two entries wide round the point, each by how much of it is under.
int CShadowFilter::getBeamShare(const common::CVector3i &point, const common::CVector3f &normal,
                                int max_depth) const {
    const SSurface surface = getSurface(point, normal);
    if (surface.cosine <= 0.0F) {
        return 0;
    }
    const auto depth = static_cast<float>(point.z);
    // What the surface rises within the entry, whose depth is its middle's.
    const float within = getNearer(depth, (std::abs(surface.x) + std::abs(surface.y)) * kHalfEntry);
    const int column = point.x >> kFixedShift;
    const int row = point.y >> kFixedShift;
    const float x = static_cast<float>(point.x & kFractionMask) / kOneFixed;
    const float y = static_cast<float>(point.y & kFractionMask) / kOneFixed;
    const std::array<float, 3> columns{1.0F - x, 1.0F, x};
    const std::array<float, 3> rows{1.0F - y, 1.0F, y};
    float lit = 0.0F;
    float whole = 0.0F;
    for (std::size_t j = 0; j < rows.size(); ++j) {
        const int down = static_cast<int>(j) - 1;
        const int entry_row = row + down;
        if (entry_row < 0 || entry_row >= height_) {
            continue;
        }
        for (std::size_t i = 0; i < columns.size(); ++i) {
            const int across = static_cast<int>(i) - 1;
            const int entry_column = column + across;
            if (entry_column < 0 || entry_column >= width_) {
                continue;
            }
            const float share = columns.at(i) * rows.at(j);
            whole += share;
            const int drawn = shadow_map_[getEntry(entry_row, entry_column, width_)];
            const float rise = (surface.x * (static_cast<float>(across) + kHalfEntry - x)) +
                               (surface.y * (static_cast<float>(down) + kHalfEntry - y));
            if (drawn < max_depth &&
                depth - getNearer(depth, rise) < static_cast<float>(drawn) + kTolerance + within) {
                lit += share;
            }
        }
    }
    const float facing = std::min(surface.cosine / kFullCosine, 1.0F);
    return static_cast<int>(static_cast<float>(kWhole) * facing * lit / whole);
}

int CShadowFilter::getSlope(const common::CVector3i &point, const common::CVector3f &normal) const {
    const SSurface surface = getSurface(point, normal);
    return static_cast<int>(getNearer(
        static_cast<float>(point.z), (std::abs(surface.x) + std::abs(surface.y)) * kNextEntryEdge));
}

int CShadowFilter::dimToLitShare(std::size_t entry, unsigned depth, int level) const {
    const int column = static_cast<int>(entry) % width_;
    const int row = static_cast<int>(entry) / width_;
    const int left = std::max(column - 1, 0);
    const int right = std::min(column + 1, width_ - 1);
    const int top = std::max(row - 1, 0);
    const int bottom = std::min(row + 1, height_ - 1);
    int lit = 0;
    for (int y = top; y <= bottom; ++y) {
        for (int x = left; x <= right; ++x) {
            lit += static_cast<int>(depth <= shadow_map_[getEntry(y, x, width_)]);
        }
    }
    return level * lit / ((right - left + 1) * (bottom - top + 1));
}

} // namespace nocturne::core
