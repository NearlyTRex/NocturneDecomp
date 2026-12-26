#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/character.h"
#include "core/charactr/scriptedwalk.h"
#include "core/charactr/walkstate.h"
#include "core/door/door.h"
#include "core/path/path.h"
#include "core/path/pathmap.h"
#include "core/waypoint/waypoint.h"
#include "engine/package/gamecontent.h"
#include "tests/mocks/core/mockeventconditions.h"
#include "tests/mocks/core/testclasses.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <numbers>
#include <optional>

namespace nocturne::core {
namespace {

// A character of no class but its own.
class CWalker : public CCharacter {
public:
    using CCharacter::CCharacter;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kType;
    }
};

// The middle of a voxel over the flat ground, about the middle of the field.
constexpr common::CVector3f kStart{.x = 50.5F, .y = 0.5F, .z = 50.5F};
// A half step forward and a tenth of a radian's turn a frame.
constexpr float kStep = 0.5F;
constexpr float kTurn = 0.1F;
constexpr float kFrame = 0.25F;

[[nodiscard]] common::CVector3f off(float x, float z, float y = 0.0F) {
    return {.x = kStart.x + x, .y = kStart.y + y, .z = kStart.z + z};
}

// The place the distance off, the angle to the right of along z.
[[nodiscard]] common::CVector3f turnedOff(float angle, float distance) {
    return off(distance * std::sin(angle), distance * std::cos(angle));
}

// The walker at kStart facing along z, a half step and a tenth of a radian a frame, over flat
// ground.
class CWalkTest : public ::testing::Test {
protected:
    CWalkTest() {
        character_.setLocation({.position = kStart});
        face(0.0F);
        character_.setWalkSteps(kStep, kTurn);
        target_.setLocation({.position = off(0.0F, 20.0F)});
        target_.setOrientation({.y = 1.0F});
    }

    void face(float heading) {
        character_.setOrientation({.y = heading});
        character_.updateOrientationMatrix();
    }

    // The walker's step toward the point, the direction kept off it.
    int walkTo(common::CVector3f point, common::CVector3f direction = {}, float min_distance = 0.0F,
               float max_distance = 0.0F, CPathMap *path_map = nullptr) {
        return character_.walkToPoint(&point, path_map, &direction, min_distance, max_distance);
    }

    [[nodiscard]] const common::CVector3f &moved() const {
        return character_.getPositionDelta();
    }

    [[nodiscard]] float turned() const {
        return character_.getTurnAngleAccumulator();
    }

    // The state followActor leaves, from the one given, the target where it is.
    EWalkState follow(EWalkState from, float min_distance, float max_distance) {
        character_.followActor(&target_, min_distance, max_distance, from);
        return from;
    }

    // The frames it walks before it is put on the target, up to the most.
    int framesUntilPutOnTarget(int most) {
        for (int frame = 1; frame <= most; ++frame) {
            EXPECT_EQ(character_.processWalking(kFrame), 1);
            if (character_.getLocation().position.z == target_.getLocation().position.z) {
                return frame;
            }
        }
        return 0;
    }

    // Half a walk's distance in seconds, 5 to 60.
    void setWalksTimeOut() {
        classes_.getContent().walk_timeout =
            engine::SWalkTimeout{.walk = engine::SWalkTime{.seconds_per_unit = 0.5,
                                                           .least_seconds = 5.0,
                                                           .most_seconds = 60.0},
                                 .turn_seconds = {}};
    }

    void setTurnsTimeOut(double seconds) {
        classes_.getContent().walk_timeout =
            engine::SWalkTimeout{.walk = {}, .turn_seconds = seconds};
    }

    [[nodiscard]] MockEventConditions &events() {
        return classes_.getEvents();
    }

    [[nodiscard]] engine::CConsole &console() {
        return classes_.getConsole();
    }

