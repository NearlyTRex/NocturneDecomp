#pragma once

#include "common/math/vector3i.h"

#include <array>
#include <cstddef>
#include <cstdint>

namespace nocturne::core {

// A wrapping 16 by 16 by 16 grid of fog densities, and how the camera's fog moves through it.
struct SFogGrid {
    static constexpr std::size_t kSize = 16;

    using Row = std::array<std::uint8_t, kSize>;
    using Plane = std::array<Row, kSize>;

    // Indexed [z][y][x].
    std::array<Plane, kSize> planes{};
    common::CVector3i sampling_offset;
    // 16.16 world units a second.
    common::CVector3i scroll_vector;
    // 24.8.
    int height_threshold = 0;
    // 16.16.
    int density_multiplier = 0;
};

// The most fog a ray gathers, 1.0 in 2.14.
inline constexpr std::uint32_t kMaxFogAlongRay = 0x4000;

void resetFogSamplingOffset(SFogGrid &fog);

// The fog gathered from start to end, a ray_length long in 24.8, a sample each world unit, in
// 2.14 up to kMaxFogAlongRay. A ray under a unit gathers none.
[[nodiscard]] std::uint32_t sampleFogAlongRay(const SFogGrid &fog, const common::CVector3i &start,
                                              const common::CVector3i &end, int ray_length);

// The sampling offset moved to where the fog has drifted by plane and fraction, 0x10000 a plane.
void updateFogScrollOffset(SFogGrid &fog, int plane, int fraction);

} // namespace nocturne::core
