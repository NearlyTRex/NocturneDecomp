#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/box/boundingbox3d.h"
#include "core/flies/flies.h"
#include "core/location.h"
#include "engine/2d/2d.h"
#include "platform/rendervertex.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/firerenderfixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <memory>
#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CFlies, DerivesFromCDemonActor) {
    static_assert(std::is_base_of_v<CDemonActor, CFlies>);
}

TEST(CFlies, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CFlies>);
}

TEST(CFlies, IsConcrete) {
    static_assert(!std::is_abstract_v<CFlies>);
}

TEST(CFlies, Constructors) {
    static_assert(std::is_constructible_v<CFlies, CActor &>);
}

TEST(CFlies, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CFlies::setup), void (CFlies::*)()>);
    static_assert(std::is_same_v<decltype(&CFlies::process), void (CFlies::*)(float)>);
    static_assert(std::is_same_v<decltype(&CFlies::renderOpaque),
                                 int (CFlies::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CFlies::getBoundingBox),
                                 CBoundingBox3D *(CFlies::*)(CBoundingBox3D *)>);
    static_assert(std::is_same_v<decltype(&CFlies::getCollisionType),
                                 ECollisionType (CFlies::*)(SCollisionInfo *)>);
    static_assert(std::is_same_v<decltype(&CFlies::getActorType),
                                 const CDemonActorType &(CFlies::*)() const>);
    static_assert(std::is_same_v<decltype(&CFlies::archive), void (CFlies::*)(CActorArchive &)>);
    static_assert(std::is_same_v<decltype(&CFlies::gatherAbout),
                                 void (CFlies::*)(CDemonActor &, int, float)>);
    static_assert(
        std::is_same_v<decltype(&CFlies::forgetActor), void (CFlies::*)(const CDemonActor &)>);
}

TEST(CFlies, ItsRecordIsVersion3UnderCDemonActor) {
    EXPECT_EQ(CFlies::kType.class_name, "CFlies");
    EXPECT_EQ(CFlies::kType.parent_type, &CDemonActor::kType);
    EXPECT_EQ(CFlies::kType.latest_version, 3);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> made = CFlies::kType.factory_func(classes.get());
    EXPECT_EQ(&made->getActorType(), &CFlies::kType);
}

// A swarm of its own, and an actor in play for one to follow.
class CFliesTest : public ::testing::Test {
protected:
    CFliesTest() {
        followed_.setLifecycleState(EActorLifecycleState::kCreated);
    }

    CTestClasses classes_;
    CFlies flies_{classes_.get()};
    CTestActor followed_{kTestLeafType};
};

TEST_F(CFliesTest, ThereAreTwentyFollowingNothingInABoxFiveAcross) {
    EXPECT_EQ(flies_.getFlyCount(), 20U);
    EXPECT_EQ(flies_.getFollowedActor(), nullptr);
    CBoundingBox3D box;
    EXPECT_EQ(flies_.getBoundingBox(&box), &box);
    EXPECT_TRUE(common::isSameVector(box.min, {.x = -2.5F, .z = -2.5F}));
    EXPECT_TRUE(common::isSameVector(box.max, {.x = 2.5F, .y = 5.0F, .z = 2.5F}));
}

TEST_F(CFliesTest, NothingMeetsThem) {
    SCollisionInfo info;
    EXPECT_EQ(flies_.getCollisionType(&info), ECollisionType::kNone);
}

// A fly's points are 1 to 4 from one another, so it is never far out of the box.
TEST_F(CFliesTest, TheyFlyAboutTheBox) {
    flies_.setup();
    const common::CVector3f first = flies_.getFlyPosition(0);
    for (int frame = 0; frame < 200; ++frame) {
        flies_.process(0.1F);
        for (std::size_t fly = 0; fly < flies_.getFlyCount(); ++fly) {
            const common::CVector3f at = flies_.getFlyPosition(fly);
            EXPECT_LT(at.length(), 12.0F);
        }
    }
    EXPECT_FALSE(common::isSameVector(flies_.getFlyPosition(0), first));
    EXPECT_EQ(flies_.getFlyCount(), 20U);
}

// Two points a second, so a tenth of a second takes a fly at most a fifth of the way.
TEST_F(CFliesTest, AFlyGoesOnFromWhereItWas) {
    flies_.setup();
    for (int frame = 0; frame < 100; ++frame) {
        const common::CVector3f was = flies_.getFlyPosition(0);
        flies_.process(0.001F);
        const common::CVector3f is = flies_.getFlyPosition(0);
        EXPECT_NEAR(is.x, was.x, 0.1F);
        EXPECT_NEAR(is.y, was.y, 0.1F);
        EXPECT_NEAR(is.z, was.z, 0.1F);
    }
}

