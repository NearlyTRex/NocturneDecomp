#include "common/math/vector3f.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/character.h"
#include "core/charactr/walkstate.h"
#include "core/door/door.h"
#include "tests/mocks/core/charactermodelfixture.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testhero.h"

#include <gtest/gtest.h>

#include <array>
#include <numbers>
#include <span>
#include <string_view>

namespace nocturne::core {
namespace {

// A character of no class but its own, whose hero time the test can start over.
class CWalkingCharacter : public CCharacter {
public:
    using CCharacter::CCharacter;
    using CCharacter::resetHeroProximityTimer;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kType;
    }
};

// The only hero at the origin facing along z; the character 3 ahead of it, in its way.
class CMoveOutOfHeroWayTest : public ::testing::Test {
protected:
    CMoveOutOfHeroWayTest() {
        classes_.getMission().setHeroes({&hero_});
        hero_.updateOrientationMatrix();
        at({.z = 3.0F});
    }

    void at(const common::CVector3f &position) {
        character_.setLocation({.position = position});
    }

    void expectToWalkAside(float delta_time) {
        expectEachQuitsNotPorted(
            "CCharacter", {{"walking out of a hero's way",
                            [&] { static_cast<void>(character_.moveOutOfHeroWay(delta_time)); }}});
    }

    CTestClasses classes_;
    CTestHero hero_{classes_.get()};
    CWalkingCharacter character_{classes_.get()};
};

TEST_F(CMoveOutOfHeroWayTest, InTheWayItStaysPutUntilTheHeroHasStoodThereLongEnough) {
    EXPECT_EQ(character_.moveOutOfHeroWay(1.0F), CCharacter::kStayPut);
    EXPECT_EQ(character_.moveOutOfHeroWay(0.5F), CCharacter::kStayPut);
    expectToWalkAside(0.25F);
}

TEST_F(CMoveOutOfHeroWayTest, OutOfTheWayTheCountStartsOver) {
    EXPECT_EQ(character_.moveOutOfHeroWay(1.5F), CCharacter::kStayPut);
    at({.z = 5.0F});
    EXPECT_EQ(character_.moveOutOfHeroWay(1.0F), CCharacter::kStayPut);
    at({.z = 3.0F});
    EXPECT_EQ(character_.moveOutOfHeroWay(1.5F), CCharacter::kStayPut);
}

TEST_F(CMoveOutOfHeroWayTest, StartedOverByItsOwnerTheCountRunsFromNothing) {
    EXPECT_EQ(character_.moveOutOfHeroWay(1.5F), CCharacter::kStayPut);
    character_.resetHeroProximityTimer();
    EXPECT_EQ(character_.moveOutOfHeroWay(1.5F), CCharacter::kStayPut);
}

// 4.5 off is in the way, measured before it is stored as a float.
TEST_F(CMoveOutOfHeroWayTest, TheWayReachesFourAndAHalfAhead) {
    at({.z = 4.5F});
    expectToWalkAside(2.0F);
}

// Higher or lower than 4, more than a twelfth of a turn off its facing, or further than 4.5, it
// isn't in the way.
TEST_F(CMoveOutOfHeroWayTest, OutOfTheWayItStaysPut) {
    for (const common::CVector3f &place :
         {common::CVector3f{.y = 4.5F, .z = 2.0F}, common::CVector3f{.x = 2.0F, .z = 3.0F},
          common::CVector3f{.z = 4.6F}, common::CVector3f{.z = -3.0F}}) {
        at(place);
        EXPECT_EQ(character_.moveOutOfHeroWay(2.0F), CCharacter::kStayPut);
    }
}

// Within an eighth of a turn of an armed hero's aim, however far, it steps out of it at once.
TEST_F(CMoveOutOfHeroWayTest, InAnArmedHerosAimItStepsAsideAtOnce) {
    hero_.weapon_drawn = 1;
    at({.x = 10.0F, .z = 12.0F});
    expectToWalkAside(0.0F);
}

TEST_F(CMoveOutOfHeroWayTest, OutOfAnArmedHerosAimItStaysPut) {
    hero_.weapon_drawn = 1;
    at({.x = 12.0F, .z = 10.0F});
    EXPECT_EQ(character_.moveOutOfHeroWay(2.0F), CCharacter::kStayPut);
}

// Where the hero turns, its way turns with it.
TEST_F(CMoveOutOfHeroWayTest, TheWayIsWhereTheHeroFaces) {
    hero_.setOrientation({.y = std::numbers::pi_v<float> / 2.0F});
    hero_.updateOrientationMatrix();
    EXPECT_EQ(character_.moveOutOfHeroWay(2.0F), CCharacter::kStayPut);
    common::CVector3f ahead{.z = 3.0F};
    common::CVector3f place;
    hero_.localToWorldPoint(&place, &ahead);
    at(place);
    expectToWalkAside(2.0F);
}

// A character on a model whose states are the fixture's own, then getgrabbed's and stand's.
class CWalkTargetTest : public CCharacterModelFixture {
protected:
    static constexpr auto kGrabbedAndStand =
        std::to_array<std::string_view>({"getgrabbed", "stand"});
    static constexpr int kStandState = 2;

