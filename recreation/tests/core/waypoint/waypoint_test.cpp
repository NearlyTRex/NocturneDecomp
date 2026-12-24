#include "common/error/fatalerror.h"
#include "core/actor/demonactortype.h"
#include "core/trigger/trigger.h"
#include "core/waypoint/waypoint.h"
#include "tests/mocks/core/renderownersstandin.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testarchive.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testsavearchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <format>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CWayPoint, DerivesFromCTrigger) {
    static_assert(std::is_base_of_v<CTrigger, CWayPoint>);
}

TEST(CWayPoint, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CWayPoint>);
}

TEST(CWayPoint, IsConcrete) {
    static_assert(!std::is_abstract_v<CWayPoint>);
}

TEST(CWayPoint, Constructors) {
    static_assert(std::is_constructible_v<CWayPoint, CActor &>);
    static_assert(!std::is_default_constructible_v<CWayPoint>);
}

TEST(CWayPoint, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CWayPoint::setup), void (CWayPoint::*)()>);
    static_assert(std::is_same_v<decltype(&CWayPoint::renderOpaque),
                                 int (CWayPoint::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CWayPoint::getActorType),
                                 const CDemonActorType &(CWayPoint::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CWayPoint::archive), void (CWayPoint::*)(CActorArchive &)>);
    static_assert(std::is_same_v<decltype(&CWayPoint::findNearestReachable),
                                 CWayPoint *(CWayPoint::*)(const common::CVector3f &)>);
    static_assert(std::is_same_v<decltype(&CWayPoint::isReachable),
                                 bool (CWayPoint::*)(const common::CVector3f &, bool)>);
}

TEST(CWayPoint, ItsRecordIsVersion2UnderCTriggerAndMissionsCanCreateOne) {
    EXPECT_EQ(CWayPoint::kType.class_name, "CWayPoint");
    EXPECT_EQ(CWayPoint::kType.parent_type, &CTrigger::kType);
    EXPECT_EQ(CWayPoint::kType.latest_version, 2);
    ASSERT_NE(CWayPoint::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CWayPoint::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CWayPoint::kType);
}

TEST(CWayPoint, AWayPointIsAHalfByOneByHalfTriggerLeadingNowhere) {
    CTestClasses classes;
    const CWayPoint waypoint(classes.get());
    EXPECT_EQ(waypoint.getTriggerSize().x, 0.5F);
    EXPECT_EQ(waypoint.getTriggerSize().y, 1.0F);
    EXPECT_EQ(waypoint.getTriggerSize().z, 0.5F);
    EXPECT_TRUE(waypoint.getAdjacentWaypoints().empty());
}

// A trigger's version 1 fields, then the waypoint's own.
class CWayPointArchiveTest : public ::testing::Test {
protected:
    static constexpr std::string_view kTriggerFields = "0\n0.5,1,0.5\n0\n\"\"\n\"\"\n";

    CWayPointArchiveTest() {
        first_.setActorName("WayPoint1");
        second_.setActorName("WayPoint2");
    }

    void read(int saved_version, std::string_view fields) {
        CTestFieldsArchive archive(waypoint_, CWayPoint::kType, saved_version,
                                   std::string(kTriggerFields) + std::string(fields));
        archive.getClasses().setSavedVersion(CTrigger::kType, 1);
        archive.addActor(first_);
        archive.addActor(second_);
        waypoint_.archive(archive.get());
        EXPECT_EQ(waypoint_.getLocation().area_id, CTestFieldsArchive::kArea);
        EXPECT_TRUE(archive.isFinished());
    }

    CTestClasses classes_;
    CWayPoint waypoint_{classes_.get()};
    CTestActor first_{kTestBaseType};
    CTestActor second_{kTestBaseType};
};

TEST_F(CWayPointArchiveTest, AWayPointIsReadWithTheWaypointsItLeadsTo) {
    read(2, "3 // adjCount\n\"WayPoint1\"\n\"Gone\"\n\"WayPoint2\"\n");
    const auto adjacent = waypoint_.getAdjacentWaypoints();
    ASSERT_EQ(adjacent.size(), 3U);
    EXPECT_EQ(adjacent[0], &first_);
    EXPECT_EQ(adjacent[1], nullptr);
    EXPECT_EQ(adjacent[2], &second_);
}

// Saved, the count is the waypoints it leads to, one it lost written as none.
TEST_F(CWayPointArchiveTest, ASavedWayPointWritesTheWaypointsItLeadsTo) {
    read(2, "3\n\"WayPoint1\"\n\"Gone\"\n\"WayPoint2\"\n");
    CTestSaveArchive save(waypoint_);
    waypoint_.archive(save.get());
    EXPECT_THAT(save.getText(), ::testing::EndsWith("3\n\"WayPoint1\"\n"
                                                    "\"(none)\"\n\"WayPoint2\"\n"));
    EXPECT_EQ(waypoint_.getAdjacentWaypoints().size(), 3U);
}

TEST_F(CWayPointArchiveTest, ANegativeCountLeadsNowhere) {
    read(2, "-2\n");
    EXPECT_TRUE(waypoint_.getAdjacentWaypoints().empty());
}

// Version 1 named only the next waypoint, which nothing reads.
TEST_F(CWayPointArchiveTest, AVersionOneWayPointsNextIsDropped) {
    read(1, "\"WayPoint1\" // nextWayPoint\n");
    EXPECT_TRUE(waypoint_.getAdjacentWaypoints().empty());
}

TEST(CWayPoint, AWayPointIsNeverDrawn) {
    CTestClasses classes;
    CWayPoint waypoint(classes.get());
    EXPECT_EQ(waypoint.renderOpaque(CRenderOwnersStandIn().get()), 0);
}

// A waypoint of the creation event given, as a version 7 actor and a version 1 trigger.
void readCreatedBy(CWayPoint &waypoint, CTestArchive &archive) {
    archive.getClasses().setSavedVersion(CDemonActor::kType, 7);
    archive.getClasses().setSavedVersion(CTrigger::kType, 1);
    archive.getClasses().setSavedVersion(CWayPoint::kType, 2);
    waypoint.archive(archive.get());
}

TEST(CWayPoint, AWayPointWithACreationEventIsFatal) {
    CTestClasses classes;
    CWayPoint waypoint(classes.get());
    CTestArchive archive(waypoint,
                         "3,0,0,0\n0,0,0\n0\n1\n\"bell\"\n0\n0.5,1,0.5\n0\n\"\"\n\"\"\n0\n");
    readCreatedBy(waypoint, archive);
    EXPECT_THAT([&] { waypoint.setup(); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("Can't have creation event for waypoint.")));
}

TEST(CWayPoint, AWayPointCreatedAlwaysOrByNothingIsSetUp) {
    CTestClasses classes;
    for (const char *event : {"TRUE", "None", ""}) {
        CWayPoint waypoint(classes.get());
        const std::string text =
            std::format("3,0,0,0\n0,0,0\n0\n1\n\"{}\"\n0\n0.5,1,0.5\n0\n\"\"\n\"\"\n0\n", event);
        CTestArchive archive(waypoint, text);
        readCreatedBy(waypoint, archive);
        waypoint.setup();
        EXPECT_EQ(waypoint.getCreateEvent(), event);
    }
}

} // namespace
} // namespace nocturne::core
