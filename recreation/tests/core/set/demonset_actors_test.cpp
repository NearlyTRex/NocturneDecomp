#include "common/math/vector3f.h"
#include "core/actor/demonactor.h"
#include "core/charactr/damageinfo.h"
#include "core/game/game.h"
#include "core/npc/npc.h"
#include "core/path/pathmap.h"
#include "core/platfrm/platform.h"
#include "core/set/demonset.h"
#include "core/trigger/trigger.h"
#include "core/waypoint/waypoint.h"
#include "core/zombie/zombie.h"
#include "tests/mocks/core/setparts.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"
#include "tests/mocks/engine/demonrendererfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <format>
#include <numbers>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::ElementsAre;
using ::testing::IsEmpty;

// A trigger of the cause given, read as version 11, asking auto-aim to turn to it or not, raising
// the event given as it goes on.
void readTrigger(CTrigger &trigger, int cause, bool auto_aim_at_me,
                 std::string_view on_event = {}) {
    CTestFieldsArchive archive(
        trigger, CTrigger::kType, 11,
        std::format("0\n1,1,1\n0\n\"{}\"\n\"\"\n{}\n\"\"\n\"\"\n0\n0\n0\n0\n0\n0\n{}\n0\n\"\"\n",
                    on_event, cause, auto_aim_at_me ? 1 : 0));
    trigger.archive(archive.get());
}

class CDemonSetActorsTest : public engine::CDemonRendererFixture {
protected:
    CSetParts set_parts_{dosio_};
    CDemonSet set_{set_parts_.owners(demon_renderer_, three_d_, matrix_, special_, two_d_, screen_,
                                     raw_input_)};
    CTestClasses classes_;
};

TEST_F(CDemonSetActorsTest, ActorsAreSortedByWhatTheyAreAndWhetherTheyAreDrawn) {
    CTestActor plain{kTestBaseType};
    CTestActor hidden{kTestBaseType};
    hidden.setRenderable(false);
    CTestActor see_through{kTestBaseType};
    see_through.setRenderable(false);
    see_through.setTransparent(true);
    CNPC npc{classes_.get()};
    CZombie zombie{classes_.get()};
    CWayPoint waypoint{classes_.get()};
    CTrigger aimed_at{classes_.get()};
    readTrigger(aimed_at, 4, true);
    CTrigger not_aimed_at{classes_.get()};
    readTrigger(not_aimed_at, 4, false);
    CTrigger laser{classes_.get()};
    readTrigger(laser, 5, true);
    set_.setActors({&plain, &hidden, &see_through, &npc, &zombie, &waypoint, &aimed_at,
                    &not_aimed_at, &laser});
    set_.buildActorTypeLists();
    EXPECT_THAT(set_.getRenderableActors(),
                ElementsAre(&plain, &see_through, &npc, &zombie, &waypoint, &aimed_at,
                            &not_aimed_at, &laser));
    EXPECT_THAT(set_.getCharacters(), ElementsAre(&npc, &zombie));
    EXPECT_THAT(set_.getEnemies(), ElementsAre(&zombie));
    EXPECT_THAT(set_.getWaypoints(), ElementsAre(&waypoint));
    EXPECT_THAT(set_.getThreats(), ElementsAre(&zombie, &aimed_at));
}

// A character that keeps the lines it was asked to test a blow along.
class CBlowWitness : public CNPC {
public:
    using CNPC::CNPC;

    int testDamageLine(common::CVector3f *start, common::CVector3f *end, SDamageInfo *damage_info,
                       common::CVector3f *out_hit) override {
        starts.push_back(*start);
        ends.push_back(*end);
        damages.push_back(damage_info->damage_amount);
        hits.push_back(out_hit);
        damage_info->damage_amount = 0.0F;
        return 0;
    }

    std::vector<common::CVector3f> starts;
    std::vector<common::CVector3f> ends;
    std::vector<float> damages;
    std::vector<common::CVector3f *> hits;
};

// Each character is handed its own copy of the blow, so what one takes leaves the next's whole.
TEST_F(CDemonSetActorsTest, EveryCharacterIsAskedWhetherABlowsLineMeetsIt) {
    CBlowWitness first{classes_.get()};
    CBlowWitness second{classes_.get()};
    CTestActor plain{kTestBaseType};
    set_.setActors({&first, &plain, &second});
    set_.buildActorTypeLists();
    SDamageInfo blow;
    blow.damage_amount = 12.0F;
    const common::CVector3f start{.x = 1.0F, .y = 2.0F, .z = 3.0F};
    const common::CVector3f end{.x = 4.0F, .y = 5.0F, .z = 6.0F};
    set_.notifyDamageListeners(start, end, blow);
    for (const CBlowWitness *each : {&first, &second}) {
        ASSERT_EQ(each->starts.size(), 1U);
        EXPECT_TRUE(each->starts[0].equals(start));
        EXPECT_TRUE(each->ends[0].equals(end));
        EXPECT_EQ(each->damages[0], 12.0F);
        EXPECT_EQ(each->hits[0], nullptr);
    }
}