    CTestClasses classes_;
    CWalker character_{classes_.get()};
    CWalker target_{classes_.get()};
};

TEST_F(CWalkTest, GivenNoWalkItIsCompleteAndHasNoDoor) {
    EXPECT_EQ(character_.isWalkComplete(), 1);
    EXPECT_EQ(character_.hasNoDoorTarget(), 1);
    EXPECT_EQ(character_.getWalkTarget(), nullptr);
}

TEST_F(CWalkTest, OnAWalkItIsNotCompleteUntilItStandsWithNoDoor) {
    CDoor door(classes_.get());
    character_.setWalkTarget(&target_, 30.0F, 40.0F);
    EXPECT_EQ(character_.getWalkTarget(), &target_);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kWalking);
    EXPECT_EQ(character_.isWalkComplete(), 0);
    EXPECT_EQ(character_.processWalking(kFrame), 1);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kIdle);
    EXPECT_EQ(character_.isWalkComplete(), 1);
    character_.setDoorTarget(&door);
    EXPECT_EQ(character_.hasNoDoorTarget(), 0);
    EXPECT_EQ(character_.isWalkComplete(), 0);
    EXPECT_CALL(events(), executeCommands(::testing::_));
    character_.clearDoorTarget();
    EXPECT_EQ(character_.hasNoDoorTarget(), 1);
    EXPECT_EQ(character_.isWalkComplete(), 1);
}

// Turning to it at once, it turns on the spot, given the game's time where its turns time out.
TEST_F(CWalkTest, GivenATargetAtOnceItTurnsToIt) {
    character_.setWalkTargetImmediate(&target_);
    EXPECT_EQ(character_.getWalkTimeout(), -1.0F);
    setTurnsTimeOut(3.5);
    character_.setWalkTargetImmediate(&target_);
    EXPECT_EQ(character_.getWalkTimeout(), 3.5F);
    setTurnsTimeOut(2.0);
    character_.setWalkTargetImmediate(&target_);
    EXPECT_EQ(character_.getWalkTarget(), &target_);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kWalking);
    EXPECT_EQ(character_.getWalkTimeout(), 2.0F);
    for (int frame = 0; frame < 3; ++frame) {
        EXPECT_EQ(character_.processWalking(kFrame), 1);
    }
    EXPECT_EQ(character_.getWalkState(), EWalkState::kIdle);
    EXPECT_EQ(character_.getLocation().position.z, kStart.z);
}

TEST_F(CWalkTest, AWalkIsTakenUpWhereItWasLeft) {
    EXPECT_FALSE(character_.getScriptedWalk().has_value());
    character_.setWalkTargetImmediate(&target_);
    const std::optional<SScriptedWalk> walk = character_.getScriptedWalk();
    ASSERT_TRUE(walk.has_value());
    CWalker other{classes_.get()};
    other.resumeWalk(*walk);
    EXPECT_EQ(other.getWalkTarget(), &target_);
    EXPECT_EQ(other.getWalkState(), EWalkState::kWalking);
    EXPECT_EQ(other.getWalkTimeout(), character_.getWalkTimeout());
    EXPECT_TRUE(walk->is_turn);
    EXPECT_EQ(character_.getTurnStep(), kTurn);
}

TEST_F(CWalkTest, ClearingNoDoorDoesNothing) {
    EXPECT_CALL(events(), executeCommands(::testing::_)).Times(0);
    character_.clearDoorTarget();
}

// Far off, it steps forward a step at most and turns along the path map's way.
TEST_F(CWalkTest, FarOffItStepsAlongTheWay) {
    EXPECT_EQ(walkTo(off(0.0F, 20.0F)), 0);
    EXPECT_FLOAT_EQ(moved().z, kStep);
    EXPECT_FLOAT_EQ(turned(), 0.0F);
}

TEST_F(CWalkTest, FarOffAlongTheMapGivenItIsThereWithinWhatWasAsked) {
    CPathMap map(classes_.get().getPathMaps());
    map.updateIfNeeded(off(0.0F, 20.0F), true);
    EXPECT_EQ(walkTo(off(0.0F, 20.0F), {}, 25.0F, 1.0F, &map), 1);
    EXPECT_FLOAT_EQ(moved().z, kStep);
}

