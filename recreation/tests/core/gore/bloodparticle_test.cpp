#include "common/math/fixed.h"
#include "common/math/matrix3x3i.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/gore/bloodparticle.h"
#include "platform/mrgltexturebasic.h"
#include "platform/rendervertex.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/firerenderfixture.h"
#include "tests/mocks/core/testclasses.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <set>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CBloodParticle, DerivesFromCParticle) {
    static_assert(std::is_base_of_v<CParticle, CBloodParticle>);
}

TEST(CBloodParticle, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CBloodParticle>);
}

TEST(CBloodParticle, IsConcrete) {
    static_assert(!std::is_abstract_v<CBloodParticle>);
}

TEST(CBloodParticle, Constructors) {
    static_assert(std::is_constructible_v<CBloodParticle>);
}

TEST(CBloodParticle, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CBloodParticle::fill),
                                 void (CBloodParticle::*)(const SBloodDrop &, CActor &)>);
    static_assert(std::is_same_v<decltype(&CBloodParticle::render),
                                 void (CBloodParticle::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CBloodParticle::onCollision),
                                 bool (CBloodParticle::*)(const common::CVector3f &, CActor &)>);
}

// A drop of ichor at a place, whose landing is told to the gore effects.
class CBloodParticleTest : public ::testing::Test {
protected:
    CBloodParticleTest() {
        drop_.setup(kPlace, common::CVector3f{}, classes_.get());
        drop_.fill({.blood_type = EBloodType::kIchor, .color = {}}, classes_.get());
    }

    static constexpr common::CVector3f kPlace{.x = 1.0F, .y = 2.0F, .z = 3.0F};
    CTestClasses classes_;
    CBloodParticle drop_;
};

TEST_F(CBloodParticleTest, OnTheGroundItLeavesASplatThere) {
    EXPECT_CALL(classes_.getGoreEffects(),
                createGroundBloodSplat(
                    ::testing::Truly([](const common::CVector3f &at) { return at.equals(kPlace); }),
                    EBloodType::kIchor));
    EXPECT_CALL(classes_.getGoreEffects(), createWallBloodSplat).Times(0);
    EXPECT_TRUE(drop_.onCollision({.y = 0.95F}, classes_.get()));
}

// A normal rising nine tenths or less is a wall's.
TEST_F(CBloodParticleTest, OnAWallItsSplatFacesOutOfIt) {
    constexpr common::CVector3f kSlope{.y = 0.85F, .z = 0.5F};
    EXPECT_CALL(classes_.getGoreEffects(), createGroundBloodSplat).Times(0);
    EXPECT_CALL(classes_.getGoreEffects(),
                createWallBloodSplat(
                    ::testing::Truly([](const common::CVector3f &at) { return at.equals(kPlace); }),
                    ::testing::Truly([kSlope](const common::CVector3f &normal) {
                        return normal.equals(kSlope);
                    }),
                    EBloodType::kIchor));
    EXPECT_TRUE(drop_.onCollision(kSlope, classes_.get()));
}

// A drop flying across the view, in light a quarter of full.
class CBloodParticleRenderTest : public CFireRenderFixture {
protected:
    static constexpr int kPictureStep = 0x400000;

    CBloodParticleRenderTest() {
        givenTexture("BGLOB.RAW");
        set_.setQuickLighting(true);
        set_.setLightDirection({});
        set_.setAmbientBaseQuick(0x4000);
        drop_.setup(kInView, common::CVector3f{.x = 10.0F}, classes_.get());
    }

    void fill() {
        drop_.fill({.color = {.r = 0x10000, .g = 0x8000}, .texture = &texture_}, classes_.get());
    }

    platform::SMRGLTextureBasic texture_{.texture_name = "BGLOB.RAW"};
    CBloodParticle drop_;
};