// One stands in its way, the other 10 off.
TEST_F(CDemonSetActorsTest, ABlowsLineDrawsBloodFromTheCharacterItMeets) {
    CTestHero struck{classes_.get()};
    CTestHero missed{classes_.get()};
    missed.setLocation({.position = {.x = 10.0F}});
    struck.updateOrientationMatrix();
    missed.updateOrientationMatrix();
    set_.setActors({&struck, &missed});
    set_.buildActorTypeLists();
    SDamageInfo blow;
    blow.damage_amount = 10.0F;
    EXPECT_CALL(classes_.getGoreEffects(), spawnBloodBurst).Times(1);
    set_.notifyDamageListeners({.y = 8.0F}, {.y = 4.0F}, blow);
}

TEST_F(CDemonSetActorsTest, WhatMovesInTheSetMeetsItsRaytracedGeometry) {
    EXPECT_EQ(&set_.getGeometry(), &set_parts_.raytrace);
}

TEST_F(CDemonSetActorsTest, PathMapsReadTheRaytracedVoxels) {
    EXPECT_EQ(&set_.getVoxels(), &set_parts_.raytrace);
}

TEST_F(CDemonSetActorsTest, SortingAgainStartsTheListsOver) {
    CZombie zombie{classes_.get()};
    CWayPoint waypoint{classes_.get()};
    set_.setActors({&zombie, &waypoint});
    set_.buildActorTypeLists();
    set_.setActors({});
    set_.buildActorTypeLists();
    EXPECT_THAT(set_.getRenderableActors(), IsEmpty());
    EXPECT_THAT(set_.getCharacters(), IsEmpty());
    EXPECT_THAT(set_.getEnemies(), IsEmpty());
    EXPECT_THAT(set_.getWaypoints(), IsEmpty());
    EXPECT_THAT(set_.getThreats(), IsEmpty());
}

TEST_F(CDemonSetActorsTest, OnlyActorsWhoseCollisionIsntDisabledCollide) {
    CTestActor solid{kTestBaseType};
    CTestActor ghost{kTestBaseType};
    ghost.setCollisionDisabled(true);
    CTestActor other{kTestBaseType};
    set_.setActors({&solid, &ghost, &other});
    set_.buildCollidableActorList();
    EXPECT_THAT(set_.getCollidableActors(), ElementsAre(&solid, &other));
    set_.setActors({&ghost});
    set_.buildCollidableActorList();
    EXPECT_THAT(set_.getCollidableActors(), IsEmpty());
}

// An actor that notes its name in the order it is processed, by the frame's time.
class CDemonSetProcessTest : public CDemonSetActorsTest {
protected:
    CDemonSetProcessTest() {
        set_parts_.classes.getGame().slamDT(kFrame);
    }

    void watch(CTestActor &actor, std::string_view name) {
        actor.setActorName(name);
        actor.onProcess([this, &actor](float delta_time) {
            processed_.push_back(actor.getActorName());
            EXPECT_EQ(delta_time, kFrame);
        });
    }

    static constexpr float kFrame = 0.25F;
    std::vector<std::string> processed_;
};

// Lowest order first, those of one order as the set lists them, an actor whose processing is off
// left out.
TEST_F(CDemonSetProcessTest, ActorsProcessByTheirOrder) {
    CTestActor late{kTestBaseType};
    watch(late, "late");
    late.setProcessOrder(150);
    CTestActor first{kTestBaseType};
    watch(first, "first");
    CTestActor early{kTestBaseType};
    watch(early, "early");
    early.setProcessOrder(50);
    CTestActor off{kTestBaseType};
    watch(off, "off");
    off.setProcessDisabled(true);
    CTestActor second{kTestBaseType};
    watch(second, "second");
    set_.setActors({&late, &first, &early, &off, &second});
    set_.processActors();
    EXPECT_THAT(processed_, ElementsAre("early", "first", "second", "late"));
}

// Each is numbered by its place in the list, those not processed too.
TEST_F(CDemonSetProcessTest, EachActorIsNumberedByItsPlaceInTheList) {
    CTestActor first{kTestBaseType};
    CTestActor off{kTestBaseType};
    off.setProcessDisabled(true);
    CTestActor third{kTestBaseType};
    third.setListIndex(7);
    set_.setActors({&first, &off, &third});
    set_.processActors();
    EXPECT_EQ(first.getListIndex(), 0);
    EXPECT_EQ(off.getListIndex(), 1);
    EXPECT_EQ(third.getListIndex(), 2);
}

// The frame's quarter second runs out its time, at most a quarter second less a tick.
TEST_F(CDemonSetProcessTest, EachActorsPathMapIsBroughtToWhereItProcessedTo) {
    CPathMap path_map(set_parts_.classes.get().getPathMaps());
    CTestActor actor{kTestBaseType};
    actor.path_map = &path_map;
    actor.onProcess([&actor](float /*delta_time*/) {
        actor.setLocation({.position = {.x = 60.5F, .y = 0.5F, .z = 50.5F}});
    });
    set_.setActors({&actor});
    set_.processActors();
    EXPECT_TRUE(path_map.isCentredOn({.x = 60, .y = 0, .z = 50}));
}

