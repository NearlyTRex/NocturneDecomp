#include "common/math/matrix3x3i.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/dlight/shadowfilter.h"
#include "engine/2d/2d.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::AllOf;
using ::testing::Gt;
using ::testing::Lt;

constexpr int kSize = 256;
constexpr float kHalfSize = 128.0F;
constexpr float kFixed = 65536.0F;
constexpr float kFoot = 256.0F;
constexpr int kMaxDepth = 60 * 256;
constexpr int kLevel = 90;
// A set light's lens, 77 degrees across.
constexpr float kLens = 1.25F;
constexpr float kHeight = 4.0F;
// Into the ground, as the backdrop's are.
constexpr common::CVector3f kFloor{.y = -1.0F};

// A light four feet above a floor, pointing along it and a little down, its map drawn an entry at
// a time. A wall so many feet away, to its left half, stands as high as the light.
class CFloorScene {
public:
    explicit CFloorScene(float pitch = 0.15F, float wall = 0.0F)
        : forward_{.y = -std::sin(pitch), .z = std::cos(pitch)},
          up_{.y = std::cos(pitch), .z = std::sin(pitch)} {
        for (int y = 0; y < kSize; ++y) {
            for (int x = 0; x < kSize; ++x) {
                const float across = (static_cast<float>(x) + 0.5F - kHalfSize) / kHalfSize / kLens;
                const float over = -(static_cast<float>(y) + 0.5F - kHalfSize) / kHalfSize / kLens;
                const float ray_y = forward_.y + (over * up_.y);
                const float ray_z = forward_.z + (over * up_.z);
                float depth = ray_y < 0.0F ? -kHeight / ray_y : 1.0e6F;
                if (wall > 0.0F && across < 0.0F && ray_y < 0.0F) {
                    depth = std::min(depth, wall / ray_z);
                }
                map_.push_back(static_cast<std::uint16_t>(std::min(depth * kFoot, 65535.0F)));
            }
        }
    }

    // The floor x feet across and z along, as the light sees it.
    [[nodiscard]] common::CVector3i floorAt(float x, float z) const {
        const float depth = (-kHeight * forward_.y) + (z * forward_.z);
        const float over = (-kHeight * up_.y) + (z * up_.z);
        return {.x = static_cast<int>((kHalfSize + (kHalfSize * kLens * x / depth)) * kFixed),
                .y = static_cast<int>((kHalfSize - (kHalfSize * kLens * over / depth)) * kFixed),
                .z = static_cast<int>(depth * kFoot)};
    }

    [[nodiscard]] CShadowFilter filter() const {
        const auto fixed = [](float value) { return static_cast<int>(value * kFixed); };
        // The renderer scales the first two axes by the lens.
        const common::CMatrix3x3i transform{
            .m = {common::CVector3i{.x = fixed(kLens)},
                  common::CVector3i{.y = fixed(up_.y * kLens), .z = fixed(forward_.y)},
                  common::CVector3i{.y = fixed(up_.z * kLens), .z = fixed(forward_.z)}}};
        engine::SProjectionParams projection;
        projection.half_width_fixed = fixed(kHalfSize);
        projection.neg_half_height_fixed = fixed(-kHalfSize);
        projection.center_x_fixed = fixed(kHalfSize);
        projection.center_y_fixed = fixed(kHalfSize);
        return {transform, projection, map_, kSize, kSize};
    }

    [[nodiscard]] int share(float x, float z, const common::CVector3f &normal = kFloor) const {
        return filter().getBeamShare(floorAt(x, z), normal, kMaxDepth);
    }

    [[nodiscard]] static std::size_t entryAt(const common::CVector3i &point) {
        return (static_cast<std::size_t>(point.y >> 16) * kSize) +
               static_cast<std::size_t>(point.x >> 16);
    }

    // The game's own test: one entry, half a foot of tolerance.
    [[nodiscard]] bool isLitAsShipped(float x, float z) const {
        const common::CVector3i point = floorAt(x, z);
        return point.z < map_[entryAt(point)] + 0x80;
    }

    // What a set light of kLevel at the same place gives the floor.
    [[nodiscard]] int setLight(float x, float z) const {
        const common::CVector3i point = floorAt(x, z);
        const int depth = point.z - 0x80 - filter().getSlope(point, kFloor);
        return filter().dimToLitShare(entryAt(point), static_cast<unsigned>(depth), kLevel);
    }

    void fill(std::uint16_t depth) {
        std::ranges::fill(map_, depth);
    }

private:
    common::CVector3f forward_;
    common::CVector3f up_;
    std::vector<std::uint16_t> map_;
};

