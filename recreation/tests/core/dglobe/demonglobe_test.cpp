#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/dcamera/coronaoutline.h"
#include "core/dglobe/coronaball.h"
#include "core/dglobe/demonglobe.h"
#include "core/dglobe/globecorona.h"
#include "engine/drender/demonrenderer.h"
#include "engine/polygonstate.h"
#include "engine/softwareedge.h"
#include "engine/special/special.h"
#include "platform/projectedvertex.h"
#include "platform/rendervertex.h"
#include "tests/mocks/engine/demonrendererfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numbers>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::Each;
using ::testing::IsEmpty;

TEST(CDemonGlobe, IsConcrete) {
    static_assert(!std::is_abstract_v<CDemonGlobe>);
}

TEST(CDemonGlobe, PublicInterface) {
    static_assert(
        std::is_same_v<decltype(&CDemonGlobe::renderCorona),
                       void (CDemonGlobe::*)(engine::CDemonRenderer &, const engine::CSpecial &,
                                             SCoronaOutline &, const engine::CustomScanlineDrawer &)
                           const>);
    static_assert(
        std::is_same_v<decltype(&CDemonGlobe::renderCoronaTextured), void (CDemonGlobe::*)()>);
}

// Until set up, a globe has no place, reach or light, and its corona waits for the halos.
TEST(CDemonGlobe, ANewGlobeIsNothing) {
    const CDemonGlobe globe;
    EXPECT_EQ(globe.getPositionScaled(), (common::CVector3i{}));
    EXPECT_EQ(globe.getRadius(), 0.0F);
    EXPECT_EQ(globe.getLinearRadiusScaled(), 0);
    EXPECT_EQ(globe.getIntensity(), 0);
    EXPECT_EQ(globe.getIntensityMultiplier(), 0);
    EXPECT_EQ(globe.getCoronaMode(), EGlobeCorona::kWithHalos);
}

// Its place is kept and in 24.8, rounded to nearest.
TEST(CDemonGlobe, ItsPlaceIsAlsoIn248) {
    CDemonGlobe globe;
    globe.setPosition({.x = 1.5F, .y = -2.0F, .z = 0.0029296875F});
    EXPECT_EQ(globe.getPosition().x, 1.5F);
    EXPECT_EQ(globe.getPositionScaled(), (common::CVector3i{.x = 0x180, .y = -0x200, .z = 1}));
}

// A radius of 2 is 0x200 in 24.8 and 4 in 16.16; the corona's falloff is its intensity in 16.16
// over the whole squared radius.
TEST(CDemonGlobe, ItsReachIsPrecomputed) {
    CDemonGlobe globe;
    globe.setIntensity(32);
    globe.precomputeAttenuation(2.0F);
    EXPECT_EQ(globe.getRadius(), 2.0F);
    EXPECT_EQ(globe.getRadiusSquared(), 4.0F);
    EXPECT_EQ(globe.getInverseRadius(), 0.5F);
    EXPECT_EQ(globe.getInverseRadiusSquared(), 0.25F);
    EXPECT_EQ(globe.getLinearRadiusScaled(), 0x200);
    EXPECT_EQ(globe.getQuadraticRadiusScaled(), 0x40000);
    EXPECT_EQ(globe.getFalloffValue(), 32 * 0x10000 / 4);
}

// Below one, the 16.16 squared radius is held to one.
TEST(CDemonGlobe, ASmallGlobesSquaredRadiusIsAtLeastOne) {
    CDemonGlobe globe;
    globe.setIntensity(3);
    globe.precomputeAttenuation(0.5F);
    EXPECT_EQ(globe.getLinearRadiusScaled(), 0x80);
    EXPECT_EQ(globe.getQuadraticRadiusScaled(), 0x10000);
    EXPECT_EQ(globe.getFalloffValue(), 3 * 0x10000);
}

TEST(CDemonGlobe, ItTakesTheLightAndCoronaGiven) {
    CDemonGlobe globe;
    globe.setIntensityMultiplier(0x8000);
    globe.setCoronaMode(EGlobeCorona::kFlame);
    EXPECT_EQ(globe.getIntensityMultiplier(), 0x8000);
    EXPECT_EQ(globe.getCoronaMode(), EGlobeCorona::kFlame);
}