// Facing away from the way, it turns toward it a turn step at most; a walker on no walk steps on
// in full.
TEST_F(CWalkTest, OffTheWayItTurnsTowardIt) {
    face(-std::numbers::pi_v<float> / 3.0F);
    EXPECT_EQ(walkTo(off(0.0F, 20.0F)), 0);
    EXPECT_FLOAT_EQ(moved().z, kStep);
    EXPECT_FLOAT_EQ(turned(), kTurn);
    face(std::numbers::pi_v<float> / 3.0F);
    EXPECT_EQ(walkTo(off(0.0F, 20.0F)), 0);
    EXPECT_FLOAT_EQ(turned(), 0.0F);
}

// On a walk, 60 degrees off the way it steps half; from 90 none (walk_turn).
TEST_F(CWalkTest, OnAWalkItStepsLessTheFurtherOffTheWay) {
    character_.setWalkTarget(&target_, 0.0F, 0.0F);
    face(-std::numbers::pi_v<float> / 3.0F);
    static_cast<void>(walkTo(off(0.0F, 20.0F)));
    EXPECT_FLOAT_EQ(moved().z, kStep / 2.0F);
    face(-2.0F);
    static_cast<void>(walkTo(off(0.0F, 20.0F)));
    EXPECT_FLOAT_EQ(moved().z, kStep / 2.0F);
    face(-0.2F);
    static_cast<void>(walkTo(off(0.0F, 20.0F)));
    EXPECT_FLOAT_EQ(moved().z, kStep * 1.5F);
}

// More than a unit above or below, it goes along the way however near; it is there within 5.
TEST_F(CWalkTest, AboveOrBelowItGoesAlongTheWay) {
    EXPECT_EQ(walkTo(off(0.0F, 0.25F, 4.0F), {}, 1.0F, 1.0F), 1);
    EXPECT_FLOAT_EQ(moved().z, 0.25F);
    EXPECT_EQ(walkTo(off(0.0F, 0.25F, 6.0F), {}, 1.0F, 1.0F), 0);
}

// Nearer than the direction's way off, it steps forward turning toward where the direction puts
// the point once it has.
TEST_F(CWalkTest, NearerItTurnsTowardWhereTheDirectionPutsThePoint) {
    EXPECT_EQ(walkTo(off(0.0F, 6.0F), {.z = 4.0F}), 0);
    EXPECT_FLOAT_EQ(moved().x, 0.0F);
    EXPECT_FLOAT_EQ(moved().z, kStep);
    EXPECT_FLOAT_EQ(turned(), 0.0F);
    EXPECT_EQ(walkTo(off(1.0F, 6.0F), {.z = 4.0F}), 0);
    EXPECT_FLOAT_EQ(moved().x, 0.0F);
    EXPECT_FLOAT_EQ(turned(), kTurn);
    EXPECT_EQ(walkTo(off(-1.0F, 6.0F), {.z = 4.0F}), 0);
    EXPECT_FLOAT_EQ(turned(), -kTurn);
    EXPECT_EQ(walkTo(off(0.0F, 6.0F), {.z = 4.0F}, 3.0F, 1.0F), 1);
}

// Within four steps of the direction's way off, it steps straight at the point less the
// direction, a step at most.
TEST_F(CWalkTest, WithinFourStepsItStepsStraightAtThePoint) {
    EXPECT_EQ(walkTo(off(0.0F, 5.5F), {.z = 4.0F}), 0);
    EXPECT_FLOAT_EQ(moved().z, kStep);
    EXPECT_FLOAT_EQ(turned(), 0.0F);
}

TEST_F(CWalkTest, WithinAStepItStepsOntoThePoint) {
    EXPECT_EQ(walkTo(off(0.0F, 0.25F), {}, 0.5F, 0.0F), 1);
    EXPECT_FLOAT_EQ(moved().z, 0.25F);
}

