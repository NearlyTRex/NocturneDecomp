#include "common/math/matrix3x3i.h"
#include "common/math/vector3f.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/savetext.h"
#include "core/gore/bloodpool.h"
#include "engine/package/gamecontent.h"
#include "platform/mrgltexturebasic.h"
#include "platform/rendervertex.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/firerenderfixture.h"
#include "tests/mocks/core/testclasses.h"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <format>
#include <set>
#include <span>
#include <string>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CBloodPool, IsConcrete) {
    static_assert(!std::is_abstract_v<CBloodPool>);
}

TEST(CBloodPool, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CBloodPool::setupRenderState),
                                 void (*)(engine::CDemonRenderer &)>);
    static_assert(std::is_same_v<decltype(&CBloodPool::render),
                                 void (CBloodPool::*)(const SActorRenderOwners &,
                                                      std::span<platform::SMRGLTextureBasic>,
                                                      const engine::SBlood &)>);
    static_assert(std::is_same_v<decltype(&CBloodPool::processAge), void (CBloodPool::*)(float)>);
    static_assert(
        std::is_same_v<decltype(&CBloodPool::init),
                       void (CBloodPool::*)(const common::CVector3f &, EBloodType, CActor &)>);
    static_assert(
        std::is_same_v<decltype(&CBloodPool::load), void (CBloodPool::*)(common::CTextScanner &)>);
    static_assert(
        std::is_same_v<decltype(&CBloodPool::save), void (CBloodPool::*)(CSaveText &) const>);
}

class CBloodPoolTest : public ::testing::Test {
protected:
    void load(const std::string &text) {
        common::CTextScanner scanner(text);
        pool_.load(scanner);
    }

    [[nodiscard]] std::string save() const {
        CSaveText text;
        pool_.save(text);
        return text.getText();
    }

    CTestClasses classes_;
    CBloodPool pool_;
};

// A tenth of a unit off it, so it shows.
TEST_F(CBloodPoolTest, ItLiesOnTheGroundUnderItsPlace) {
    classes_.getSet().setGround(2.0F, nullptr, {.y = 1.0F});
    pool_.init({.x = 1.0F, .y = 5.0F, .z = 3.0F}, EBloodType::kIchor, classes_.get());
    EXPECT_TRUE(common::isSameVector(pool_.getPosition(), {.x = 1.0F, .y = 2.1F, .z = 3.0F}));
    EXPECT_EQ(pool_.getBloodType(), EBloodType::kIchor);
    EXPECT_FALSE(pool_.isInBackdrop());
}

TEST_F(CBloodPoolTest, ItTakesOneOfFourShapes) {
    std::set<std::size_t> seen;
    for (int pool = 0; pool < 64; ++pool) {
        pool_.init({}, EBloodType::kRed, classes_.get());
        seen.insert(pool_.getShape());
    }
    EXPECT_EQ(seen, (std::set<std::size_t>{0, 1, 2, 3}));
}

TEST_F(CBloodPoolTest, ItSpreadsForThreeAndFiveEighthsSeconds) {
    pool_.init({}, EBloodType::kRed, classes_.get());
    pool_.processAge(3.0F);
    EXPECT_EQ(pool_.getAge(), 3.0F);
    pool_.processAge(3.0F);
    EXPECT_EQ(pool_.getAge(), 3.625F);
}

// BW3's fourth number on the first line is passed over.
TEST_F(CBloodPoolTest, ItIsReadFromThreeLines) {
    load("1,2,3,77\n1,1\n2,0.5,256,512,768\n");
    EXPECT_TRUE(common::isSameVector(pool_.getPosition(), {.x = 1.0F, .y = 2.0F, .z = 3.0F}));
    EXPECT_TRUE(pool_.isInBackdrop());
    EXPECT_EQ(pool_.getBloodType(), EBloodType::kIchor);
    EXPECT_EQ(pool_.getShape(), 2U);
    EXPECT_EQ(pool_.getAge(), 0.5F);
}