// A globe of radius 1 at (10, 0, 0), against a box from -1 to 1 about the reference.
class CDemonGlobeBoxTest : public ::testing::Test {
protected:
    CDemonGlobeBoxTest() {
        globe_.setPosition({.x = 10.0F});
        globe_.precomputeAttenuation(1.0F);
        unturned_.buildRotationMatrix({});
    }

    [[nodiscard]] bool reaches(const common::CVector3f &reference,
                               const common::CMatrix3x3f &turn) const {
        return globe_.intersectAABB(reference, turn, {.x = -1.0F, .y = -1.0F, .z = -1.0F},
                                    {.x = 1.0F, .y = 1.0F, .z = 1.0F});
    }

    CDemonGlobe globe_;
    common::CMatrix3x3f unturned_;
};

// Its ball grows the box by its radius on each side; just past that it misses.
TEST_F(CDemonGlobeBoxTest, ItReachesABoxWithinItsRadius) {
    EXPECT_TRUE(reaches({.x = 8.0F}, unturned_));
    EXPECT_FALSE(reaches({.x = 7.9F}, unturned_));
    EXPECT_FALSE(reaches({.x = 12.1F}, unturned_));
    EXPECT_FALSE(reaches({.x = 10.0F, .y = 2.1F}, unturned_));
    EXPECT_FALSE(reaches({.x = 10.0F, .y = -2.1F}, unturned_));
    EXPECT_FALSE(reaches({.x = 10.0F, .z = 2.1F}, unturned_));
    EXPECT_FALSE(reaches({.x = 10.0F, .z = -2.1F}, unturned_));
}

// The box is turned with its reference: one out along x from the origin takes in the globe until
// a quarter turn about z swings it to the side.
TEST_F(CDemonGlobeBoxTest, TheBoxTurnsWithItsReference) {
    common::CMatrix3x3f quarter;
    quarter.buildRotationMatrix({.z = std::numbers::pi_v<float> / 2.0F});
    const common::CVector3f near{.x = 9.5F, .y = -0.5F, .z = -0.5F};
    const common::CVector3f far{.x = 10.5F, .y = 0.5F, .z = 0.5F};
    EXPECT_TRUE(globe_.intersectAABB({}, unturned_, near, far));
    EXPECT_FALSE(globe_.intersectAABB({}, quarter, near, far));
}

// A globe of radius 4 at the origin with a whole light.
class CDemonGlobeLightTest : public ::testing::Test {
protected:
    static constexpr int kWhole = 0xffff;
    // One unit in 24.8 and a whole 16.16 normal.
    static constexpr int kUnit = 0x100;
    static constexpr int kOne = 0x10000;

    CDemonGlobeLightTest() {
        globe_.setIntensityMultiplier(kWhole);
        globe_.precomputeAttenuation(4.0F);
    }

    CDemonGlobe globe_;
};

// At its centre the whole light; halfway out, less by the squared distance; past it, none.
TEST_F(CDemonGlobeLightTest, ItsLightFallsWithTheSquaredDistance) {
    EXPECT_EQ(globe_.getAttenuationAtVertex({}, std::nullopt), kWhole);
    EXPECT_EQ(globe_.getAttenuationAtVertex({.x = 2 * kUnit}, std::nullopt), 49151);
    EXPECT_EQ(globe_.getAttenuationAtVertex({.y = 4 * kUnit}, std::nullopt), 0);
    EXPECT_EQ(globe_.getAttenuationAtVertex({.z = 5 * kUnit}, std::nullopt), 0);
}

// A hundredth of the light, which the rough reciprocal stays within.
constexpr double kNearLight = 491.0;

// A surface facing it takes the light by how squarely; one facing away takes none.
TEST_F(CDemonGlobeLightTest, ASurfaceTakesItsLightByHowSquarelyItFacesIt) {
    const common::CVector3i at{.z = 2 * kUnit};
    const int facing = globe_.getAttenuationAtVertex(at, common::CVector3i{.z = -kOne});
    EXPECT_NEAR(facing, 49151, kNearLight);
    EXPECT_EQ(globe_.getAttenuationAtVertex(at, common::CVector3i{.z = kOne}), 0);
    EXPECT_EQ(globe_.getAttenuationAtVertex(at, common::CVector3i{.x = kOne}), 0);
    const int slanted =
        globe_.getAttenuationAtVertex({.x = 2 * kUnit}, common::CVector3i{.x = -kOne / 2});
    EXPECT_NEAR(slanted, facing / 2.0, kNearLight);
}