// Facing off the direction asked, it isn't there.
TEST_F(CWalkTest, TurnedOffTheDirectionItIsNotThere) {
    EXPECT_EQ(walkTo(off(0.0F, 1.0F), {.x = 1.0F}, 1.0F, 0.0F), 0);
    EXPECT_EQ(walkTo(off(0.0F, 1.0F), {.x = 1.0F}, 1.0F, 2.0F), 1);
}

// On a walk, it steps straight at the point from its turning radius, step over turn, where
// wider than four steps (walk_arrive).
TEST_F(CWalkTest, OnAWalkItArrivesFromItsTurningRadius) {
    character_.setWalkTarget(&target_, 0.0F, 0.0F);
    static_cast<void>(walkTo(off(1.0F, 6.0F), {.z = 4.0F}));
    EXPECT_GT(moved().x, 0.0F);
}

TEST_F(CWalkTest, OnAWalkATighterRadiusOrNoTurnLeavesFourSteps) {
    character_.setWalkTarget(&target_, 0.0F, 0.0F);
    character_.setWalkSteps(kStep, 1.0F);
    static_cast<void>(walkTo(off(1.0F, 6.0F), {.z = 4.0F}));
    EXPECT_FLOAT_EQ(moved().x, 0.0F);
    character_.setWalkSteps(kStep, 0.0F);
    static_cast<void>(walkTo(off(1.0F, 6.0F), {.z = 4.0F}));
    EXPECT_FLOAT_EQ(moved().x, 0.0F);
}

TEST_F(CWalkTest, FollowingNoActorFindsNoWay) {
    character_.setActorName("Walker");
    EWalkState state = EWalkState::kIdle;
    character_.followActor(nullptr, 0.0F, 0.0F, state);
    EXPECT_EQ(state, EWalkState::kNoPath);
    EXPECT_EQ(console().getRow(0), "Walker tried to follow NULL actor!");
}

TEST_F(CWalkTest, AnActorTooFarAboveBelowOrAcrossFindsNoWay) {
    for (const common::CVector3f &place :
         {off(0.0F, 5.0F, 21.0F), off(41.0F, 0.0F), off(0.0F, -41.0F), off(0.0F, 5.0F, -21.0F)}) {
        target_.setLocation({.position = place});
        EXPECT_EQ(follow(EWalkState::kIdle, 3.0F, 6.0F), EWalkState::kNoPath);
    }
}

TEST_F(CWalkTest, AnActorTooFarOffIsNotedOnTheConsole) {
    character_.setActorName("Walker");
    target_.setActorName("Target");
    target_.setLocation({.position = off(41.0F, 0.0F)});
    static_cast<void>(follow(EWalkState::kIdle, 3.0F, 6.0F));
    EXPECT_EQ(console().getRow(0), "Walker confused while following Target");
    EXPECT_EQ(console().getCurrentRow(), 1);
}

TEST_F(CWalkTest, AWalkTheScriptGaveThatIsLostIsNotedOnTheConsole) {
    character_.setActorName("Walker");
    character_.noteLostWalk();
    EXPECT_EQ(console().getRow(0), "Walker confused while walking to scriptDest!");
}

// Standing, it stays so within a tenth more than the least distance; walking, it walks on to a
// tenth less, and on to a tenth more than the most before it runs; running, it runs on to a
// tenth less than the most.
TEST_F(CWalkTest, ItStandsWalksAndRunsWithSomeGiveInEachBound) {
    const auto at = [&](float distance) { target_.setLocation({.position = off(0.0F, distance)}); };
    at(3.2F);
    EXPECT_EQ(follow(EWalkState::kIdle, 3.0F, 6.0F), EWalkState::kIdle);
    at(3.4F);
    EXPECT_EQ(follow(EWalkState::kIdle, 3.0F, 6.0F), EWalkState::kWalking);
    at(2.8F);
    EXPECT_EQ(follow(EWalkState::kWalking, 3.0F, 6.0F), EWalkState::kWalking);
    at(2.6F);
    EXPECT_EQ(follow(EWalkState::kWalking, 3.0F, 6.0F), EWalkState::kIdle);
    at(6.2F);
    EXPECT_EQ(follow(EWalkState::kWalking, 3.0F, 6.0F), EWalkState::kWalking);
    at(6.4F);
    EXPECT_EQ(follow(EWalkState::kWalking, 3.0F, 6.0F), EWalkState::kRunning);
    at(5.8F);
    EXPECT_EQ(follow(EWalkState::kRunning, 3.0F, 6.0F), EWalkState::kRunning);
    at(5.6F);
    EXPECT_EQ(follow(EWalkState::kRunning, 3.0F, 6.0F), EWalkState::kWalking);
    at(3.1F);
    EXPECT_EQ(follow(EWalkState::kNoPath, 3.0F, 6.0F), EWalkState::kWalking);
}