// A fifth of a unit across, each square after it seven tenths the one before.
TEST_F(CBloodParticleRenderTest, ItIsDrawnWithAShrinkingTail) {
    fill();
    const common::CMatrix3x3i before = matrix_.getTransformMatrix();
    drop_.render(render_owners_);
    ASSERT_EQ(drawn_.size(), 4U);
    for (const SDrawnPolygon &square : drawn_) {
        EXPECT_EQ(square.texture, "BGLOB.RAW");
        EXPECT_EQ(square.alpha, 0xff);
    }
    EXPECT_NEAR(getWidth(drawn_[0]), 51, 2);
    EXPECT_NEAR(getWidth(drawn_[1]), 36, 2);
    EXPECT_NEAR(getWidth(drawn_[2]), 25, 2);
    EXPECT_NEAR(getWidth(drawn_[3]), 17, 2);
    EXPECT_LT(drawn_[1].corners.at(0).projected_vertex.transformed_x,
              drawn_[0].corners.at(0).projected_vertex.transformed_x);
    EXPECT_EQ(matrix_.getTransformMatrix(), before);
}

TEST_F(CBloodParticleRenderTest, ItsColourScalesTheLightWhereItIs) {
    fill();
    drop_.render(render_owners_);
    set_.setAmbientBaseQuick(0x8000);
    drop_.render(render_owners_);
    ASSERT_EQ(drawn_.size(), 8U);
    for (const platform::SRenderVertex &corner : drawn_[0].corners) {
        EXPECT_GT(corner.r, 0);
        EXPECT_EQ(corner.g, common::fixedMultiply(corner.r, 0x8000));
        EXPECT_EQ(corner.b, 0);
    }
    EXPECT_LT(drawn_[0].corners[0].r, drawn_[4].corners[0].r);
}

// The sixteen are four by four, each drawn upside down within its border.
TEST_F(CBloodParticleRenderTest, EachOfItsPicturesIsASixteenthOfTheTexture) {
    std::set<int> seen;
    for (int drop = 0; drop < 256; ++drop) {
        fill();
        drawn_.clear();
        drop_.render(render_owners_);
        ASSERT_EQ(drawn_.size(), 4U);
        const int picture = drop_.getPictureIndex();
        seen.insert(picture);
        const int left = (picture % 4) * kPictureStep;
        const int top = (picture / 4) * kPictureStep;
        EXPECT_EQ(drawn_[0].corners.at(0).u, left + 0x80000);
        EXPECT_EQ(drawn_[0].corners.at(0).v, top + 0x80000);
        EXPECT_EQ(drawn_[0].corners.at(2).u, left + 0x380000);
        EXPECT_EQ(drawn_[0].corners.at(2).v, top + 0x380000);
    }
    EXPECT_EQ(seen.size(), 16U);
}

TEST_F(CBloodParticleRenderTest, TheFogThinsAllOfItAsMuchAsItsHead) {
    fill();
    camera_.fog = 0x8000;
    drop_.render(render_owners_);
    ASSERT_EQ(drawn_.size(), 4U);
    for (const SDrawnPolygon &square : drawn_) {
        EXPECT_EQ(square.alpha, 0x7f);
    }
    for (const common::CVector3f &at : camera_.fogged_at) {
        EXPECT_TRUE(common::isSameVector(at, kInView));
    }
}

TEST_F(CBloodParticleRenderTest, UnfilledOrOffTheScreenNoneOfItShows) {
    drop_.render(render_owners_);
    fill();
    drop_.setup({.z = -2.0F}, common::CVector3f{}, classes_.get());
    drop_.render(render_owners_);
    EXPECT_TRUE(drawn_.empty());
}

// The depth buffer hides what of it is behind something, where a spark goes out whole.
TEST_F(CBloodParticleRenderTest, WithItsMiddleHiddenItIsStillDrawn) {
    fill();
    hideEverything();
    drop_.render(render_owners_);
    EXPECT_EQ(drawn_.size(), 4U);
}

} // namespace
} // namespace nocturne::core