    void givenMotions(std::span<const std::string_view> motions) {
        givenCharacterModel("walker.dfm", {}, kOnePart, "", motions);
        character_.getModel().init("walker.dfm");
        character_.getModel().preCache();
    }

    [[nodiscard]] int wantedState() {
        return character_.getModel().getStateIndex();
    }

    CWalkingCharacter character_{classes_};
    CWalkingCharacter target_{classes_};
};

TEST_F(CWalkTargetTest, WithNoWalkItIsLeftToItsOwnControls) {
    EXPECT_EQ(character_.processWalking(0.1F), 0);
}

// On the target already, it stands there.
TEST_F(CWalkTargetTest, GivenATargetItIsOnItsWay) {
    character_.setWalkTarget(&target_, 0.0F, 0.0F);
    EXPECT_EQ(character_.processWalking(0.1F), 1);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kIdle);
}

TEST_F(CWalkTargetTest, StoppedOnItsWayItStandsAtOnce) {
    givenMotions(kGrabbedAndStand);
    character_.setWalkTarget(&target_, 0.0F, 0.0F);
    character_.setWalkTarget(nullptr, 0.0F, 0.0F);
    EXPECT_EQ(wantedState(), kStandState);
    EXPECT_EQ(character_.processWalking(0.1F), 0);
}

TEST_F(CWalkTargetTest, StoppedWithNoWalkItIsLeftAsItIs) {
    givenMotions(kGrabbedAndStand);
    character_.setWalkTarget(nullptr, 0.0F, 0.0F);
    EXPECT_EQ(wantedState(), -1);
}

// Walking to a door with no target, stopping leaves it walking as it is.
TEST_F(CWalkTargetTest, StoppedOnItsWayToADoorAloneItIsLeftAsItIs) {
    givenMotions(kGrabbedAndStand);
    CDoor door(classes_);
    door.updateOrientationMatrix();
    character_.setLocation({.position = {.z = 20.0F}});
    character_.updateOrientationMatrix();
    character_.setDoorTarget(&door);
    EXPECT_EQ(character_.processWalking(0.1F), 1);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kWalking);
    character_.setWalkTarget(nullptr, 0.0F, 0.0F);
    EXPECT_EQ(wantedState(), -1);
}

TEST_F(CWalkTargetTest, AModelThatCantStandIsLeftAsItIs) {
    givenMotions(std::to_array<std::string_view>({"getgrabbed"}));
    character_.setWalkTarget(&target_, 0.0F, 0.0F);
    character_.setWalkTarget(nullptr, 0.0F, 0.0F);
    EXPECT_EQ(wantedState(), -1);
}

TEST_F(CWalkTargetTest, WithoutAModelItOnlyStops) {
    character_.setWalkTarget(&target_, 0.0F, 0.0F);
    character_.setWalkTarget(nullptr, 0.0F, 0.0F);
    EXPECT_EQ(character_.processWalking(0.1F), 0);
}

} // namespace
} // namespace nocturne::core
