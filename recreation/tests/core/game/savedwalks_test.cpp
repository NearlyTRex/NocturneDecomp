#include "core/charactr/scriptedwalk.h"
#include "core/charactr/walkstate.h"
#include "core/door/door.h"
#include "core/game/saveblocks.h"
#include "core/game/savedwalks.h"
#include "core/mission/demonmission.h"
#include "core/npc/npc.h"
#include "core/waypoint/waypoint.h"
#include "tests/mocks/core/missionfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::ElementsAre;

constexpr std::string_view kPriestRuns = R"_("Priest","Spot","(none)",2,1.5,5,12.25,0)_";
constexpr std::string_view kDoctorTurns = R"_("Doctor","(none)","Door1",0,0,0,0,1)_";

// A mission of a priest and a doctor, a point and a door they may be sent to.
class CSavedWalksTest : public CMissionFixture {
protected:
    CSavedWalksTest()
        : priest_(add<CNPC>("Priest")), doctor_(add<CNPC>("Doctor")), spot_(add<CWayPoint>("Spot")),
          door_(add<CDoor>("Door1")) {}

    template <typename TActor>
    TActor &add(std::string_view name) {
        auto actor = std::make_unique<TActor>(actor_);
        actor->setActorName(name);
        TActor &added = *actor;
        mission_.addActorToList(std::move(actor));
        return added;
    }

    // The lines as the block of them, loaded.
    void load(const std::vector<std::string> &lines) {
        const std::vector<SSaveBlock> blocks = {{.label = "Other", .lines = {"1"}},
                                                {.label = "Walks", .lines = lines}};
        loadWalks(blocks, mission_);
    }

    CNPC &priest_;
    CNPC &doctor_;
    CWayPoint &spot_;
    CDoor &door_;
};

TEST_F(CSavedWalksTest, WithNoOneOnAWalkThereIsNoBlock) {
    EXPECT_FALSE(saveWalks(mission_).has_value());
}

TEST_F(CSavedWalksTest, EachWalkIsALineOfItsBlock) {
    priest_.resumeWalk({.target = &spot_,
                        .door = nullptr,
                        .state = EWalkState::kRunning,
                        .min_distance = 1.5F,
                        .max_distance = 5.0F,
                        .timeout = 12.25F,
                        .is_turn = false});
    doctor_.resumeWalk({.target = nullptr,
                        .door = &door_,
                        .state = EWalkState::kIdle,
                        .min_distance = 0.0F,
                        .max_distance = 0.0F,
                        .timeout = 0.0F,
                        .is_turn = true});
    const std::optional<SSaveBlock> block = saveWalks(mission_);
    ASSERT_TRUE(block.has_value());
    EXPECT_EQ(block->label, "Walks");
    EXPECT_THAT(block->lines, ElementsAre(kPriestRuns, kDoctorTurns));
}

TEST_F(CSavedWalksTest, ALoadedWalkGoesOn) {
    load({std::string(kPriestRuns), std::string(kDoctorTurns)});
    const std::optional<SScriptedWalk> run = priest_.getScriptedWalk();
    ASSERT_TRUE(run.has_value());
    EXPECT_EQ(run->target, &spot_);
    EXPECT_EQ(run->door, nullptr);
    EXPECT_EQ(run->state, EWalkState::kRunning);
    EXPECT_EQ(run->min_distance, 1.5F);
    EXPECT_EQ(run->max_distance, 5.0F);
    EXPECT_EQ(run->timeout, 12.25F);
    EXPECT_FALSE(run->is_turn);
    const std::optional<SScriptedWalk> turn = doctor_.getScriptedWalk();
    ASSERT_TRUE(turn.has_value());
    EXPECT_EQ(turn->target, nullptr);
    EXPECT_EQ(turn->door, &door_);
    EXPECT_TRUE(turn->is_turn);
}

TEST_F(CSavedWalksTest, ASaveWithoutTheBlockSendsNoOne) {
    loadWalks({}, mission_);
    EXPECT_FALSE(priest_.getScriptedWalk().has_value());
}

// Not a line's fields, no walk's state, or no such walker, target or door, by class as by name.
TEST_F(CSavedWalksTest, ALineThatMakesNoWalkIsPassedOver) {
    for (const std::string_view line : {
             R"_()_",
             R"_("Priest","Spot","(none)",2,1.5)_",
             R"_("Priest","Spot","(none)",-1,1.5,5,12.25,0)_",
             R"_("Priest","Spot","(none)",99,1.5,5,12.25,0)_",
             R"_("Nobody","Spot","(none)",2,1.5,5,12.25,0)_",
             R"_("Spot","Spot","(none)",2,1.5,5,12.25,0)_",
             R"_("Priest","Nowhere","(none)",2,1.5,5,12.25,0)_",
             R"_("Priest","Spot","Spot",2,1.5,5,12.25,0)_",
         }) {
        doctor_.resumeWalk({});
        load({std::string(line), std::string(kDoctorTurns)});
        EXPECT_FALSE(priest_.getScriptedWalk().has_value()) << line;
        EXPECT_TRUE(doctor_.getScriptedWalk().has_value()) << line;
    }
}

} // namespace
} // namespace nocturne::core
