#include "common/math/matrix3x3i.h"
#include "common/math/vector3f.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/savetext.h"
#include "core/gore/bloodsplat.h"
#include "engine/package/gamecontent.h"
#include "platform/mrgltexturebasic.h"
#include "platform/rendervertex.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/firerenderfixture.h"
#include "tests/mocks/core/testclasses.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstdlib>
#include <format>
#include <numbers>
#include <set>
#include <string>
#include <type_traits>

namespace nocturne::core {
namespace {

constexpr float kQuarterTurn = std::numbers::pi_v<float> / 2.0F;

TEST(CBloodSplat, IsConcrete) {
    static_assert(!std::is_abstract_v<CBloodSplat>);
}

TEST(CBloodSplat, PublicInterface) {
    static_assert(
        std::is_same_v<decltype(&CBloodSplat::initGroundSplat),
                       void (CBloodSplat::*)(const common::CVector3f &, EBloodType, CActor &)>);
    static_assert(
        std::is_same_v<decltype(&CBloodSplat::initWallSplat),
                       void (CBloodSplat::*)(const common::CVector3f &, const common::CVector3f &,
                                             EBloodType, CActor &)>);
    static_assert(std::is_same_v<decltype(&CBloodSplat::setupRenderState),
                                 void (*)(engine::CDemonRenderer &, int)>);
    static_assert(
        std::is_same_v<decltype(&CBloodSplat::render),
                       void (CBloodSplat::*)(const SActorRenderOwners &, const SSplatTextures &,
                                             const engine::SBlood &)>);
    static_assert(std::is_same_v<decltype(&CBloodSplat::processAge), void (CBloodSplat::*)(float)>);
    static_assert(std::is_same_v<decltype(&CBloodSplat::load),
                                 void (CBloodSplat::*)(common::CTextScanner &)>);
    static_assert(
        std::is_same_v<decltype(&CBloodSplat::save), void (CBloodSplat::*)(CSaveText &) const>);
}

class CBloodSplatTest : public ::testing::Test {
protected:
    void load(const std::string &text) {
        common::CTextScanner scanner(text);
        splat_.load(scanner);
    }

    [[nodiscard]] std::string save() const {
        CSaveText text;
        splat_.save(text);
        return text.getText();
    }