TEST_F(CWalkTest, WithNoMostItNeverRuns) {
    target_.setLocation({.position = off(0.0F, 30.0F)});
    EXPECT_EQ(follow(EWalkState::kWalking, 3.0F, -1.0F), EWalkState::kWalking);
}

TEST_F(CWalkTest, TheLeastDistanceIsNeverUnderAHundredth) {
    target_.setLocation({.position = off(0.0F, 0.005F)});
    EXPECT_EQ(follow(EWalkState::kWalking, 0.0F, 6.0F), EWalkState::kIdle);
    target_.setLocation({.position = off(0.0F, 0.02F)});
    EXPECT_EQ(follow(EWalkState::kWalking, 0.0F, 6.0F), EWalkState::kWalking);
}

// Turning on the spot, a standing follower starts turning more than 10 degrees off, a turn step
// at most, and a turning one stops within 2.
TEST_F(CWalkTest, TurningOnTheSpotItStartsPastTenDegreesAndStopsWithinTwo) {
    const float degree = std::numbers::pi_v<float> / 180.0F;
    target_.setLocation({.position = turnedOff(5.0F * degree, 10.0F)});
    EXPECT_EQ(follow(EWalkState::kIdle, -1.0F, 0.0F), EWalkState::kIdle);
    EXPECT_FLOAT_EQ(turned(), 0.0F);
    EXPECT_EQ(follow(EWalkState::kWalking, -1.0F, 0.0F), EWalkState::kWalking);
    EXPECT_NEAR(turned(), 5.0F * degree, 1e-5F);
    target_.setLocation({.position = turnedOff(20.0F * degree, 10.0F)});
    EXPECT_EQ(follow(EWalkState::kIdle, -1.0F, 0.0F), EWalkState::kWalking);
    EXPECT_FLOAT_EQ(turned(), kTurn);
    target_.setLocation({.position = turnedOff(-20.0F * degree, 10.0F)});
    EXPECT_EQ(follow(EWalkState::kIdle, -1.0F, 0.0F), EWalkState::kWalking);
    EXPECT_FLOAT_EQ(turned(), -kTurn);
    target_.setLocation({.position = turnedOff(degree, 10.0F)});
    EXPECT_EQ(follow(EWalkState::kWalking, -1.0F, 0.0F), EWalkState::kIdle);
    EXPECT_FLOAT_EQ(turned(), 0.0F);
}

// A walk to a character has no timeout, and none to nothing.
TEST_F(CWalkTest, AWalkToACharacterOrNothingHasNoTimeout) {
    setWalksTimeOut();
    CWayPoint waypoint(classes_.get());
    waypoint.setLocation({.position = off(0.0F, 30.0F)});
    character_.setWalkTarget(&target_, 3.0F, 30.0F);
    EXPECT_EQ(character_.getWalkTimeout(), -1.0F);
    character_.setWalkTarget(&waypoint, 3.0F, 30.0F);
    character_.setWalkTarget(nullptr, 0.0F, 0.0F);
    EXPECT_EQ(character_.getWalkTimeout(), -1.0F);
}

