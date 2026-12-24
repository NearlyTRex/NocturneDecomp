#include "core/charactr/healthbarmode.h"
#include "core/charactr/walkstate.h"
#include "core/hero/hero.h"
#include "core/hero/herotask.h"
#include "core/platfrm/platform.h"
#include "core/trigger/trigger.h"
#include "core/vecdir/vecdir.h"
#include "core/zombie/zombie.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/core/scriptfixture.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testhero.h"

#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <utility>

namespace nocturne::core {
namespace {

// A hero Gabriel, a character Mob, an enemy Vamp, a door, a platform Lift and a trigger Trip,
// with no game hero for "$" unless the test adds one.
class CScriptActorsTest : public CScriptFixture {
protected:
    CScriptActorsTest() {
        addActor("Gabriel", kScriptHeroType);
        addActor("Mob", kScriptCharacterType);
        addActor("Vamp", kScriptEnemyType);
        addActor("Door1", kScriptDoorType);
        addActor("Lift", kScriptPlatformType);
        addActor("Trip", kScriptTriggerType);
    }

    // Runs the lines as the script's init section.
    void run(const std::string &lines) {
        givenFile("world\\m1.scr", ":initSection\n" + lines + ":initSectionEnd\n");
        ASSERT_TRUE(script_.loadScript("m1.scr", true));
        script_.executeInitSection();
    }

    // The game's hero, a test hero that keeps its walks.
    CTestHero &addTestHero() {
        auto owned = std::make_unique<CTestHero>(actor_);
        CTestHero &hero = *owned;
        addHero(std::move(owned));
        return hero;
    }