    CTestClasses classes_;
    CBloodSplat splat_;
};

TEST_F(CBloodSplatTest, OnTheGroundItLiesFlat) {
    splat_.initGroundSplat({.x = 1.0F, .y = 2.0F, .z = 3.0F}, EBloodType::kIchor, classes_.get());
    EXPECT_FALSE(splat_.isOnWall());
    EXPECT_EQ(splat_.getBloodType(), EBloodType::kIchor);
    EXPECT_TRUE(common::isSameVector(splat_.getPosition(), {.x = 1.0F, .y = 2.0F, .z = 3.0F}));
    EXPECT_TRUE(common::isSameVector(splat_.getRotation(), {}));
    EXPECT_FALSE(splat_.isInBackdrop());
}

TEST_F(CBloodSplatTest, OnAWallItFacesOutOfIt) {
    splat_.initWallSplat({}, {.x = 1.0F}, EBloodType::kRed, classes_.get());
    EXPECT_TRUE(splat_.isOnWall());
    EXPECT_FLOAT_EQ(splat_.getRotation().x, 0.0F);
    EXPECT_FLOAT_EQ(splat_.getRotation().y, kQuarterTurn);
}

TEST_F(CBloodSplatTest, ItTakesOneOfFourShapes) {
    std::set<std::size_t> seen;
    for (int splat = 0; splat < 64; ++splat) {
        splat_.initGroundSplat({}, EBloodType::kRed, classes_.get());
        seen.insert(splat_.getShape());
    }
    EXPECT_EQ(seen, (std::set<std::size_t>{0, 1, 2, 3}));
}

TEST_F(CBloodSplatTest, ItRunsForTwoSeconds) {
    splat_.initWallSplat({}, {.z = 1.0F}, EBloodType::kRed, classes_.get());
    EXPECT_EQ(splat_.getAge(), 0.0F);
    splat_.processAge(1.5F);
    EXPECT_EQ(splat_.getAge(), 1.5F);
    splat_.processAge(1.5F);
    EXPECT_EQ(splat_.getAge(), 2.0F);
}

// The turn about z comes before the one about y. BW3's fourth number on the first line is passed
// over.
TEST_F(CBloodSplatTest, ItIsReadFromFourLines) {
    load("1,2,3,77\n1,1,1\n0.25,0.75,0.5\n2,256,512,768,0,0,-65536\n");
    EXPECT_TRUE(splat_.isOnWall());
    EXPECT_EQ(splat_.getBloodType(), EBloodType::kIchor);
    EXPECT_TRUE(splat_.isInBackdrop());
    EXPECT_TRUE(common::isSameVector(splat_.getPosition(), {.x = 1.0F, .y = 2.0F, .z = 3.0F}));
    EXPECT_TRUE(common::isSameVector(splat_.getRotation(), {.x = 0.25F, .y = 0.5F, .z = 0.75F}));
    EXPECT_EQ(splat_.getShape(), 2U);
}

// A save says nothing of its age.
TEST_F(CBloodSplatTest, OneReadHasRunAllTheWay) {
    load("1,2,3\n1,0,0\n0,0,0\n0,256,512,768,0,0,65536\n");
    EXPECT_EQ(splat_.getAge(), 2.0F);
    EXPECT_FALSE(splat_.isInBackdrop());
}

TEST_F(CBloodSplatTest, AShapeThereIsNoneOfIsTheNearestThereIs) {
    load("1,2,3\n0,0,0\n0,0,0\n9,0,0,0,0,0,0\n");
    EXPECT_EQ(splat_.getShape(), 3U);
    load("1,2,3\n0,0,0\n0,0,0\n-1,0,0,0,0,0,0\n");
    EXPECT_EQ(splat_.getShape(), 0U);
}

TEST_F(CBloodSplatTest, SavedItReadsBackAsItWas) {
    splat_.initWallSplat({.x = 1.5F, .y = 2.0F, .z = 3.0F}, {.z = -1.0F}, EBloodType::kIchor,
                         classes_.get());
    const std::string saved = save();
    EXPECT_EQ(saved, std::format("1.500000,2.000000,3.000000\n1,1,0\n"
                                 "-0.000000,0.000000,3.141593\n{},384,512,768,0,0,-65536\n",
                                 splat_.getShape()));
    load(saved);
    EXPECT_EQ(save(), saved);
}

// Splats in view: on the ground a unit below the camera, and on a wall facing it.
class CBloodSplatRenderTest : public CFireRenderFixture {
protected:
    static constexpr int kBlendedFlags = 0x267;
    static constexpr common::CVector3f kOnGround{.y = -1.0F, .z = 4.0F};
    static constexpr common::CVector3f kTowardCamera{.z = -1.0F};

    CBloodSplatRenderTest() {
        for (std::size_t shape = 0; shape < CBloodSplat::kShapeCount; ++shape) {
            name(ground_.at(shape), std::format("G{}.RAW", shape));
            for (std::size_t frame = 0; frame < CBloodSplat::kFrameCount; ++frame) {
                name(wall_frames_.at((shape * CBloodSplat::kFrameCount) + frame),
                     std::format("W{}-{}.RAW", shape, frame));
            }
        }
        CBloodSplat::setupRenderState(demon_renderer_, 0x8000);
    }

    void name(platform::SMRGLTextureBasic &texture, const std::string &texture_name) {
        texture.texture_name = texture_name;
        givenTexture(texture_name);
    }

    void render() {
        splat_.render(render_owners_, {.ground = ground_, .wall_frames = wall_frames_},
                      {.ichor_colour = {1, 2, 3}});
    }