// A walk far slower than half its distance in seconds still gets there step by step, in a game
// whose walks never time out.
TEST_F(CWalkTest, ASlowWalkIsNeverPutOnItsTarget) {
    constexpr int kFrames = 400;
    constexpr float kSlowStep = 0.1F;
    CWayPoint waypoint(classes_.get());
    waypoint.setLocation({.position = off(0.0F, 30.0F)});
    character_.setWalkSteps(kSlowStep, kTurn);
    character_.setWalkTarget(&waypoint, 0.5F, 30.0F);
    EXPECT_EQ(character_.getWalkTimeout(), -1.0F);
    for (int frame = 1; frame <= kFrames && character_.isWalkComplete() == 0; ++frame) {
        common::CVector3f place = character_.getLocation().position;
        EXPECT_EQ(character_.processWalking(kFrame), 1);
        EXPECT_EQ(character_.getLocation().position.z, place.z) << frame;
        place.z += moved().z;
        character_.setLocation({.position = place});
        character_.setPositionDelta({});
    }
    EXPECT_EQ(character_.isWalkComplete(), 1);
    EXPECT_NEAR(character_.getLocation().position.z, waypoint.getLocation().position.z, 1.0F);
}

// Elsewhere one to what isn't a character is given a time by its distance, held to the game's.
TEST_F(CWalkTest, AWalkToWhatIsNotACharacterIsGivenTimeByItsDistance) {
    setWalksTimeOut();
    CWayPoint waypoint(classes_.get());
    const auto timeoutTo = [&](common::CVector3f place) {
        waypoint.setLocation({.position = place});
        character_.setWalkTarget(&waypoint, 3.0F, 30.0F);
        return character_.getWalkTimeout();
    };
    EXPECT_EQ(timeoutTo(off(0.0F, 4.0F)), 5.0F);
    EXPECT_EQ(timeoutTo(off(0.0F, 10.0F)), 5.0F);
    EXPECT_EQ(timeoutTo(off(0.0F, 30.0F)), 15.0F);
    EXPECT_EQ(timeoutTo(off(30.0F, 40.0F)), 25.0F);
    EXPECT_EQ(timeoutTo(off(0.0F, 0.0F, 50.0F)), 25.0F);
    EXPECT_EQ(timeoutTo(off(0.0F, 120.0F)), 60.0F);
    EXPECT_EQ(timeoutTo(off(0.0F, 130.0F)), 60.0F);
    character_.setLocation({.position = {.x = std::numeric_limits<float>::quiet_NaN()}});
    EXPECT_EQ(timeoutTo(off(0.0F, 30.0F)), 5.0F);
}

// A walk whose time runs out puts the walker on its target, turned as it is, standing, and ends.
TEST_F(CWalkTest, AWalkThatTimesOutPutsItOnItsTarget) {
    character_.setWalkTarget(&target_, 3.0F, 30.0F);
    character_.setWalkTimeout(0.5F);
    EXPECT_EQ(character_.processWalking(kFrame), 1);
    EXPECT_EQ(character_.getLocation().position.z, kStart.z);
    EXPECT_EQ(character_.processWalking(kFrame), 1);
    EXPECT_EQ(character_.getLocation().position.z, target_.getLocation().position.z);
    EXPECT_EQ(character_.getOrientation().y, 1.0F);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kIdle);
    EXPECT_EQ(character_.getWalkTarget(), nullptr);
    EXPECT_EQ(character_.getWalkTimeout(), -1.0F);
    EXPECT_EQ(character_.isWalkComplete(), 1);
    character_.setLocation({.position = kStart});
    EXPECT_EQ(character_.processWalking(kFrame), 0);
    EXPECT_EQ(character_.getLocation().position.z, kStart.z);
}

// A turn whose time runs out ends where it stands.
TEST_F(CWalkTest, ATurnThatTimesOutEndsWhereItStands) {
    setTurnsTimeOut(2.0);
    target_.setLocation({.position = off(-10.0F, 0.0F)});
    character_.setWalkTargetImmediate(&target_);
    for (int frame = 0; frame < 7; ++frame) {
        EXPECT_EQ(character_.processWalking(kFrame), 1);
        EXPECT_EQ(character_.getWalkTarget(), &target_);
    }
    EXPECT_EQ(character_.processWalking(kFrame), 1);
    EXPECT_EQ(character_.getWalkTarget(), nullptr);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kIdle);
    EXPECT_EQ(character_.getLocation().position.x, kStart.x);
}