// A barrier asks which actor is moving through it.
TEST_F(CDemonSetProcessTest, EachActorIsTheProcessingOneWhileItProcesses) {
    CTestActor actor{kTestBaseType};
    const CDemonActor *processing = nullptr;
    actor.onProcess(
        [this, &processing](float /*delta_time*/) { processing = set_.getProcessingActor(); });
    set_.setActors({&actor});
    set_.processActors();
    EXPECT_EQ(processing, &actor);
    EXPECT_EQ(set_.getProcessingActor(), nullptr);
}

// The first pass's order is processed; one below it, or at or past the last, never is.
TEST_F(CDemonSetProcessTest, OrdersOutsideThePassesAreNeverProcessed) {
    CTestActor lowest{kTestBaseType};
    watch(lowest, "lowest");
    lowest.setProcessOrder(-999999);
    CTestActor below{kTestBaseType};
    watch(below, "below");
    below.setProcessOrder(-1000000);
    CTestActor last{kTestBaseType};
    watch(last, "last");
    last.setProcessOrder(999999);
    set_.setActors({&last, &below, &lowest});
    set_.processActors();
    EXPECT_THAT(processed_, ElementsAre("lowest"));
}

// A frame without time processes nothing, and lists nothing to collide.
TEST_F(CDemonSetProcessTest, AFrameWithoutTimeProcessesNothing) {
    CTestActor actor{kTestBaseType};
    watch(actor, "actor");
    set_.setActors({&actor});
    set_parts_.classes.getGame().slamDT(0.0F);
    set_.processActors();
    EXPECT_THAT(processed_, IsEmpty());
    EXPECT_THAT(set_.getCollidableActors(), IsEmpty());
    set_parts_.classes.getGame().slamDT(kFrame);
    set_.processActors();
    EXPECT_THAT(set_.getCollidableActors(), ElementsAre(&actor));
}

// An actor that turns has its angles brought within pi; one that doesn't keeps them as they are.
TEST_F(CDemonSetProcessTest, AnActorThatTurnsHasItsAnglesNormalised) {
    constexpr float kTurned = 7.0F;
    constexpr float kUnnormalised = 4.0F;
    CTestActor turning{kTestBaseType};
    turning.onProcess([&turning](float /*delta_time*/) {
        turning.setOrientation({.x = kTurned, .y = kTurned, .z = kTurned});
    });
    CTestActor still{kTestBaseType};
    still.setOrientation({.x = kUnnormalised, .y = kUnnormalised, .z = kUnnormalised});
    still.onProcess([](float /*delta_time*/) {});
    set_.setActors({&turning, &still});
    set_.processActors();
    const float normalised = kTurned - static_cast<float>(2.0 * std::numbers::pi);
    EXPECT_NEAR(turning.getOrientation().x, normalised, 1e-5F);
    EXPECT_NEAR(turning.getOrientation().y, normalised, 1e-5F);
    EXPECT_NEAR(turning.getOrientation().z, normalised, 1e-5F);
    EXPECT_EQ(still.getOrientation().x, kUnnormalised);
}

// A turn of one angle alone is a turn.
TEST_F(CDemonSetProcessTest, ATurnOfAnyAngleIsATurn) {
    constexpr float kTurned = 7.0F;
    for (float common::CVector3f::*const axis :
         {&common::CVector3f::x, &common::CVector3f::y, &common::CVector3f::z}) {
        CTestActor turning{kTestBaseType};
        turning.onProcess([&turning, axis](float /*delta_time*/) {
            common::CVector3f orientation{};
            orientation.*axis = kTurned;
            turning.setOrientation(orientation);
        });
        set_.setActors({&turning});
        set_.processActors();
        EXPECT_LT(turning.getOrientation().*axis, kTurned);
    }
}

// A platform goes before the actors it carries, a trigger after the actors it watches, and a
// trigger with neither event isn't processed.
TEST_F(CDemonSetProcessTest, PlatformsAndTriggersHaveTheirOwnOrders) {
    EXPECT_EQ(CTestActor{kTestBaseType}.getProcessOrder(), CDemonActor::kDefaultProcessOrder);
    EXPECT_EQ(CPlatform{classes_.get()}.getProcessOrder(), 50);
    CTrigger trigger{classes_.get()};
    EXPECT_EQ(trigger.getProcessOrder(), 150);
    EXPECT_FALSE(trigger.isProcessDisabled());
    trigger.setup();
    EXPECT_TRUE(trigger.isProcessDisabled());
    CTrigger raising{classes_.get()};
    readTrigger(raising, 4, false, "doorOpen");
    raising.setup();
    EXPECT_FALSE(raising.isProcessDisabled());
}

} // namespace
} // namespace nocturne::core