    std::array<platform::SMRGLTextureBasic, CBloodSplat::kShapeCount> ground_;
    std::array<platform::SMRGLTextureBasic, CBloodSplat::kShapeCount * CBloodSplat::kFrameCount>
        wall_frames_;
    CBloodSplat splat_;
};

TEST_F(CBloodSplatRenderTest, OnTheGroundItIsAUnitSquareInTheBackdropAtOnce) {
    splat_.initGroundSplat(kOnGround, EBloodType::kRed, classes_.get());
    const common::CMatrix3x3i before = matrix_.getTransformMatrix();
    render();
    ASSERT_EQ(drawn_.size(), 1U);
    const SDrawnPolygon &drawn = drawn_.front();
    EXPECT_EQ(drawn.texture, std::format("G{}.RAW", splat_.getShape()));
    EXPECT_EQ(drawn.render_flags, kBlendedFlags);
    EXPECT_EQ(drawn.alpha, 0x80);
    EXPECT_EQ(getWidth(drawn), 256);
    EXPECT_EQ(drawn.corners.at(0).projected_vertex.transformed_z, 896);
    EXPECT_EQ(drawn.corners.at(2).projected_vertex.transformed_z, 1152);
    for (const platform::SRenderVertex &corner : drawn.corners) {
        EXPECT_EQ(corner.projected_vertex.transformed_y, -256);
        EXPECT_EQ(corner.r, 0x2000);
        EXPECT_EQ(corner.g, 0);
        EXPECT_EQ(corner.b, 0);
    }
    EXPECT_TRUE(splat_.isInBackdrop());
    EXPECT_EQ(matrix_.getTransformMatrix(), before);
}

TEST_F(CBloodSplatRenderTest, OnAWallItIsAUnitSquareInItsPlane) {
    splat_.initWallSplat(kInView, kTowardCamera, EBloodType::kIchor, classes_.get());
    const common::CMatrix3x3i before = matrix_.getTransformMatrix();
    render();
    ASSERT_EQ(drawn_.size(), 1U);
    EXPECT_NEAR(std::abs(getWidth(drawn_.front())), 256, 1);
    for (const platform::SRenderVertex &corner : drawn_.front().corners) {
        EXPECT_NEAR(corner.projected_vertex.transformed_z, 512, 1);
        EXPECT_EQ(corner.r, 1);
        EXPECT_EQ(corner.g, 2);
        EXPECT_EQ(corner.b, 3);
    }
    EXPECT_EQ(matrix_.getTransformMatrix(), before);
}

// From its fifth frame, eight a second; in the backdrop once past the last.
TEST_F(CBloodSplatRenderTest, OnAWallItRunsThroughItsFrames) {
    splat_.initWallSplat(kInView, kTowardCamera, EBloodType::kRed, classes_.get());
    render();
    splat_.processAge(1.25F);
    render();
    splat_.processAge(0.125F);
    render();
    EXPECT_FALSE(splat_.isInBackdrop());
    splat_.processAge(0.125F);
    render();
    EXPECT_TRUE(splat_.isInBackdrop());
    ASSERT_EQ(drawn_.size(), 4U);
    EXPECT_EQ(drawn_[0].texture, std::format("W{}-4.RAW", splat_.getShape()));
    EXPECT_EQ(drawn_[1].texture, std::format("W{}-14.RAW", splat_.getShape()));
    EXPECT_EQ(drawn_[2].texture, std::format("W{}-15.RAW", splat_.getShape()));
    EXPECT_EQ(drawn_[3].texture, std::format("W{}-15.RAW", splat_.getShape()));
}

TEST_F(CBloodSplatRenderTest, MadeAgainItIsDueInTheBackdropAgain) {
    splat_.initGroundSplat(kOnGround, EBloodType::kRed, classes_.get());
    render();
    ASSERT_TRUE(splat_.isInBackdrop());
    splat_.initWallSplat(kInView, kTowardCamera, EBloodType::kRed, classes_.get());
    EXPECT_FALSE(splat_.isInBackdrop());
}

} // namespace
} // namespace nocturne::core