    // The message for an actor of the wrong class.
    static std::string wrongClass(const std::string &name, const std::string &type,
                                  const std::string &needed) {
        return std::format("Actor \"{}\" is of type {}, this command requires an actor of type {}.",
                           name, type, needed);
    }
};

// Without a hero, "$" names nothing, as a variable can, and the rest of the line goes unchecked.
TEST_F(CScriptActorsTest, AnActorMissingThroughAVariablePassesTheRestOver) {
    expectPasses("walkTo(Mob, $) junk\n"
                 "lookAt($, Nobody\n"
                 "lookAt(Mob, $\n"
                 "movePlatform($, 2, 0)\n"
                 "enableHealthBar($, sometimes)\n"
                 "setHeroTask($, dance)\n"
                 "setFocusActor($) junk\n"
                 "setSpeaker($) junk\n"
                 "cancelWalkTo($) junk\n");
}

// An actor variable is unset as the script loads, so it names no one, as "$" without a hero.
TEST_F(CScriptActorsTest, AnUnsetActorVariableNamesNoOne) {
    expectPasses("walkTo(@who, Mob) junk\nholsterWeapon(@hero, bad(\nsay(@who, a.wav, Hi)\n");
    expectSyntaxError("walkTo(@a-b, Mob)\n", 1, "Actor variable name \"@a-b\" is not valid");
}

TEST_F(CScriptActorsTest, WithAHeroTheDollarSignIsChecked) {
    addHero();
    expectPasses("setHeroTask($, guard)\n");
    expectSyntaxError("openDoor($, Mob)\n", 1, wrongClass("Mob", "CTestCharacter", "CDoor"));
}

TEST_F(CScriptActorsTest, AddItemToInventoryTakesAHeroThenAnyActor) {
    expectPasses("addItemToInventory ( Gabriel , Door1 )\n");
    expectSyntaxError("addItemToInventory(Gabriel)\n", 1,
                      "Error parsing addItemToInventory command parms");
    expectSyntaxError("addItemToInventory(Mob, Door1)\n", 1,
                      wrongClass("Mob", "CTestCharacter", "CHero"));
    expectSyntaxError("addItemToInventory(Gabriel, Nothing)\n", 1,
                      "Actor \"Nothing\" does not exist.");
}

TEST_F(CScriptActorsTest, AttachActorToPlatformLooksThePlatformUpFirst) {
    expectPasses("attachActorToPlatform(Door1, Lift)\n");
    expectSyntaxError("attachActorToPlatform(Nobody, Mob)\n", 1,
                      wrongClass("Mob", "CTestCharacter", "CPlatform"));
    expectSyntaxError("attachActorToPlatform(Nobody, Lift)\n", 1,
                      "Actor \"Nobody\" does not exist.");
    expectSyntaxError("attachActorToPlatform Door1\n", 1,
                      "Error parsing attachActorToPlatform command parms");
}

// Either side missing through a variable attaches nothing.
TEST_F(CScriptActorsTest, RunningAttachActorToPlatformAttachesTheActor) {
    auto owned = std::make_unique<CPlatform>(actor_);
    owned->setActorName("Elevator");
    const CPlatform &elevator = *owned;
    mission_.addActorToList(std::move(owned));
    givenFile("world\\m1.scr", ":initSection\nattachActorToPlatform(@who, Elevator)\n"
                               "attachActorToPlatform(Door1, @where)\n"
                               "attachActorToPlatform(Door1, Elevator)\n:initSectionEnd\n");
    ASSERT_TRUE(script_.loadScript("m1.scr", true));
    script_.executeInitSection();
    ASSERT_EQ(elevator.getAttachedActors().size(), 1U);
    EXPECT_EQ(elevator.getAttachedActors()[0]->getActorName(), "Door1");
}

TEST_F(CScriptActorsTest, CancelWalkToTakesACharacterOrAll) {
    expectPasses("cancelWalkTo(all)\ncancelWalkTo(ALL)\ncancelWalkTo(Mob)\n");
    expectSyntaxError("cancelWalkTo(Door1)\n", 1, wrongClass("Door1", "CTestDoor", "CCharacter"));
    expectSyntaxError("cancelWalkTo all\n", 1, "No opening parenthesis");
}

TEST_F(CScriptActorsTest, EnableHealthBarTakesACharacterAndAMode) {
    expectPasses("enableHealthBar(Mob, always)\nenableHealthBar(Vamp, FALSE)\n");
    expectSyntaxError("enableHealthBar(Mob, sometimes)\n", 1,
                      "Invalid health bar mode 'sometimes'");
    expectSyntaxError("enableHealthBar(Door1, true)\n", 1,
                      wrongClass("Door1", "CTestDoor", "CCharacter"));
    expectSyntaxError("enableHealthBar(Mob)\n", 1, "Error parsing enableHealthBar parms");
}

TEST_F(CScriptActorsTest, PressAndReleaseButtonTakeAHeroAndAButton) {
    expectPasses("pressButton( Gabriel , FIRE )\nreleaseButton(Gabriel, useItem)\n"
                 "pressButton($, nothing)\n");
    expectSyntaxError("pressButton(Gabriel, dance)\n", 1, "Invalid button name: dance");
    expectSyntaxError("releaseButton(Mob, fire)\n", 1,
                      wrongClass("Mob", "CTestCharacter", "CHero"));
    expectSyntaxError("pressButton(Gabriel)\n", 1, "Error parsing pressButton() command parms");
    expectSyntaxError("releaseButton(Gabriel)\n", 1, "Error parsing releaseButton() command parms");
}

// A character missing through a variable passes before its model is needed.
TEST_F(CScriptActorsTest, GestureNeedsTheModelWhichIsNotPortedYet) {
    expectPasses("gesture($, wave)\n");
    expectQuit("gesture(Mob, wave)\n", "CScript::step checking gesture is not ported yet");
    expectSyntaxError("gesture(Door1, wave)\n", 1, wrongClass("Door1", "CTestDoor", "CCharacter"));
    expectSyntaxError("gesture(Mob)\n", 1, "Error parsing gesture command parms");
}

// The condition is all but the last character after the comma.
TEST_F(CScriptActorsTest, HolsterWeaponTakesAHeroAndACondition) {
    expectPasses("holsterWeapon(Gabriel)\nholsterWeapon( Gabriel , isDead(Mob))\n"
                 "holsterWeapon($, junk\n");
    expectSyntaxError("holsterWeapon(Mob)\n", 1, wrongClass("Mob", "CTestCharacter", "CHero"));
    expectSyntaxError("holsterWeapon(Gabriel, unknown(1))\n", 1, "Invalid meta-function");
    expectSyntaxError("holsterWeapon(Gabriel, flag]\n", 1,
                      "Missing closing ')' in holsterWeapon command");
    expectSyntaxError("holsterWeapon(Gabriel\n", 1, "Missing closing ')' in holsterWeapon command");
    expectSyntaxError("holsterWeapon(Gabriel,)\n", 1, "Error parsing holsterWeapon command parms");
    expectSyntaxError("holsterWeapon Gabriel\n", 1, "Error parsing holsterWeapon command parms");
}

TEST_F(CScriptActorsTest, GetTriggerActorTakesAVariableAndATrigger) {
    expectPasses("getTriggerActor(@who, Trip)\n");
    expectSyntaxError("getTriggerActor(who, Trip)\n", 1, "Actor variable name must begin with '@'");
    expectSyntaxError("getTriggerActor(@who, Door1)\n", 1,
                      wrongClass("Door1", "CTestDoor", "CTrigger"));
    expectSyntaxError("getTriggerActor(@who)\n", 1, "Error parsing getTriggerActor command parms");
}

// A trigger missing through a variable, or not a real one, stores nothing.
TEST_F(CScriptActorsTest, RunningGetTriggerActorStoresWhoSetTheTriggerOff) {
    CTestClasses classes;
    CTestHero hero{classes.get()};
    hero.setActorName("Gabe");
    classes.getMission().setHeroes({&hero});
    auto owned = std::make_unique<CTrigger>(classes.get());
    owned->setActorName("Gate");
    owned->setup();
    owned->process(0.0F);
    ASSERT_EQ(owned->getTriggeringActor(), &hero);
    const CTrigger &gate = *owned;
    mission_.addActorToList(std::move(owned));
    set_.setActors({&hero});
    givenFile("world\\m1.scr", ":initSection\ngetTriggerActor(@who, @none)\n"
                               "getTriggerActor(@who, Trip)\n"
                               "getTriggerActor(@who, Gate)\n:initSectionEnd\n");
    ASSERT_TRUE(script_.loadScript("m1.scr", true));
    EXPECT_EQ(events_.getActorByVarName("@who"), nullptr);
    script_.executeInitSection();
    EXPECT_EQ(events_.getActorByVarName("@who"), &hero);
    // Gone before the classes it would unbind its sounds through.
    mission_.removeActor(gate);
}

// The task by its name, the hero's controls let go; through a variable naming no one, nothing.
TEST_F(CScriptActorsTest, RunningSetHeroTaskSetsTheHerosTask) {
    addHero();
    CHero &hero = common::required(mission_.getHero(0), "the game's hero");
    hero.getPlayerInput().turn_speed = 1.0F;
    givenFile("world\\m1.scr", ":initSection\nsetHeroTask(@nobody, stand)\n"
                               "setHeroTask($, Guard)\n:initSectionEnd\n");
    ASSERT_TRUE(script_.loadScript("m1.scr", true));
    script_.executeInitSection();
    EXPECT_EQ(hero.getAiTask(), EHeroTask::kGuard);
    EXPECT_EQ(hero.getPlayerInput().turn_speed, 0.0F);
}

// The character walks to the target, to it and never hurrying unless told; through a variable
// naming no one, walker or target, nothing.
TEST_F(CScriptActorsTest, RunningWalkToWalksTheCharacterToTheTarget) {
    const CTestHero &hero = addTestHero();
    const CDemonActor &door = common::required(mission_.findActorByName("Door1"), "the door");
    run("walkTo(@nobody, Door1)\nwalkTo($, @nobody)\n");
    EXPECT_EQ(hero.walk_target, nullptr);
    run("walkTo($, Door1)\n");
    EXPECT_EQ(hero.walk_target, &door);
    EXPECT_EQ(hero.walk_distances, std::make_pair(0.0F, 1e10F));
    run("walkTo($, Door1, 2, 3)\n");
    EXPECT_EQ(hero.walk_distances, std::make_pair(2.0F, 3.0F));
}

// The character's walk stops, or every character's in the set; through a variable naming no
// one, nothing.
TEST_F(CScriptActorsTest, RunningCancelWalkToStopsTheWalk) {
    const CTestHero &hero = addTestHero();
    putActorsInSet();
    run("walkTo($, Door1)\ncancelWalkTo(@nobody)\n");
    EXPECT_NE(hero.walk_target, nullptr);
    run("walkTo($, Door1)\ncancelWalkTo($)\n");
    EXPECT_EQ(hero.walk_target, nullptr);
    EXPECT_EQ(hero.walk_distances, std::make_pair(0.0F, 0.0F));
    run("walkTo($, Door1)\ncancelWalkTo(all)\n");
    EXPECT_EQ(hero.walk_target, nullptr);
}

TEST_F(CScriptActorsTest, RunningEnableHealthBarSetsItsMode) {
    const CTestHero &hero = addTestHero();
    run("enableHealthBar($, ALWAYS)\n");
    EXPECT_EQ(hero.getHealthBarMode(), EHealthBarMode::kAlways);
    run("enableHealthBar($, true)\n");
    EXPECT_EQ(hero.getHealthBarMode(), EHealthBarMode::kWhenHurt);
    run("enableHealthBar(@nobody, false)\n");
    EXPECT_EQ(hero.getHealthBarMode(), EHealthBarMode::kWhenHurt);
}

TEST_F(CScriptActorsTest, RunningSetCharacterHealthGivesAShareOfItsMost) {
    const CTestHero &hero = addTestHero();
    run("setCharacterHealth(@nobody, 0.5)\n");
    EXPECT_EQ(hero.getHitPoints(), hero.getMaxHitPoints());
    run("setCharacterHealth($, 0.25)\n");
    EXPECT_EQ(hero.getHitPoints(), hero.getMaxHitPoints() * 0.25F);
}

// The first actor turns about its height to face the second, keeping its pitch and bank.
TEST_F(CScriptActorsTest, RunningSnapToFaceTurnsTheFirstActorToTheSecond) {
    CDemonActor &door = common::required(mission_.findActorByName("Door1"), "the door");
    CDemonActor &mob = common::required(mission_.findActorByName("Mob"), "the character");
    door.setOrientation({.x = 0.25F, .z = 0.5F});
    mob.setLocation({.position = {.x = 3.0F, .z = 3.0F}});
    run("snapToFace(Door1, @nobody)\n");
    EXPECT_EQ(door.getOrientation().y, 0.0F);
    run("snapToFace(Door1, Mob)\n");
    EXPECT_EQ(door.getOrientation().x, 0.25F);
    EXPECT_EQ(door.getOrientation().y,
              convertDirectionVectorToEulerAngles({.x = 3.0F, .z = 3.0F}).y);
    EXPECT_NE(door.getOrientation().y, 0.0F);
    EXPECT_EQ(door.getOrientation().z, 0.5F);
}

TEST_F(CScriptActorsTest, RunningMovePlatformStartsThePlatform) {
    auto owned = std::make_unique<CPlatform>(actor_);
    owned->setActorName("Elevator");
    const CPlatform &elevator = *owned;
    mission_.addActorToList(std::move(owned));
    run("movePlatform(@nowhere, 0.5, 2)\n");
    EXPECT_EQ(elevator.getCurrentMovementRate(), 0.0F);
    run("movePlatform(Elevator, 0.5, 2)\n");
    EXPECT_EQ(elevator.getGoalParam(), 0.5F);
    EXPECT_EQ(elevator.getCurrentMovementRate(), 2.0F);
}

// The focus is the game's hero; only warping it marks the focus changed.
TEST_F(CScriptActorsTest, WarpingTheFocusMarksItChanged) {
    addHero();
    script_.initRuntime();
    ASSERT_TRUE(script_.takeFocusActorChanged());
    events_.executeCommands("warpTo(Door1, 1,2,3)");
    EXPECT_FALSE(script_.takeFocusActorChanged());
    events_.executeCommands("warpTo($, 1,2,3)");
    EXPECT_TRUE(script_.takeFocusActorChanged());
}

TEST_F(CScriptActorsTest, LookAtTakesACharacterAndMaybeATarget) {
    expectPasses("lookAt(Mob)\nlookAt( Mob , Door1 )\n");
    expectSyntaxError("lookAt(Mob\n", 1, "Missing closing ')' in lookAt command");
    expectSyntaxError("lookAt Mob\n", 1, "Error parsing lookAt command parms");
    expectSyntaxError("lookAt(Mob,)\n", 1, "Error parsing lookAt command parms");
    expectSyntaxError("lookAt(Nobody)\n", 1, "Actor \"Nobody\" does not exist.");
    expectSyntaxError("lookAt(Mob, Nobody)\n", 1, "Actor \"Nobody\" does not exist.");
}

TEST_F(CScriptActorsTest, MovePlatformTakesAPositionAlongItsPathAndARate) {
    expectPasses(
        "movePlatform(Lift, 0.5, 2)\nmovePlatform(Lift, 0, 0.1)\nmovePlatform(Lift, 1, 9)\n");
    expectSyntaxError("movePlatform(Lift, 1.5, 2)\n", 1, "Paramater must be in range 0.0 .. 1.0");
    expectSyntaxError("movePlatform(Lift, -0.1, 2)\n", 1, "Paramater must be in range 0.0 .. 1.0");
    expectSyntaxError("movePlatform(Lift, 0.5, 0)\n", 1, "Invalid movement rate 0.000000");
    expectSyntaxError("movePlatform(Lift)\n", 1, "Error parsing movePlatform command parms");
    expectSyntaxError("movePlatform(Door1, 0.5, 1)\n", 1,
                      wrongClass("Door1", "CTestDoor", "CPlatform"));
}

TEST_F(CScriptActorsTest, OpenDoorLooksTheDoorUpFirst) {
    expectPasses("openDoor(Mob, Door1)\n");
    expectSyntaxError("openDoor(Door1, Mob)\n", 1, wrongClass("Mob", "CTestCharacter", "CDoor"));
    expectSyntaxError("openDoor(Door1)\n", 1, "Error parsing openDoor command parms");
}

TEST_F(CScriptActorsTest, RemovingItemsTakesAHero) {
    expectPasses(
        "removeAllItemsFromInventory ( Gabriel )\nremoveItemFromInventory(Gabriel, key)\n");
    expectSyntaxError("removeAllItemsFromInventory(Mob)\n", 1,
                      wrongClass("Mob", "CTestCharacter", "CHero"));
    expectSyntaxError("removeAllItemsFromInventory\n", 1,
                      "Error parsing removeAllItemsFromInventory command parms");
    expectSyntaxError("removeItemFromInventory(Mob, key)\n", 1,
                      wrongClass("Mob", "CTestCharacter", "CHero"));
    expectSyntaxError("removeItemFromInventory(Gabriel)\n", 1,
                      "Error parsing removeItemFromInventory command parms");
}

TEST_F(CScriptActorsTest, SelectWeaponTakesAHeroAndAClass) {
    expectPasses("selectWeapon (Gabriel, CTommyGun)\n");
    expectSyntaxError("selectWeapon(Mob, CTommyGun)\n", 1,
                      wrongClass("Mob", "CTestCharacter", "CHero"));
    expectSyntaxError("selectWeapon(Gabriel)\n", 1, "Error parsing selectWeapon parameters.");
}

// An actor missing through a variable passes, but the rest of the line is still checked.
TEST_F(CScriptActorsTest, SetActorVariableTakesAVariableAndAnActor) {
    expectPasses("setActorVariable(@door, Door1)\nsetActorVariable(@hero, $)\n");
    expectSyntaxError("setActorVariable(@hero, $) junk\n", 1,
                      "Extra characters \" junk\" on line 1");
    expectSyntaxError("setActorVariable(@door, Nobody)\n", 1, "Actor \"Nobody\" does not exist.");
    expectSyntaxError("setActorVariable(door, Door1)\n", 1,
                      "Actor variable name must begin with '@'");
    expectSyntaxError("setActorVariable(@door)\n", 1,
                      "Error parsing setActorVariable command parms");
}

// An actor missing through a variable clears the one set, as clearing it does.
TEST_F(CScriptActorsTest, RunningSetAndClearActorVariableStoreTheActorOrNone) {
    putActorsInSet();
    givenFile("world\\m1.scr", ":initSection\nsetActorVariable(@door, Door1)\n"
                               "setActorVariable(@lift, Lift)\nsetActorVariable(@lift, @none)\n"
                               "setActorVariable(@mob, Mob)\nclearActorVariable(@mob)\n"
                               ":initSectionEnd\n");
    ASSERT_TRUE(script_.loadScript("m1.scr", true));
    script_.executeInitSection();
    ASSERT_NE(events_.getActorByVarName("@door"), nullptr);
    EXPECT_EQ(events_.getActorByVarName("@door")->getActorName(), "Door1");
    EXPECT_EQ(events_.getActorByVarName("@lift"), nullptr);
    EXPECT_EQ(events_.getActorByVarName("@mob"), nullptr);
}

TEST_F(CScriptActorsTest, SetCharacterHealthTakesACharacterAndAShare) {
    expectPasses("setCharacterHealth(Mob, 0.5)\n");
    expectSyntaxError("setCharacterHealth(Door1, 1)\n", 1,
                      wrongClass("Door1", "CTestDoor", "CCharacter"));
    expectSyntaxError("setCharacterHealth(Mob)\n", 1, "Error parsing setCharacterHealth parms");
}

TEST_F(CScriptActorsTest, SetFocusActorTakesAnyActor) {
    expectPasses("setFocusActor(Door1)\n");
    expectSyntaxError("setFocusActor(Nobody)\n", 1, "Actor \"Nobody\" does not exist.");
    expectSyntaxError("setFocusActor Door1\n", 1, "No opening parenthesis");
}

// The actor becomes the focus, marked as a change only the first time.
TEST_F(CScriptActorsTest, RunningSetFocusActorMakesItTheFocus) {
    run("setFocusActor(Door1)\n");
    EXPECT_EQ(script_.getFocusActor(), mission_.findActorByName("Door1"));
    EXPECT_TRUE(script_.takeFocusActorChanged());
    script_.executeInitSection();
    EXPECT_FALSE(script_.takeFocusActorChanged());
}

TEST_F(CScriptActorsTest, SetHeroTaskTakesAHeroAndATask) {
    expectPasses("setHeroTask (Gabriel, STAND)\nsetHeroTask(Gabriel, suspend)\n");
    expectSyntaxError("setHeroTask(Gabriel, dance)\n", 1, "Invalid Task: dance");
    expectSyntaxError("setHeroTask(Mob, follow)\n", 1,
                      wrongClass("Mob", "CTestCharacter", "CHero"));
    expectSyntaxError("setHeroTask(Gabriel)\n", 1, "Error parsing setHeroTask parameters.");
}

TEST_F(CScriptActorsTest, SetVictimTakesAnEnemyAndMaybeACharacterOrDisable) {
    expectPasses("setVictim(Vamp)\nsetVictim(Vamp, Mob)\nsetVictim(Vamp, DISABLE)\n");
    expectSyntaxError("setVictim(Mob)\n", 1, wrongClass("Mob", "CTestCharacter", "CEnemy"));
    expectSyntaxError("setVictim(Vamp, Door1)\n", 1,
                      wrongClass("Door1", "CTestDoor", "CCharacter"));
    expectSyntaxError("setVictim(Vamp, Mob\n", 1, "Missing closing ')' in setVictim command");
}

// With no victim given it chooses for itself; one missing through a variable changes nothing.
TEST_F(CScriptActorsTest, RunningSetVictimGivesTheEnemyItsVictimOrKeepsItFromAny) {
    auto owned = std::make_unique<CZombie>(actor_);
    owned->setActorName("Zed");
    const CZombie &zombie = *owned;
    mission_.addActorToList(std::move(owned));
    CTestHero &hero = addTestHero();
    hero.setActorName("Stranger");
    run("setVictim(Zed, Stranger)\nsetVictim(Zed, @who)\n");
    EXPECT_EQ(zombie.getScriptVictim(), &hero);
    run("setVictim(Zed, Disable)\n");
    EXPECT_EQ(zombie.getScriptVictim(), nullptr);
    EXPECT_TRUE(zombie.isKeptFromVictims());
    run("setVictim(Zed)\n");
    EXPECT_EQ(zombie.getScriptVictim(), nullptr);
    EXPECT_FALSE(zombie.isKeptFromVictims());
}

TEST_F(CScriptActorsTest, SnapToFaceTakesTwoActors) {
    expectPasses("snapToFace(Door1, Mob)\n");
    expectSyntaxError("snapToFace(Door1)\n", 1, "Error snaping turnToFace command parms");
    expectSyntaxError("snapToFace(Nobody, Mob)\n", 1, "Actor \"Nobody\" does not exist.");
    expectSyntaxError("snapToFace(Door1, Nobody)\n", 1, "Actor \"Nobody\" does not exist.");
}

TEST_F(CScriptActorsTest, TurnToFaceTakesACharacterAndATarget) {
    expectPasses("turnToFace(Mob, Door1)\n");
    expectSyntaxError("turnToFace(Door1, Mob)\n", 1,
                      wrongClass("Door1", "CTestDoor", "CCharacter"));
    expectSyntaxError("turnToFace(Mob)\n", 1, "Error parsing turnToFace command parms");
}

// The character turns to face the target where it stands; through a variable naming no one,
// nothing.
TEST_F(CScriptActorsTest, RunningTurnToFaceTurnsTheCharacterToTheTarget) {
    const CTestHero &hero = addTestHero();
    const CDemonActor &door = common::required(mission_.findActorByName("Door1"), "the door");
    run("turnToFace($, @nobody)\nturnToFace(@nobody, Door1)\n");
    EXPECT_EQ(hero.getWalkTarget(), nullptr);
    run("turnToFace($, Door1)\n");
    EXPECT_EQ(hero.getWalkTarget(), &door);
    EXPECT_EQ(hero.getWalkState(), EWalkState::kWalking);
}

TEST_F(CScriptActorsTest, WalkToTakesACharacterATargetAndUpToTwoNumbers) {
    expectPasses("walkTo(Mob, Door1)\nwalkTo(Mob, Door1, 2)\nwalkTo(Mob, Door1 , 2 , 3 )\n");
    expectSyntaxError("walkTo(Mob, Door1, near)\n", 1, "Error parsing walkTo command parms");
    expectSyntaxError("walkTo(Mob, Door1, 2, 3, 4)\n", 1,
                      "Missing closing parenthesis on walkTo parms");
    expectSyntaxError("walkTo(Mob)\n", 1, "Error parsing walkTo command parms");
    expectSyntaxError("walkTo(Door1, Mob)\n", 1, wrongClass("Door1", "CTestDoor", "CCharacter"));
}

} // namespace
} // namespace nocturne::core
