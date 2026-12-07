#include "core/actor/demonactortype.h"
#include "core/box/boundingbox3d.h"
#include "core/litecone/lightcone.h"
#include "tests/mocks/core/actorrenderfixture.h"
#include "tests/mocks/core/mockeventconditions.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"

#include <gtest/gtest.h>

#include <format>
#include <memory>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CLightCone, DerivesFromCDemonActor) {
    static_assert(std::is_base_of_v<CDemonActor, CLightCone>);
}

TEST(CLightCone, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CLightCone>);
}

TEST(CLightCone, IsConcrete) {
    static_assert(!std::is_abstract_v<CLightCone>);
}

TEST(CLightCone, Constructors) {
    static_assert(std::is_constructible_v<CLightCone, IEventConditions &>);
    static_assert(!std::is_default_constructible_v<CLightCone>);
}

// A cone whose events are all false unless a test says.
class CLightConeTest : public ::testing::Test {
protected:
    ::testing::NiceMock<MockEventConditions> events_;
    CLightCone cone_{events_};
};

TEST(CLightCone, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CLightCone::setup), void (CLightCone::*)()>);
    static_assert(std::is_same_v<decltype(&CLightCone::process), void (CLightCone::*)(float)>);
    static_assert(std::is_same_v<decltype(&CLightCone::renderTransparent),
                                 int (CLightCone::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CLightCone::getBoundingBox),
                                 CBoundingBox3D *(CLightCone::*)(CBoundingBox3D *)>);
    static_assert(std::is_same_v<decltype(&CLightCone::getCollisionType),
                                 ECollisionType (CLightCone::*)(SCollisionInfo *)>);
    static_assert(std::is_same_v<decltype(&CLightCone::getActorType),
                                 const CDemonActorType &(CLightCone::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CLightCone::archive), void (CLightCone::*)(CActorArchive &)>);
}

TEST(CLightCone, ItsRecordIsVersion2UnderCDemonActorAndMissionsCanCreateOne) {
    EXPECT_EQ(CLightCone::kType.class_name, "CLightCone");
    EXPECT_EQ(CLightCone::kType.parent_type, &CDemonActor::kType);
    EXPECT_EQ(CLightCone::kType.latest_version, 2);
    ASSERT_NE(CLightCone::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CLightCone::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CLightCone::kType);
}

TEST_F(CLightConeTest, AConeIsAFiftySixDegreeLightThatIsOnWithNoEvents) {
    EXPECT_EQ(cone_.getFov(), 56.0F);
    EXPECT_EQ(cone_.getFalloff(), 6.0F);
    EXPECT_EQ(cone_.getState(), 1);
    EXPECT_EQ(cone_.getOnEvent(), "none");
    EXPECT_EQ(cone_.getOffEvent(), "none");
}

TEST_F(CLightConeTest, AConeIsReadWithItsStateAndEvents) {
    CTestFieldsArchive archive(
        cone_, CLightCone::kType, 2,
        "40 // fov\n3 // falloff\n0 // state\n\"lightsOn\"\n\"lightsOff\"\n");
    cone_.archive(archive.get());
    EXPECT_EQ(cone_.getLocation().area_id, CTestFieldsArchive::kArea);
    EXPECT_EQ(cone_.getFov(), 40.0F);
    EXPECT_EQ(cone_.getFalloff(), 3.0F);
    EXPECT_EQ(cone_.getState(), 0);
    EXPECT_EQ(cone_.getOnEvent(), "lightsOn");
    EXPECT_EQ(cone_.getOffEvent(), "lightsOff");
    EXPECT_TRUE(archive.isFinished());
}

TEST_F(CLightConeTest, AVersionOneConeHasOnlyItsShape) {
    CTestFieldsArchive archive(cone_, CLightCone::kType, 1, "40\n3\n");
    cone_.archive(archive.get());
    EXPECT_EQ(cone_.getFov(), 40.0F);
    EXPECT_EQ(cone_.getState(), 1);
    EXPECT_EQ(cone_.getOnEvent(), "none");
    EXPECT_TRUE(archive.isFinished());
}

TEST_F(CLightConeTest, TheFunctionNotPortedYetQuits) {
    const NotPortedCalls calls = {
        {"getCollisionType", [&] { static_cast<void>(cone_.getCollisionType(nullptr)); }},
    };
    expectEachQuitsNotPorted("CLightCone", calls);
}

// A cone with the state and events given, read as a mission holds it.
class CLightConeSwitchTest : public CLightConeTest {
protected:
    void read(int state) {
        CTestFieldsArchive archive(cone_, CLightCone::kType, 2,
                                   std::format("56\n6\n{}\n\"lightsOn\"\n\"lightsOff\"\n", state));
        cone_.archive(archive.get());
    }
};

