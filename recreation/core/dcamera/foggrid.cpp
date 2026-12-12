#include "core/dcamera/foggrid.h"

#include "common/math/fixed.h"
#include "common/math/vector3i.h"

#include <cstddef>
#include <cstdint>

namespace nocturne::core {
namespace {

// A grid cell and a sample along a ray are a world unit, 256 in 24.8.
constexpr int kWorldUnit = 256;
constexpr int kCellMask = static_cast<int>(SFogGrid::kSize) - 1;
// All of the fog's thinning, 1.0 in 16.16.
constexpr int kNoThinning = 0x10000;
constexpr unsigned kFixedShift = 16;

[[nodiscard]] std::size_t cellOf(int position) {
    return static_cast<std::size_t>((position / kWorldUnit) & kCellMask);
}

// Over its height threshold the fog thins to nothing, below 0 it is whole, and between it thins
// in proportion.
[[nodiscard]] int thinningAt(const SFogGrid &fog, int height) {
    if (fog.height_threshold < height) {
        return 0;
    }
    if (height < 0) {
        return kNoThinning;
    }
    return static_cast<int>(
        (static_cast<std::int64_t>(fog.height_threshold - height) << kFixedShift) /
        fog.height_threshold);
}

} // namespace

// nocedit 0x0044bb70
// nocturne 0x0043fa20
// bw1 0x0044c5e0
// bw2 0x0043af40
// bw3 0x00448720
void resetFogSamplingOffset(SFogGrid &fog) {
    fog.sampling_offset = {};
}

// nocedit 0x0044bdd0
// nocturne 0x0043fc80
// bw1 0x0044c840
// bw2 0x0043b1a0
// bw3 0x00448980
std::uint32_t sampleFogAlongRay(const SFogGrid &fog, const common::CVector3i &start,
                                const common::CVector3i &end, int ray_length) {
    const int samples = ray_length / kWorldUnit;
    if (samples <= 0) {
        return 0;
    }
    const common::CVector3i step{.x = common::wrappingSubtract(end.x, start.x) / samples,
                                 .y = common::wrappingSubtract(end.y, start.y) / samples,
                                 .z = common::wrappingSubtract(end.z, start.z) / samples};
    common::CVector3i at{.x = common::wrappingAdd(start.x, fog.sampling_offset.x),
                         .y = common::wrappingAdd(start.y, fog.sampling_offset.y),
                         .z = common::wrappingAdd(start.z, fog.sampling_offset.z)};
    std::uint32_t total = 0;
    for (int i = 0; i < samples; ++i) {
        const int density = fog.planes[cellOf(at.z)][cellOf(at.y)][cellOf(at.x)];
        int sample = common::fixedMultiply(fog.density_multiplier, density);
        if (fog.height_threshold != 0) {
            sample = common::fixedMultiply(thinningAt(fog, at.y), sample);
        }
        total += static_cast<std::uint32_t>(sample);
        if (total > kMaxFogAlongRay) {
            return kMaxFogAlongRay;
        }
        at = {.x = common::wrappingAdd(at.x, step.x),
              .y = common::wrappingAdd(at.y, step.y),
              .z = common::wrappingAdd(at.z, step.z)};
    }
    return total;
}

// The drift's time in planes, 24.8, times the scroll, the grid moving back the way the fog goes.
// nocedit 0x0044bfb0
// nocturne 0x0043fe60
// bw1 0x0044ca20
// bw2 0x0043b380
// bw3 0x00448b60
void updateFogScrollOffset(SFogGrid &fog, int plane, int fraction) {
    const int time = common::fixedMultiply(
        common::wrappingAdd(static_cast<int>(static_cast<unsigned>(plane) << kFixedShift),
                            fraction),
        kWorldUnit);
    fog.sampling_offset = {
        .x = common::wrappingSubtract(0, common::fixedMultiply(time, fog.scroll_vector.x)),
        .y = common::wrappingSubtract(0, common::fixedMultiply(time, fog.scroll_vector.y)),
        .z = common::wrappingSubtract(0, common::fixedMultiply(time, fog.scroll_vector.z))};
}

} // namespace nocturne::core