// A walk given after a turn is put on its target as it times out.
TEST_F(CWalkTest, AWalkAfterATurnIsPutOnItsTarget) {
    character_.setWalkTargetImmediate(&target_);
    character_.setWalkTarget(&target_, 3.0F, 30.0F);
    character_.setWalkTimeout(0.1F);
    EXPECT_EQ(character_.processWalking(kFrame), 1);
    EXPECT_EQ(character_.getLocation().position.z, target_.getLocation().position.z);
}

TEST_F(CWalkTest, AWalkThatTimesOutOpensItsDoor) {
    CDoor door(classes_.get());
    character_.setWalkTarget(&target_, 3.0F, 30.0F);
    character_.setDoorTarget(&door);
    character_.setWalkTimeout(0.1F);
    EXPECT_CALL(events(), executeCommands(::testing::_));
    EXPECT_EQ(character_.processWalking(kFrame), 1);
    EXPECT_EQ(character_.hasNoDoorTarget(), 1);
}

TEST_F(CWalkTest, AWalkToADoorAloneThatTimesOutIsFatal) {
    CDoor door(classes_.get());
    character_.setActorName("Walker");
    character_.setDoorTarget(&door);
    character_.setWalkTimeout(0.1F);
    EXPECT_THAT([&] { static_cast<void>(character_.processWalking(kFrame)); },
                ::testing::ThrowsMessage<common::CFatalError>(::testing::StrEq(
                    "CCharacter::processWalking - Walker's walk to a door timed out")));
}

// Standing still on its way, it sidesteps four times, each after 0.75 seconds and for a second,
// then is put on the target (walk_unpin).
TEST_F(CWalkTest, PinnedOnItsWayItIsPutOnItsTargetAfterFourSidesteps) {
    character_.setWalkTarget(&target_, 3.0F, 30.0F);
    EXPECT_EQ(framesUntilPutOnTarget(40), 32);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kIdle);
}

// Moving freely for two seconds, its sidesteps are forgotten.
TEST_F(CWalkTest, MovingFreelyForTwoSecondsForgetsItsSidesteps) {
    character_.setWalkTarget(&target_, 3.0F, 30.0F);
    EXPECT_EQ(framesUntilPutOnTarget(8), 0);
    for (int frame = 1; frame <= 8; ++frame) {
        character_.setLocation({.position = off(static_cast<float>(frame) * kStep, 0.0F)});
        EXPECT_EQ(character_.processWalking(kFrame), 1);
    }
    EXPECT_EQ(framesUntilPutOnTarget(40), 31);
}

// Turning across the half turn each frame, it isn't still.
TEST_F(CWalkTest, TurningItIsNotPinned) {
    character_.setWalkTarget(&target_, 3.0F, 30.0F);
    for (int frame = 0; frame < 40; ++frame) {
        face(frame % 2 == 0 ? 3.0F : -3.0F);
        EXPECT_EQ(character_.processWalking(kFrame), 1);
    }
    EXPECT_EQ(character_.getLocation().position.z, kStart.z);
}

TEST_F(CWalkTest, StandingWithinItsDistanceItIsNotPinned) {
    target_.setLocation({.position = off(0.0F, 2.0F)});
    character_.setWalkTarget(&target_, 3.0F, 30.0F);
    EXPECT_EQ(framesUntilPutOnTarget(40), 0);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kIdle);
}

// The door at the origin facing along z, reached for there, so the walker stands 2 in front; the
// walker 20 in front of it, facing it.
class CDoorWalkTest : public CWalkTest {
protected:
    static constexpr common::CVector3f kInFront{.z = 20.0F};

    CDoorWalkTest() {
        door_.updateOrientationMatrix();
        character_.setDoorTarget(&door_);
        character_.setLocation({.position = kInFront});
        face(std::numbers::pi_v<float>);
    }

    void standAtTheDoor(float heading) {
        character_.setLocation({.position = {.z = 2.0F}});
        face(heading);
    }