TEST_F(CFliesTest, TheyGatherAboutAnActorOneAtATime) {
    followed_.setLocation({.position = {.x = 5.0F}, .area_id = 2});
    flies_.gatherAbout(followed_, 2, 60.0F);
    EXPECT_EQ(flies_.getFollowedActor(), &followed_);
    EXPECT_EQ(flies_.getLocation().area_id, 2);
    EXPECT_EQ(flies_.getFlyCount(), 0U);
    flies_.setup();
    flies_.process(0.5F);
    EXPECT_EQ(flies_.getFlyCount(), 1U);
    flies_.process(0.5F);
    EXPECT_EQ(flies_.getFlyCount(), 1U);
    flies_.process(0.5F);
    EXPECT_EQ(flies_.getFlyCount(), 2U);
    flies_.process(5.0F);
    EXPECT_EQ(flies_.getFlyCount(), 2U);
}

TEST_F(CFliesTest, NoMoreThanTwoHundredGather) {
    flies_.gatherAbout(followed_, 500, 60.0F);
    for (int second = 0; second < 210; ++second) {
        flies_.process(1.0F);
    }
    EXPECT_EQ(flies_.getFlyCount(), CFlies::kMaxFlies);
}

// The swarm is where the actor is at once, each fly half as far behind.
TEST_F(CFliesTest, TheyTrailTheActorTheyFollow) {
    flies_.updateOrientationMatrix();
    flies_.gatherAbout(followed_, 1, 60.0F);
    flies_.process(0.0F);
    const common::CVector3f was = flies_.getFlyPosition(0);
    flies_.process(0.0F);
    EXPECT_TRUE(common::isSameVector(flies_.getFlyPosition(0), was));
    followed_.setLocation({.position = {.x = 4.0F, .y = 2.0F, .z = -8.0F}});
    flies_.process(0.0F);
    EXPECT_TRUE(
        common::isSameVector(flies_.getLocation().position, followed_.getLocation().position));
    const common::CVector3f is = flies_.getFlyPosition(0);
    EXPECT_NEAR(is.x, was.x - 2.0F, 0.001F);
    EXPECT_NEAR(is.y, was.y - 1.0F, 0.001F);
    EXPECT_NEAR(is.z, was.z + 4.0F, 0.001F);
}

TEST_F(CFliesTest, TheyGoWithTheActorTheyFollow) {
    flies_.setLifecycleState(EActorLifecycleState::kCreated);
    flies_.gatherAbout(followed_, 1, 60.0F);
    flies_.process(0.1F);
    EXPECT_EQ(flies_.getLifecycleState(), EActorLifecycleState::kCreated);
    followed_.setLifecycleState(EActorLifecycleState::kDestroyed);
    flies_.process(0.1F);
    EXPECT_EQ(flies_.getLifecycleState(), EActorLifecycleState::kDestroyed);
}

TEST_F(CFliesTest, OnlyTheActorTheyFollowIsForgotten) {
    const CTestActor other(kTestLeafType);
    flies_.gatherAbout(followed_, 1, 60.0F);
    flies_.forgetActor(other);
    EXPECT_EQ(flies_.getFollowedActor(), &followed_);
    flies_.forgetActor(followed_);
    EXPECT_EQ(flies_.getFollowedActor(), nullptr);
}

// Read from a file with the class's fields in the version given.
class CFliesArchiveTest : public CFliesTest {
protected:
    CFliesArchiveTest() {
        followed_.setActorName("Body");
    }

    void read(int version, std::string_view fields) {
        CTestFieldsArchive archive(flies_, CFlies::kType, version, fields);
        archive.addActor(followed_);
        flies_.archive(archive.get());
        EXPECT_TRUE(archive.isFinished());
    }
};

TEST_F(CFliesArchiveTest, TheFirstVersionHeldTheirCountAlone) {
    read(1, "7\n");
    EXPECT_EQ(flies_.getFlyCount(), 7U);
    EXPECT_EQ(flies_.getFollowedActor(), nullptr);
}

TEST_F(CFliesArchiveTest, TheSecondAddsWhomTheyFollowAndTheThirdTheirBox) {
    read(2, "3\n\"Body\"\n4\n0.5\n");
    EXPECT_EQ(flies_.getFollowedActor(), &followed_);
    flies_.process(0.1F);
    EXPECT_EQ(flies_.getFlyCount(), 4U);
    read(3, "3\n\"Body\"\n4\n0.5\n2,4,6\n");
    CBoundingBox3D box;
    flies_.getBoundingBox(&box);
    EXPECT_TRUE(common::isSameVector(box.max, {.x = 1.0F, .y = 4.0F, .z = 3.0F}));
}

