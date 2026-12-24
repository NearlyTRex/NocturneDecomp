#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "core/trigger/trigger.h"
#include "core/waypoint/waypoint.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/voxelfield.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <format>
#include <initializer_list>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

// A trigger's version 1 fields, before the waypoint's own.
constexpr std::string_view kTriggerFields = "0\n0.5,1,0.5\n0\n\"\"\n\"\"\n";
// Every place is on the ground, a unit a voxel, about the middle of the field's voxels.
constexpr float kGround = 0.5F;
constexpr float kMiddle = 50.5F;

[[nodiscard]] common::CVector3f at(float x, float z = kMiddle, float y = kGround) {
    return {.x = x, .y = y, .z = z};
}

// Waypoints over flat ground, each named for the order it was made in and listed in the set's
// waypoints in that order.
class CWayPointSearchTest : public ::testing::Test {
protected:
    CWayPoint &make(const common::CVector3f &position) {
        auto &waypoint = waypoints_.emplace_back(std::make_unique<CWayPoint>(classes_.get()));
        waypoint->setActorName(std::format("WayPoint{}", waypoints_.size()));
        places_.push_back(position);
        std::vector<CWayPoint *> listed;
        listed.reserve(waypoints_.size());
        for (const auto &each : waypoints_) {
            listed.push_back(each.get());
        }
        classes_.getSet().setWaypoints(std::move(listed));
        return *waypoint;
    }

    // Its waypoints, as its file names them; a null one names an actor there is none of.
    static void lead(CWayPoint &from, std::initializer_list<CDemonActor *> to) {
        std::string fields = std::format("{}\n", to.size());
        for (const CDemonActor *actor : to) {
            fields += std::format("\"{}\"\n", actor == nullptr ? "Gone" : actor->getActorName());
        }
        CTestFieldsArchive archive(from, CWayPoint::kType, 2, std::string(kTriggerFields) + fields);
        archive.getClasses().setSavedVersion(CTrigger::kType, 1);
        for (CDemonActor *actor : to) {
            if (actor != nullptr) {
                archive.addActor(*actor);
            }
        }
        from.archive(archive.get());
    }

    // Each waypoint put at its place and set up.
    void setUpAll() {
        for (std::size_t index = 0; index < waypoints_.size(); ++index) {
            waypoints_.at(index)->setLocation({.position = places_.at(index)});
        }
        for (const auto &waypoint : waypoints_) {
            waypoint->setup();
        }
    }

    // The ground round the column the walker stands on sunk, so no way leads from it.
    void cutOff(const common::CVector3f &walker) {
        const auto x = static_cast<int>(walker.x);
        const auto z = static_cast<int>(walker.z);
        for (const auto &[column_x, column_z] :
             {std::pair{x + 1, z}, std::pair{x - 1, z}, std::pair{x, z + 1}, std::pair{x, z - 1}}) {
            classes_.getSet().getVoxelField().setColumn(column_x, column_z, kPit);
        }
    }

    static constexpr int kPit = -10;

    CTestClasses classes_;
    std::vector<std::unique_ptr<CWayPoint>> waypoints_;
    std::vector<common::CVector3f> places_;
};

TEST_F(CWayPointSearchTest, AWalkerWithinThirtyAcrossAndTenUpOrDownReachesIt) {
    CWayPoint &waypoint = make(at(kMiddle));
    setUpAll();
    EXPECT_TRUE(waypoint.isReachable(at(kMiddle + 30.0F, kMiddle - 30.0F), false));
    EXPECT_TRUE(waypoint.isReachable(at(kMiddle, kMiddle, kGround + 10.0F), false));
    EXPECT_FALSE(waypoint.isReachable(at(kMiddle + 30.5F), false));
    EXPECT_FALSE(waypoint.isReachable(at(kMiddle, kMiddle + 30.5F), false));
    EXPECT_FALSE(waypoint.isReachable(at(kMiddle, kMiddle, kGround + 10.5F), false));
}

// Held tight, the walker must be within 25 across and 8 up or down.
TEST_F(CWayPointSearchTest, HeldTightTheReachIsTwentyFiveAcrossAndEightUpOrDown) {
    CWayPoint &waypoint = make(at(kMiddle));
    setUpAll();
    EXPECT_TRUE(waypoint.isReachable(at(kMiddle - 25.0F, kMiddle + 25.0F), true));
    EXPECT_TRUE(waypoint.isReachable(at(kMiddle, kMiddle, kGround - 8.0F), true));
    EXPECT_FALSE(waypoint.isReachable(at(kMiddle + 25.5F), true));
    EXPECT_FALSE(waypoint.isReachable(at(kMiddle, kMiddle - 25.5F), true));
    EXPECT_FALSE(waypoint.isReachable(at(kMiddle, kMiddle, kGround + 8.5F), true));
}

TEST_F(CWayPointSearchTest, WithNoWayFromTheWalkerItIsOutOfReach) {
    CWayPoint &waypoint = make(at(kMiddle));
    setUpAll();
    const common::CVector3f walker = at(kMiddle + 10.0F);
    cutOff(walker);
    EXPECT_FALSE(waypoint.isReachable(walker, false));
    EXPECT_FALSE(waypoint.isReachable(walker, true));
}

