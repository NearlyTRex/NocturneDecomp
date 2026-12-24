#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/character.h"
#include "core/waypoint/waypoint.h"
#include "tests/mocks/core/testclasses.h"

#include <gtest/gtest.h>

#include <format>
#include <memory>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

// A character of no class but its own.
class CWanderer : public CCharacter {
public:
    using CCharacter::CCharacter;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kType;
    }
};

// On the flat ground, about the middle of the field of voxels.
[[nodiscard]] common::CVector3f off(float x) {
    return {.x = 50.5F + x, .y = 0.5F, .z = 50.5F};
}

// A wanderer in the middle facing along z, a half step and a tenth of a radian a frame.
class CWanderTest : public ::testing::Test {
protected:
    CWanderTest() {
        wanderer_.setLocation({.position = off(0.0F)});
        wanderer_.updateOrientationMatrix();
        wanderer_.setWalkSteps(0.5F, 0.1F);
    }

    // A waypoint that leads nowhere, named for its place in the set's list.
    CWayPoint &make(float x, std::string_view name = "WP") {
        auto &waypoint = waypoints_.emplace_back(std::make_unique<CWayPoint>(classes_.get()));
        waypoint->setActorName(std::format("{}{}", name, waypoints_.size()));
        waypoint->setLocation({.position = off(x)});
        waypoint->setup();
        std::vector<CWayPoint *> listed;
        listed.reserve(waypoints_.size());
        for (const auto &each : waypoints_) {
            listed.push_back(each.get());
        }
        classes_.getSet().setWaypoints(std::move(listed));
        return *waypoint;
    }

    bool wander(float delta_time, std::string_view pattern = "WP*") {
        wanderer_.setPositionDelta({});
        wanderer_.setTurnAngleAccumulator(0.0F);
        return wanderer_.updateWanderToWaypoint(delta_time, pattern);
    }

    CTestClasses classes_;
    CWanderer wanderer_{classes_.get()};
    std::vector<std::unique_ptr<CWayPoint>> waypoints_;
};

TEST_F(CWanderTest, AWandererWalksToAWaypointNamed) {
    make(-25.0F, "Door");
    make(25.0F);
    EXPECT_TRUE(wander(0.1F));
    EXPECT_EQ(wanderer_.getPositionDelta().z, 0.5F);
    EXPECT_NEAR(wanderer_.getTurnAngleAccumulator(), 0.1F, 1e-6F);
}

// Then it waits 4 to 10 seconds before it looks again.
TEST_F(CWanderTest, WithNoWaypointFarEnoughOffItWaitsToLookAgain) {
    make(19.0F);
    EXPECT_FALSE(wander(0.1F));
    make(25.0F);
    EXPECT_FALSE(wander(3.9F));
    EXPECT_TRUE(wander(6.2F));
}

TEST_F(CWanderTest, WithNoPatternItStaysAndForgetsItsWay) {
    make(25.0F);
    EXPECT_TRUE(wander(0.1F));
    EXPECT_FALSE(wander(0.1F, ""));
    EXPECT_EQ(wanderer_.getPositionDelta().z, 0.0F);
    EXPECT_FALSE(wander(0.0F, "Gone*"));
}

// The one behind it was too near to set out for from the middle.
TEST_F(CWanderTest, OnceThereItStandsThenSetsOutForAnother) {
    make(25.0F);
    make(0.0F);
    EXPECT_TRUE(wander(0.1F));
    wanderer_.setLocation({.position = off(25.0F)});
    EXPECT_FALSE(wander(0.1F));
    EXPECT_TRUE(wander(2.0F));
    EXPECT_LT(wanderer_.getTurnAngleAccumulator(), 0.0F);
}

// Its way looked for again within 2 seconds, and lost: then it picks anew, and finds none.
TEST_F(CWanderTest, OnTheWayItLooksForItsWayAgain) {
    make(25.0F);
    EXPECT_TRUE(wander(0.1F));
    EXPECT_TRUE(wander(2.0F));
    wanderer_.setLocation({.position = off(-15.0F)});
    EXPECT_FALSE(wander(2.0F));
    EXPECT_FALSE(wander(10.0F));
    wanderer_.setLocation({.position = off(0.0F)});
    EXPECT_TRUE(wander(10.0F));
}

// Ten draws of the two, out of reach, and one of how long to wait.
TEST_F(CWanderTest, OneItCantReachIsDrawnTenTimesAtMost) {
    make(40.0F);
    make(-40.0F);
    CTestClasses same;
    classes_.get().setRandomSeed(7);
    same.get().setRandomSeed(7);
    EXPECT_FALSE(wander(0.1F));
    for (int draw = 0; draw < 10; ++draw) {
        static_cast<void>(same.get().getRandomInt(0, 1));
    }
    static_cast<void>(same.get().getRandomFloatFromRange(4.0F, 10.0F));
    EXPECT_EQ(classes_.get().getRandomInt(0, 1000000), same.get().getRandomInt(0, 1000000));
}

} // namespace
} // namespace nocturne::core