// Along a floor the light grazes, the game's test fails in stripes; the filter lights it without a
// break, and a set light with it.
TEST(CShadowFilter, AGrazedFloorDoesNotShadeItself) {
    const CFloorScene scene;
    int stripes = 0;
    int darkest = CShadowFilter::kWhole;
    int darkest_set = kLevel;
    int greatest_step = 0;
    int last = scene.share(1.0F, 10.0F);
    for (int step = 0; step < 520; ++step) {
        const float z = 10.0F + (static_cast<float>(step) * 0.05F);
        stripes += static_cast<int>(!scene.isLitAsShipped(1.0F, z));
        const int share = scene.share(1.0F, z);
        darkest = std::min(darkest, share);
        greatest_step = std::max(greatest_step, std::abs(share - last));
        last = share;
        darkest_set = std::min(darkest_set, scene.setLight(1.0F, z));
    }
    EXPECT_GT(stripes, 20);
    EXPECT_GT(darkest, 245);
    EXPECT_LT(greatest_step, 12);
    EXPECT_EQ(darkest_set, kLevel);
}

// What stands on the floor shades it as before, its edge a slope from lit to dark.
TEST(CShadowFilter, AWallShadesTheFloorBehindItSoftly) {
    const CFloorScene scene(0.3F, 10.0F);
    EXPECT_EQ(scene.share(-2.0F, 16.0F), 0);
    EXPECT_EQ(scene.setLight(-2.0F, 16.0F), 0);
    EXPECT_EQ(scene.share(2.0F, 16.0F), CShadowFilter::kWhole);
    EXPECT_EQ(scene.setLight(2.0F, 16.0F), kLevel);
    int between = 0;
    int last = 0;
    for (int step = -20; step < 20; ++step) {
        const int share = scene.share(static_cast<float>(step) * 0.01F, 16.0F);
        EXPECT_GE(share, last) << step;
        between += static_cast<int>(share > 0 && share < CShadowFilter::kWhole);
        last = share;
    }
    EXPECT_GT(between, 4);
    EXPECT_THAT(scene.setLight(0.0F, 16.0F), AllOf(Gt(0), Lt(kLevel)));
}

// The light fades out as it comes to graze a surface, and one facing away has none. Which way the
// light points is no matter.
TEST(CShadowFilter, ASurfaceIsLitByHowItFacesTheLight) {
    EXPECT_EQ(CFloorScene(0.15F).share(0.0F, 20.0F), CShadowFilter::kWhole);
    EXPECT_EQ(CFloorScene(-0.05F).share(0.0F, 20.0F), CShadowFilter::kWhole);
    const CFloorScene scene;
    EXPECT_EQ(scene.share(0.0F, 20.0F, {.y = 1.0F}), 0);
    // The light comes down at four in twenty: a surface leaning off it by nearly that much.
    const float lean = std::atan(kHeight / 20.0F) - 0.05F;
    EXPECT_THAT(scene.share(0.0F, 20.0F, {.y = -std::cos(lean), .z = -std::sin(lean)}),
                AllOf(Gt(100), Lt(156)));
}

TEST(CShadowFilter, WithoutANormalTheToleranceIsTheGames) {
    const CFloorScene scene;
    EXPECT_EQ(scene.share(0.0F, 9.0F, {}), CShadowFilter::kWhole);
    const common::CVector3i point = scene.floorAt(0.0F, 30.0F);
    EXPECT_EQ(scene.filter().getSlope(point, {}), 0);
    EXPECT_GT(scene.filter().getSlope(point, kFloor), 0x80);
}

// Past the map's edges there are no entries to count, and one with nothing drawn in it is dark to
// a beam.
TEST(CShadowFilter, TheMapsEdgesAndEmptyEntries) {
    constexpr int kNear = 10 * 256;
    constexpr int kFar = 30 * 256;
    constexpr int kDrawn = 20 * 256;
    constexpr std::size_t kLast = (std::size_t{kSize} * kSize) - 1;
    CFloorScene scene;
    scene.fill(kDrawn);
    const CShadowFilter filter = scene.filter();
    for (const int at : {0x100, (kSize * 0x10000) - 0x100}) {
        EXPECT_EQ(filter.getBeamShare({.x = at, .y = at, .z = kNear}, {}, kMaxDepth),
                  CShadowFilter::kWhole);
    }
    EXPECT_EQ(filter.dimToLitShare(0, kNear, kLevel), kLevel);
    EXPECT_EQ(filter.dimToLitShare(kLast, kNear, kLevel), kLevel);
    EXPECT_EQ(filter.dimToLitShare(kLast, kFar, kLevel), 0);
    EXPECT_EQ(filter.getBeamShare({.x = 0x800000, .y = 0x800000, .z = kNear}, {}, kDrawn), 0);
}

} // namespace
} // namespace nocturne::core