TEST_F(CLightConeSwitchTest, AConeThatIsOffTurnsOnWhenItsOnEventHolds) {
    read(0);
    EXPECT_CALL(events_, evaluateCondition(::testing::StrEq("lightsOn")))
        .WillOnce(::testing::Return(true));
    EXPECT_CALL(events_, evaluateCondition(::testing::StrEq("lightsOff"))).Times(0);
    cone_.process(0.1F);
    EXPECT_EQ(cone_.getState(), 1);
}

TEST_F(CLightConeSwitchTest, AConeThatIsOffStaysOffUntilItsOnEventHolds) {
    read(0);
    EXPECT_CALL(events_, evaluateCondition(::testing::StrEq("lightsOn")))
        .WillOnce(::testing::Return(false));
    cone_.process(0.1F);
    EXPECT_EQ(cone_.getState(), 0);
}

TEST_F(CLightConeSwitchTest, AConeThatIsOnTurnsOffWhenItsOffEventHolds) {
    read(1);
    EXPECT_CALL(events_, evaluateCondition(::testing::StrEq("lightsOff")))
        .WillOnce(::testing::Return(true));
    EXPECT_CALL(events_, evaluateCondition(::testing::StrEq("lightsOn"))).Times(0);
    cone_.process(0.1F);
    EXPECT_EQ(cone_.getState(), 0);
}

TEST_F(CLightConeSwitchTest, AConeThatIsOnStaysOnUntilItsOffEventHolds) {
    read(1);
    EXPECT_CALL(events_, evaluateCondition(::testing::StrEq("lightsOff")))
        .WillOnce(::testing::Return(false));
    cone_.process(0.1F);
    EXPECT_EQ(cone_.getState(), 1);
}

// The default cone, 56 degrees and 6 long, is 18 / 56 * 6 = 1.928571... either side, rounded
// to a float once at the end.
TEST_F(CLightConeTest, ItsBoxRunsAlongZAsFarAsItsFalloffAndAsWideAsItsSpread) {
    CBoundingBox3D box;
    EXPECT_EQ(cone_.getBoundingBox(&box), &box);
    const auto half_width = static_cast<float>(18.0 / 56.0 * 6.0);
    EXPECT_EQ(box.min.x, -half_width);
    EXPECT_EQ(box.min.y, -half_width);
    EXPECT_EQ(box.min.z, 0.0F);
    EXPECT_EQ(box.max.x, half_width);
    EXPECT_EQ(box.max.y, half_width);
    EXPECT_EQ(box.max.z, 6.0F);
}

// A cone a unit long and half a unit either side, 18 / 36 of its length, so its box is the unit
// one a unit in front of the eye; its fuzz texture on disk. Drawing a slice marks its first
// corner opaque.
class CLightConeDrawTest : public CActorRenderFixture {
protected:
    static constexpr int kUndrawn = -1;

    CLightConeDrawTest() {
        givenTexture("LITEFUZZ.RAW");
        turn(1);
        cone_.setLocation({.position = {.x = 0.0F, .y = 0.0F, .z = 1.0F}, .area_id = 0});
        vertex_buffer_[0].a = kUndrawn;
    }

    [[nodiscard]] bool drawn() const {
        return vertex_buffer_[0].a != kUndrawn;
    }

    // Read with the state given.
    void turn(int state) {
        CTestFieldsArchive archive(cone_, CLightCone::kType, 2,
                                   std::format("36\n1\n{}\n\"none\"\n\"none\"\n", state));
        cone_.archive(archive.get());
    }

    ::testing::NiceMock<MockEventConditions> events_;
    CLightCone cone_{events_};
};

TEST_F(CLightConeDrawTest, AConeThatIsOnIsDrawnWithTheTransparentActors) {
    EXPECT_EQ(cone_.renderTransparent(render_owners_), 1);
    EXPECT_TRUE(drawn());
}

TEST_F(CLightConeDrawTest, AConeThatIsOffIsNotDrawn) {
    turn(0);
    EXPECT_EQ(cone_.renderTransparent(render_owners_), 0);
    EXPECT_FALSE(drawn());
}

TEST_F(CLightConeDrawTest, NoConeIsDrawnInTheShadowPass) {
    demon_renderer_.setShadowPass(1);
    EXPECT_EQ(cone_.renderTransparent(render_owners_), 0);
    EXPECT_FALSE(drawn());
}

TEST_F(CLightConeDrawTest, AHiddenConeIsNotDrawn) {
    hideEverything();
    EXPECT_EQ(cone_.renderTransparent(render_owners_), 0);
    EXPECT_FALSE(drawn());
}

TEST_F(CLightConeTest, SettingUpBringsItsAnglesToWithinPi) {
    cone_.setOrientation({.y = 7.0F});
    cone_.setup();
    EXPECT_LT(cone_.getOrientation().y, 3.2F);
}

} // namespace
} // namespace nocturne::core