// A corner of a polygon the clip hands back, at the pixel.
platform::SRenderVertex cornerAt(int x, int y) {
    platform::SRenderVertex vertex;
    vertex.projected_vertex = {.transformed_x = x,
                               .transformed_y = y,
                               .transformed_z = 0x1000,
                               .inv_z = 9,
                               .screen_x = x << 16,
                               .screen_y = y << 16};
    return vertex;
}

// A globe of radius 2 at 10 down z from the eye at the origin, each face it draws clipped to a
// triangle over eight rows.
class CDemonGlobeCoronaTest : public engine::CDemonRendererFixture {
protected:
    CDemonGlobeCoronaTest() {
        two_d_.setupViewportAndClipping(0, 0, 7, 7);
        clipped_ = {cornerAt(0, 0), cornerAt(8, 0), cornerAt(0, 8)};
        globe_.setPosition({.x = 0.0F, .y = 0.0F, .z = 10.0F});
        globe_.precomputeAttenuation(2.0F);
        outline_.depths.front() = 0;
    }

    void render() {
        globe_.renderCorona(demon_renderer_, special_, outline_,
                            [this](int scanline_y, const engine::SSoftwareEdge &,
                                   const engine::SSoftwareEdge &) { rows_.push_back(scanline_y); });
    }

    CDemonGlobe globe_;
    SCoronaOutline outline_;
    std::vector<int> rows_;
};

// From outside, each corner of the ball, at the globe's radius, is taken onto the screen from the
// globe's place, and each face whose plane, its distance times the radius, has the eye in front
// of it is drawn.
TEST_F(CDemonGlobeCoronaTest, FromOutsideTheBallsFacesTowardTheEyeAreDrawn) {
    render();
    constexpr std::int64_t kEyeZ = std::int64_t{-10} * 256;
    std::vector<std::vector<int>> facing;
    for (const SCoronaBallFace &face : kCoronaBallFaces) {
        const auto distance = static_cast<std::int64_t>(
            std::nearbyint(double{static_cast<float>(face.plane.d)} * 2.0));
        if (face.plane.c * kEyeZ > distance) {
            facing.emplace_back(face.corners.begin(),
                                face.corners.begin() +
                                    static_cast<std::ptrdiff_t>(face.corner_count));
        }
    }
    EXPECT_FALSE(facing.empty());
    EXPECT_LT(facing.size(), kCoronaBallFaces.size());
    EXPECT_EQ(geometry_clips_, facing);
    EXPECT_EQ(rows_.size(), facing.size() * 8);
    EXPECT_EQ(outline_.depths.front(), 0);
    for (const auto &[index, corner] :
         {std::pair{0, common::CVector3i{.y = 512}}, std::pair{25, common::CVector3i{.x = 512}},
          std::pair{34, common::CVector3i{.z = -512}}}) {
        platform::SProjectedVertex expected;
        special_.transformAndProjectPoint(expected, corner);
        const platform::SProjectedVertex &drawn =
            vertex_buffer_[static_cast<std::size_t>(index)].projected_vertex;
        EXPECT_EQ(drawn.transformed_x, expected.transformed_x) << index;
        EXPECT_EQ(drawn.transformed_y, expected.transformed_y) << index;
        EXPECT_EQ(drawn.transformed_z, expected.transformed_z) << index;
    }
}

// From within its radius, the whole display is its outline, and nothing is drawn.
TEST_F(CDemonGlobeCoronaTest, FromWithinTheWholeDisplayIsItsOutline) {
    globe_.setPosition({.x = 0.0F, .y = 1.0F, .z = 1.0F});
    render();
    EXPECT_THAT(outline_.depths, Each(SCoronaOutline::kFarthest));
    EXPECT_THAT(outline_.right_extents, Each(319));
    EXPECT_THAT(geometry_clips_, IsEmpty());
}

} // namespace
} // namespace nocturne::core