    CDoor door_{classes_.get()};
};

TEST_F(CDoorWalkTest, FarFromTheDoorItWalksToIt) {
    EXPECT_EQ(character_.processWalking(kFrame), 1);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kWalking);
    EXPECT_FLOAT_EQ(moved().z, kStep);
}

// A walk to a door, pinned, sidesteps on for ever.
TEST_F(CDoorWalkTest, PinnedOnItsWayToADoorItKeepsTrying) {
    for (int frame = 0; frame < 40; ++frame) {
        EXPECT_EQ(character_.processWalking(kFrame), 1);
    }
    EXPECT_EQ(character_.getLocation().position.z, kInFront.z);
    EXPECT_EQ(character_.hasNoDoorTarget(), 0);
}

// A door given after a walk timed out is walked to, the walk leaving no timeout behind.
TEST_F(CDoorWalkTest, ADoorAfterAWalkTimedOutIsWalkedTo) {
    character_.setWalkTarget(&target_, 3.0F, 30.0F);
    character_.setWalkTimeout(0.1F);
    EXPECT_CALL(events(), executeCommands(::testing::_));
    EXPECT_EQ(character_.processWalking(kFrame), 1);
    character_.setDoorTarget(&door_);
    character_.setLocation({.position = kInFront});
    face(std::numbers::pi_v<float>);
    EXPECT_EQ(character_.processWalking(kFrame), 1);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kWalking);
    EXPECT_EQ(character_.hasNoDoorTarget(), 0);
}

TEST_F(CDoorWalkTest, FacingTheDoorItOpensIt) {
    standAtTheDoor(std::numbers::pi_v<float>);
    EXPECT_CALL(events(), executeCommands(::testing::_));
    EXPECT_EQ(character_.processWalking(kFrame), 1);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kIdle);
    EXPECT_EQ(character_.hasNoDoorTarget(), 1);
}

// Turned from it, it turns toward it a turn step at most; turned the other way, it opens it.
TEST_F(CDoorWalkTest, TurnedFromTheDoorItTurnsToIt) {
    standAtTheDoor(std::numbers::pi_v<float> / 2.0F);
    EXPECT_EQ(character_.processWalking(kFrame), 1);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kWalking);
    EXPECT_FLOAT_EQ(turned(), kTurn);
    EXPECT_CALL(events(), executeCommands(::testing::_));
    standAtTheDoor(-std::numbers::pi_v<float> / 2.0F);
    EXPECT_EQ(character_.processWalking(kFrame), 1);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kIdle);
}

// A waypoint the walker reaches is walked to; one it doesn't, through none, isn't, and the
// console says so.
TEST_F(CWalkTest, AWalkToAWaypointHeadsForOneItReaches) {
    CWayPoint waypoint(classes_.get());
    waypoint.setLocation({.position = off(0.0F, 10.0F)});
    character_.setWalkTarget(&waypoint, 3.0F, 6.0F);
    EXPECT_EQ(character_.processWalking(kFrame), 1);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kRunning);
    EXPECT_EQ(console().getCurrentRow(), 0);
    character_.setActorName("Walker");
    waypoint.setActorName("Far");
    waypoint.setLocation({.position = off(0.0F, 35.0F)});
    character_.setWalkTarget(&waypoint, 3.0F, 6.0F);
    EXPECT_EQ(character_.processWalking(kFrame), 1);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kWalking);
    EXPECT_EQ(console().getRow(0), "Walker can't figure out next waypoint trying to reach Far");
}

// Turning on the spot to a waypoint, it turns to that one, reached or not.
TEST_F(CWalkTest, TurningToAWaypointTurnsToItself) {
    CWayPoint waypoint(classes_.get());
    waypoint.setLocation({.position = off(0.0F, 35.0F)});
    character_.setWalkTargetImmediate(&waypoint);
    EXPECT_EQ(character_.processWalking(kFrame), 1);
    EXPECT_EQ(character_.getWalkState(), EWalkState::kIdle);
}

} // namespace
} // namespace nocturne::core