TEST_F(CWayPointSearchTest, AWalkerThatReachesItHeadsForItself) {
    CWayPoint &waypoint = make(at(kMiddle));
    CWayPoint &next = make(at(kMiddle + 20.0F));
    lead(waypoint, {&next});
    setUpAll();
    EXPECT_EQ(waypoint.findNearestReachable(at(kMiddle + 25.0F)), &waypoint);
}

TEST_F(CWayPointSearchTest, OutOfReachAndLeadingNowhereThereIsNone) {
    CWayPoint &waypoint = make(at(kMiddle));
    setUpAll();
    EXPECT_EQ(waypoint.findNearestReachable(at(kMiddle + 40.0F)), nullptr);
}

TEST_F(CWayPointSearchTest, NoneItLeadsToInReachIsNone) {
    CWayPoint &waypoint = make(at(kMiddle));
    CWayPoint &next = make(at(kMiddle + 5.0F));
    lead(waypoint, {&next});
    setUpAll();
    EXPECT_EQ(waypoint.findNearestReachable(at(kMiddle + 40.0F)), nullptr);
}

// Of the two the walker reaches, the one nearer along the waypoints is taken, though further
// from the walker.
TEST_F(CWayPointSearchTest, TheNearestAlongTheWaypointsIsTaken) {
    const float walker = kMiddle + 60.0F;
    CWayPoint &start = make(at(kMiddle));
    CWayPoint &nearer = make(at(kMiddle + 35.0F));
    CWayPoint &further = make(at(kMiddle + 40.0F));
    lead(start, {&further, &nearer});
    lead(nearer, {&start});
    setUpAll();
    EXPECT_EQ(start.findNearestReachable(at(walker)), &nearer);
}

// The first of the set's waypoints is taken when two are as near.
TEST_F(CWayPointSearchTest, OfTwoAsNearTheSetsFirstIsTaken) {
    CWayPoint &start = make(at(kMiddle));
    CWayPoint &first = make(at(kMiddle + 30.0F, kMiddle + 5.0F));
    CWayPoint &second = make(at(kMiddle + 30.0F, kMiddle - 5.0F));
    lead(start, {&second, &first});
    setUpAll();
    EXPECT_EQ(start.findNearestReachable(at(kMiddle + 50.0F)), &first);
}

// A waypoint the search never comes to isn't taken, however near the walker.
TEST_F(CWayPointSearchTest, AWaypointNotLedToIsNotTaken) {
    CWayPoint &start = make(at(kMiddle));
    CWayPoint &next = make(at(kMiddle + 30.0F));
    static_cast<void>(make(at(kMiddle + 45.0F)));
    lead(start, {&next});
    setUpAll();
    EXPECT_EQ(start.findNearestReachable(at(kMiddle + 50.0F)), &next);
}

// A detour of two waypoints puts the middle one 60.3 off; the way along three, found after it has
// been searched, puts it at 35, and it is searched again: the one past it, 4 on, is then 39 off,
// nearer than one led to straight at 40.
TEST_F(CWayPointSearchTest, AWaypointMetAgainNearerIsSearchedAgain) {
    CWayPoint &start = make(at(kMiddle));
    CWayPoint &detour = make(at(kMiddle, kMiddle + 20.0F));
    CWayPoint &first_step = make(at(kMiddle + 12.5F));
    CWayPoint &straight = make(at(kMiddle + 40.0F));
    CWayPoint &middle = make(at(kMiddle + 35.0F));
    CWayPoint &second_step = make(at(kMiddle + 25.0F));
    CWayPoint &past = make(at(kMiddle + 39.0F));
    lead(start, {&detour, &first_step, &straight});
    lead(detour, {&middle});
    lead(first_step, {&second_step});
    lead(second_step, {&middle});
    lead(middle, {&past});
    setUpAll();
    EXPECT_EQ(start.findNearestReachable(at(kMiddle + 68.0F)), &past);
}

// Met nearer while it still waits to be searched, it waits once.
TEST_F(CWayPointSearchTest, AWaypointMetNearerWhileWaitingIsSearchedOnce) {
    CWayPoint &start = make(at(kMiddle));
    CWayPoint &detour = make(at(kMiddle, kMiddle + 20.0F));
    CWayPoint &first_step = make(at(kMiddle + 12.5F));
    CWayPoint &straight = make(at(kMiddle + 40.0F));
    CWayPoint &target = make(at(kMiddle + 35.0F));
    lead(start, {&detour, &first_step, &straight});
    lead(detour, {&target});
    lead(first_step, {&target});
    setUpAll();
    EXPECT_EQ(start.findNearestReachable(at(kMiddle + 60.0F)), &target);
}

TEST_F(CWayPointSearchTest, LeadingToAnActorThatIsNoWaypointIsFatal) {
    CWayPoint &start = make(at(kMiddle));
    CTestActor other(kTestBaseType);
    other.setActorName("Other");
    lead(start, {&other});
    EXPECT_THAT([&] { setUpAll(); }, ::testing::ThrowsMessage<common::CFatalError>(::testing::StrEq(
                                         "CWayPoint::setup - WayPoint1 leads to no waypoint")));
}

TEST_F(CWayPointSearchTest, LeadingToNoActorIsFatal) {
    CWayPoint &start = make(at(kMiddle));
    lead(start, {nullptr});
    EXPECT_THAT([&] { setUpAll(); }, ::testing::ThrowsMessage<common::CFatalError>(::testing::StrEq(
                                         "CWayPoint::setup - WayPoint1 leads to no waypoint")));
}

} // namespace
} // namespace nocturne::core