TEST_F(CFliesArchiveTest, InABoxOfNoSizeTheyKeepStill) {
    read(3, "3\n\"\"\n0\n0\n0,0,0\n");
    flies_.setup();
    flies_.process(0.1F);
    EXPECT_TRUE(common::isSameVector(flies_.getFlyPosition(0), {}));
}

TEST_F(CFliesArchiveTest, ACountOutOfRangeIsKeptInIt) {
    read(1, "5000\n");
    EXPECT_EQ(flies_.getFlyCount(), CFlies::kMaxFlies);
    read(1, "-1\n");
    EXPECT_EQ(flies_.getFlyCount(), 0U);
}

// Two hundred flies about a box a unit across, just ahead of the camera, so that some are off the
// screen.
class CFliesRenderTest : public CFireRenderFixture {
protected:
    CFliesRenderTest() {
        givenTexture("BBWHITE.RAW");
        CTestFieldsArchive archive(flies_, CFlies::kType, 3, "200\n\"\"\n0\n0\n1,1,1\n");
        flies_.archive(archive.get());
        flies_.setup();
        flies_.setLocation({.position = {.y = -0.5F, .z = 1.0F}});
    }

    CFlies flies_{classes_.get()};
};

TEST_F(CFliesRenderTest, EachIsAPixelAsClearAsTheFog) {
    camera_.fog = 0x4000;
    EXPECT_EQ(flies_.renderOpaque(render_owners_), 1);
    ASSERT_FALSE(drawn_.empty());
    for (const SDrawnPolygon &fly : drawn_) {
        ASSERT_EQ(fly.corners.size(), 3U);
        EXPECT_EQ(fly.texture, "BBWHITE.RAW");
        const platform::SRenderVertex &corner = fly.corners[0];
        EXPECT_EQ(corner.a, kFull - camera_.fog);
        EXPECT_EQ(corner.r, 0);
        EXPECT_EQ(corner.projected_vertex.screen_x % 0x10000, 0);
        EXPECT_EQ(fly.corners[1].projected_vertex.screen_x - corner.projected_vertex.screen_x,
                  0x10000);
        EXPECT_EQ(fly.corners[2].projected_vertex.screen_y - corner.projected_vertex.screen_y,
                  0x10000);
    }
}

TEST_F(CFliesRenderTest, ThoseOffTheScreenAreNotDrawn) {
    EXPECT_EQ(flies_.renderOpaque(render_owners_), 1);
    EXPECT_GT(drawn_.size(), 0U);
    EXPECT_LT(drawn_.size(), flies_.getFlyCount());
}

// Nor those past the right or the bottom of what is drawn to.
TEST_F(CFliesRenderTest, ThoseOutsideTheClipAreNotDrawn) {
    constexpr int kScreenOne = 0x10000;
    static_cast<void>(flies_.renderOpaque(render_owners_));
    const std::size_t on_screen = drawn_.size();
    drawn_.clear();
    engine::SClipRect clip = two_d_.getClipRect();
    clip.right /= 2;
    two_d_.setClipRect(clip);
    static_cast<void>(flies_.renderOpaque(render_owners_));
    const std::size_t on_left = drawn_.size();
    EXPECT_LT(on_left, on_screen);
    for (const SDrawnPolygon &fly : drawn_) {
        EXPECT_LE(fly.corners.at(1).projected_vertex.screen_x, clip.right * kScreenOne);
    }
    drawn_.clear();
    clip.bottom /= 2;
    two_d_.setClipRect(clip);
    static_cast<void>(flies_.renderOpaque(render_owners_));
    EXPECT_LT(drawn_.size(), on_left);
    for (const SDrawnPolygon &fly : drawn_) {
        EXPECT_LE(fly.corners.at(2).projected_vertex.screen_y, clip.bottom * kScreenOne);
    }
}

TEST_F(CFliesRenderTest, OutOfViewTheyStandStill) {
    flies_.setLocation({.position = {.z = -20.0F}});
    EXPECT_EQ(flies_.renderOpaque(render_owners_), 0);
    EXPECT_TRUE(drawn_.empty());
    const common::CVector3f was = flies_.getFlyPosition(0);
    flies_.process(0.1F);
    EXPECT_TRUE(common::isSameVector(flies_.getFlyPosition(0), was));
}

TEST_F(CFliesRenderTest, TheyCastNoShadow) {
    demon_renderer_.setShadowPass(1);
    EXPECT_EQ(flies_.renderOpaque(render_owners_), 0);
    EXPECT_TRUE(drawn_.empty());
}

} // namespace
} // namespace nocturne::core