TEST_F(CBloodPoolTest, AShapeOrAnAgeItCantHaveIsTheNearestItCan) {
    load("1,2,3\n0,0\n9,50,0,0,0\n");
    EXPECT_EQ(pool_.getShape(), 3U);
    EXPECT_EQ(pool_.getAge(), 3.625F);
    load("1,2,3\n0,0\n-1,-50,0,0,0\n");
    EXPECT_EQ(pool_.getShape(), 0U);
    EXPECT_EQ(pool_.getAge(), 0.0F);
}

TEST_F(CBloodPoolTest, SavedItReadsBackAsItWas) {
    classes_.getSet().setGround(0.4F, nullptr, {.y = 1.0F});
    pool_.init({.x = 1.5F, .z = 3.0F}, EBloodType::kIchor, classes_.get());
    pool_.processAge(0.25F);
    const std::string saved = save();
    EXPECT_EQ(saved, std::format("1.500000,0.500000,3.000000\n0,1\n{},0.250000,384,128,768\n",
                                 pool_.getShape()));
    load(saved);
    EXPECT_EQ(save(), saved);
}

// A pool on the ground a unit below the camera.
class CBloodPoolRenderTest : public CFireRenderFixture {
protected:
    static constexpr int kBlendedFlags = 0x267;

    CBloodPoolRenderTest() {
        for (std::size_t shape = 0; shape < CBloodPool::kShapeCount; ++shape) {
            for (std::size_t frame = 0; frame < CBloodPool::kFrameCount; ++frame) {
                const std::string name = std::format("P{}-{}.RAW", shape, frame);
                frames_.at((shape * CBloodPool::kFrameCount) + frame).texture_name = name;
                givenTexture(name);
            }
        }
        classes_.getSet().setGround(-1.1F, nullptr, {.y = 1.0F});
        pool_.init({.z = 4.0F}, EBloodType::kRed, classes_.get());
        CBloodPool::setupRenderState(demon_renderer_);
    }

    void render() {
        pool_.render(render_owners_, frames_, {});
    }

    std::array<platform::SMRGLTextureBasic, CBloodPool::kShapeCount * CBloodPool::kFrameCount>
        frames_;
    CBloodPool pool_;
};

TEST_F(CBloodPoolRenderTest, ItIsASolidSquareOnTheGround) {
    const common::CMatrix3x3i before = matrix_.getTransformMatrix();
    render();
    ASSERT_EQ(drawn_.size(), 1U);
    const SDrawnPolygon &drawn = drawn_.front();
    EXPECT_EQ(drawn.render_flags, kBlendedFlags);
    EXPECT_EQ(drawn.alpha, 0xff);
    EXPECT_NEAR(getWidth(drawn), 682, 1);
    for (const platform::SRenderVertex &corner : drawn.corners) {
        EXPECT_NEAR(corner.projected_vertex.transformed_y, -256, 1);
        EXPECT_EQ(corner.r, 0x2000);
        EXPECT_EQ(corner.g, 0);
        EXPECT_EQ(corner.b, 0);
    }
    EXPECT_EQ(matrix_.getTransformMatrix(), before);
}

// Eight a second; in the backdrop once past the last.
TEST_F(CBloodPoolRenderTest, ItSpreadsThroughItsFrames) {
    render();
    pool_.processAge(3.5F);
    render();
    EXPECT_FALSE(pool_.isInBackdrop());
    pool_.processAge(0.125F);
    render();
    EXPECT_TRUE(pool_.isInBackdrop());
    ASSERT_EQ(drawn_.size(), 3U);
    EXPECT_EQ(drawn_[0].texture, std::format("P{}-0.RAW", pool_.getShape()));
    EXPECT_EQ(drawn_[1].texture, std::format("P{}-28.RAW", pool_.getShape()));
    EXPECT_EQ(drawn_[2].texture, std::format("P{}-28.RAW", pool_.getShape()));
}

// One that takes a finished one's place starts over.
TEST_F(CBloodPoolRenderTest, MadeAgainItIsDueInTheBackdropAgain) {
    pool_.processAge(4.0F);
    render();
    ASSERT_TRUE(pool_.isInBackdrop());
    pool_.init({.z = 4.0F}, EBloodType::kRed, classes_.get());
    EXPECT_FALSE(pool_.isInBackdrop());
    EXPECT_EQ(pool_.getAge(), 0.0F);
}

} // namespace
} // namespace nocturne::core
