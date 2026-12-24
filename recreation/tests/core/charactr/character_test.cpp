#include "common/error/fatalerror.h"
#include "common/random/watcomrandom.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/actor/savetext.h"
#include "core/ammo/ammotype.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/charactr/deathstate.h"
#include "core/charactr/healthbarmode.h"
#include "core/cloth/clothlist.h"
#include "core/game/game.h"
#include "core/npc/npc.h"
#include "core/platfrm/platform.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/actorrenderfixture.h"
#include "tests/mocks/core/charactermodelfixture.h"
#include "tests/mocks/core/fakeactormission.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/gameparts.h"
#include "tests/mocks/core/mockactorlookup.h"
#include "tests/mocks/core/mockactorsounds.h"
#include "tests/mocks/core/mockdeformablemodels.h"
#include "tests/mocks/core/mockeventconditions.h"
#include "tests/mocks/core/mockfireeffects.h"
#include "tests/mocks/core/mockgoreeffects.h"
#include "tests/mocks/core/mockkeyframedmodels.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testhero.h"
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/sound/mocksfxplayer.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <format>
#include <functional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

namespace nocturne::core {
namespace {

using ::testing::ElementsAre;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

TEST(CCharacter, DerivesFromCDemonActor) {
    static_assert(std::is_base_of_v<CDemonActor, CCharacter>);
}

TEST(CCharacter, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CCharacter>);
}

TEST(CCharacter, IsAbstract) {
    static_assert(std::is_abstract_v<CCharacter>);
}

TEST(CCharacter, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CCharacter::setup), void (CCharacter::*)()>);
    static_assert(std::is_same_v<decltype(&CCharacter::renderOpaque),
                                 int (CCharacter::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CCharacter::renderTransparent),
                                 int (CCharacter::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CCharacter::renderBackground),
                                 void (CCharacter::*)(int, const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CCharacter::getBoundingBox),
                                 CBoundingBox3D *(CCharacter::*)(CBoundingBox3D *)>);
    static_assert(std::is_same_v<decltype(&CCharacter::getCollisionType),
                                 ECollisionType (CCharacter::*)(SCollisionInfo *)>);
    static_assert(std::is_same_v<decltype(&CCharacter::isInMotion), int (CCharacter::*)()>);
    static_assert(std::is_same_v<decltype(&CCharacter::setPositionAndOrientation),
                                 void (CCharacter::*)(common::CVector3f *, common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CCharacter::drop),
                                 void (CCharacter::*)(CDemonActor *, common::CVector3f *)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::spawnFlies), void (CCharacter::*)(int, float)>);
    static_assert(std::is_same_v<decltype(&CCharacter::calculateChecksum),
                                 void (CCharacter::*)(std::uint32_t *)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::archive), void (CCharacter::*)(CActorArchive &)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::applyDamage), void (CCharacter::*)(int, float)>);
    static_assert(std::is_same_v<decltype(&CCharacter::kill),
                                 void (CCharacter::*)(int, common::CVector3f *, float)>);
    static_assert(std::is_same_v<decltype(&CCharacter::isInvulnerable), int (CCharacter::*)()>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::isGrabbable), int (CCharacter::*)(CDemonActor *)>);
    static_assert(std::is_same_v<decltype(&CCharacter::canBeGrabbed),
                                 int (CCharacter::*)(CDemonActor *, int)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::getGrabbed), int (CCharacter::*)(CDemonActor *, int)>);
    static_assert(std::is_same_v<decltype(&CCharacter::releaseFromGrab), void (CCharacter::*)()>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::getGrabber), CDemonActor *(CCharacter::*)()>);
    static_assert(std::is_same_v<decltype(&CCharacter::releaseVictim), void (CCharacter::*)()>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::onVictimLost), void (CCharacter::*)(CDemonActor *)>);
    static_assert(std::is_same_v<decltype(&CCharacter::checkCylinderCollisionWorld),
                                 int (CCharacter::*)(common::CVector3f *, float, SDamageInfo *)>);
    static_assert(std::is_same_v<decltype(&CCharacter::testDamageLine),
                                 int (CCharacter::*)(common::CVector3f *, common::CVector3f *,
                                                     SDamageInfo *, common::CVector3f *)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::processDamage), void (CCharacter::*)(SDamageInfo *)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::getDeathState), EDeathState (CCharacter::*)()>);
    static_assert(std::is_same_v<decltype(&CCharacter::attractActorToward),
                                 int (CCharacter::*)(CDemonActor *, common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CCharacter::canBeAttracted),
                                 int (CCharacter::*)(common::CVector3f *)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::getPartDominantBone), int (CCharacter::*)(int)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::setDoorTarget), void (CCharacter::*)(CDoor *)>);
    static_assert(std::is_same_v<decltype(&CCharacter::clearDoorTarget), void (CCharacter::*)()>);
    static_assert(std::is_same_v<decltype(&CCharacter::hasDoorTarget), int (CCharacter::*)()>);
    static_assert(std::is_same_v<decltype(&CCharacter::dropCarriedObject),
                                 void (CCharacter::*)(int, common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CCharacter::getCarryObjToBodyXForm),
                                 common::CMatrix3x4f *(CCharacter::*)(int, common::CMatrix3x4f *)>);
    static_assert(std::is_same_v<decltype(&CCharacter::setWalkTarget),
                                 void (CCharacter::*)(CDemonActor *, float, float)>);
    static_assert(std::is_same_v<decltype(&CCharacter::setWalkTargetImmediate),
                                 void (CCharacter::*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::setWalkTimeout), void (CCharacter::*)(float)>);
    static_assert(std::is_same_v<decltype(&CCharacter::isWalkComplete), int (CCharacter::*)()>);
    static_assert(std::is_same_v<decltype(&CCharacter::walkToPoint),
                                 int (CCharacter::*)(common::CVector3f *, CPathMap *,
                                                     common::CVector3f *, float, float)>);
    static_assert(std::is_same_v<decltype(&CCharacter::turnTowardPoint),
                                 void (CCharacter::*)(common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CCharacter::moveAndCollide),
                                 void (CCharacter::*)(const common::CVector3f &)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::needsPhysicsUpdate), bool (CCharacter::*)()>);
    static_assert(std::is_same_v<decltype(&CCharacter::preProcess), void (CCharacter::*)()>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::processCharacter), bool (CCharacter::*)(float)>);
    static_assert(std::is_same_v<decltype(&CCharacter::renderCharacter),
                                 void (CCharacter::*)(const SActorRenderOwners &)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::renderAttachedModels), void (CCharacter::*)()>);
    static_assert(std::is_same_v<decltype(&CCharacter::igniteBone),
                                 void (CCharacter::*)(common::CVector3f *, int, int, float, int)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::processDamageDecals), void (CCharacter::*)()>);
    static_assert(std::is_same_v<decltype(&CCharacter::spawnGoreAtBone),
                                 void (CCharacter::*)(int, int, float)>);
    static_assert(std::is_same_v<decltype(&CCharacter::spawnBloodAtBone),
                                 void (CCharacter::*)(int, int, float)>);
    static_assert(std::is_same_v<decltype(&CCharacter::shatter), void (CCharacter::*)()>);
    static_assert(std::is_same_v<decltype(&CCharacter::dismember),
                                 void (CCharacter::*)(common::CVector3f *, float, int)>);
    static_assert(std::is_same_v<decltype(&CCharacter::detachBodyPart),
                                 void (CCharacter::*)(int, common::CVector3f *, int)>);
    static_assert(std::is_same_v<decltype(&CCharacter::dismemberPartInternal),
                                 void (CCharacter::*)(CBodyPart *, int, int)>);
    static_assert(std::is_same_v<decltype(&CCharacter::followActor),
                                 void (CCharacter::*)(CDemonActor *, float, float, EWalkState &)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::processWalking), int (CCharacter::*)(float)>);
    static_assert(std::is_same_v<decltype(&CCharacter::pickupObjectNow),
                                 void (CCharacter::*)(int, CDemonActor *, float)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::dropAllCarriedObjects), void (CCharacter::*)()>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::updateCarriedObjects), void (CCharacter::*)(float)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::isCarryingAnything), bool (CCharacter::*)() const>);
    static_assert(std::is_same_v<decltype(&CCharacter::initGesture), int (CCharacter::*)(char *)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::computeBoundingBox), void (CCharacter::*)()>);
    static_assert(std::is_same_v<decltype(&CCharacter::findSomethingToLookAt),
                                 void (CCharacter::*)(float, int)>);
    static_assert(std::is_same_v<decltype(&CCharacter::setLookAtTarget),
                                 void (CCharacter::*)(CDemonActor *)>);
    static_assert(std::is_same_v<decltype(&CCharacter::setCharacterOrientation),
                                 void (CCharacter::*)(const common::CVector3f &)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::applyGestureLookAt), void (CCharacter::*)(float)>);
    static_assert(std::is_same_v<decltype(&CCharacter::updateWanderToWaypoint),
                                 int (CCharacter::*)(float, char *)>);
    static_assert(std::is_same_v<decltype(&CCharacter::advanceLayerAction),
                                 int (CCharacter::*)(float &, int)>);
    static_assert(std::is_same_v<decltype(&CCharacter::addLayerAction),
                                 void (CCharacter::*)(int, int, std::string_view, int)>);
    static_assert(std::is_same_v<decltype(&CCharacter::getLayerActionBlendWeight),
                                 float (CCharacter::*)(int)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::chooseNextLayerAction), void (CCharacter::*)(int)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::processSmoking), void (CCharacter::*)(float)>);
    static_assert(std::is_same_v<decltype(&CCharacter::processMotion), int (CCharacter::*)(int)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::moveOutOfHeroWay), int (CCharacter::*)(float)>);
    static_assert(
        std::is_same_v<decltype(&CCharacter::playSoundWithCooldown), void (CCharacter::*)(char *)>);
}

// The ground height of a character that hasn't looked for it.
constexpr float kNoGroundYet = 9999.0F;

// A character of no class but its own, so its calls reach CCharacter's.
class CTestCharacter : public CCharacter {
public:
    using CCharacter::CCharacter;
    using CCharacter::regainHitPoints;
    using CCharacter::setRenderActive;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kType;
    }
};

TEST(CCharacter, ItsRecordIsAVersionSixActorThatMissionsCantCreate) {
    EXPECT_EQ(CCharacter::kType.class_name, "CCharacter");
    EXPECT_EQ(CCharacter::kType.parent_type, &CDemonActor::kType);
    EXPECT_EQ(CCharacter::kType.factory_func, nullptr);
    EXPECT_EQ(CCharacter::kType.latest_version, 6);
    EXPECT_EQ(CCharacter::kType.name_hash, hashClassName("CCharacter"));
}

TEST(CCharacter, ACharacterStartsWithFullHealthCarryingNothing) {
    CTestClasses classes;
    CTestCharacter character(classes.get());
    EXPECT_EQ(character.getHitPoints(), 100.0F);
    EXPECT_EQ(character.getMaxHitPoints(), 100.0F);
    EXPECT_FALSE(character.isCarryingAnything());
    EXPECT_EQ(character.getGrabber(), nullptr);
    EXPECT_EQ(character.getSizeScale(), 1.0F);
    EXPECT_EQ(character.getTalkToMeEvent(), "");
    EXPECT_TRUE(std::as_const(character).getClothList().getFilenames().empty());
}

TEST(CCharacter, ACharacterLooksForItsGroundAUnitAboutAndMovesForAHeroTwentyByFifty) {
    CTestClasses classes;
    const CTestCharacter character(classes.get());
    EXPECT_EQ(character.getGroundProbeRadius(), 1.0F);
    EXPECT_EQ(character.getDetectionRange().min, 20.0F);
    EXPECT_EQ(character.getDetectionRange().max, 50.0F);
    EXPECT_EQ(character.getGroundHeight(), kNoGroundYet);
    EXPECT_FALSE(character.isOnGround());
}

// An actor that says what carries it, and keeps what picks it up.
class CCarriable : public CTestActor {
public:
    using CTestActor::CTestActor;

    CDemonActor *getCarrier() override {
        return carrier;
    }

    void pickup(CDemonActor *carrier_actor) override {
        picked_up_by = carrier_actor;
    }

    CDemonActor *carrier = nullptr;
    CDemonActor *picked_up_by = nullptr;
};

// A character Mob, whose actor fields name the actors Crate and Hook.
// A character that grabs, noting the victim it loses.
class CGrabbingCharacter : public CTestCharacter {
public:
    using CTestCharacter::CTestCharacter;

    void onVictimLost(CDemonActor *lost_actor) override {
        lost = lost_actor;
    }

    CDemonActor *lost = nullptr;
};

class CCharacterArchiveTest : public ::testing::Test {
protected:
    CCharacterArchiveTest() {
        character_.setActorName("Mob");
        crate_.setActorName("Crate");
        hook_.setActorName("Hook");
        ON_CALL(actors_, loadActor)
            .WillByDefault([this](common::CTextScanner &scanner, const CDemonActor &,
                                  std::string_view) -> CDemonActor * {
                const std::string_view line = scanner.readLine();
                if (line.starts_with("\"Crate\"")) {
                    return &crate_;
                }
                if (line.starts_with("\"Grabber\"")) {
                    return &grabber_;
                }
                return line.starts_with("\"Hook\"") ? &hook_ : nullptr;
            });
    }

    // Reads the character's own fields as the version given, after CDemonActor's.
    void readAs(int saved_version, std::string_view fields) {
        classes_.setSavedVersion(CCharacter::kType, saved_version);
        const std::string text = std::format(
            "{{ CCharacter \"Mob\"\n0,0,0,0\n0,0,0\n0\n{}}} CCharacter \"Mob\"\n", fields);
        common::CTextScanner scanner(text);
        character_.load(scanner,
                        {.actor_classes = classes_, .actors = actors_, .crt_random = crt_});
    }

    ::testing::NiceMock<engine::MockGameClock> clock_;
    CGameParts game_parts_{clock_};
    CGame &game_ = game_parts_.getGame();
    common::CWatcomRandom crt_;
    ::testing::NiceMock<MockDeformableModels> models_;
    ::testing::NiceMock<MockKeyFramedModels> keyframed_models_;
    ::testing::NiceMock<MockEventConditions> actor_events_;
    CFakeActorSet actor_set_;
    CFakeActorMission actor_mission_;
    ::testing::NiceMock<sound::MockSfxPlayer> actor_sfx_;
    ::testing::NiceMock<MockActorSounds> actor_sounds_;
    ::testing::NiceMock<MockFireEffects> fire_effects_;
    ::testing::NiceMock<MockGoreEffects> gore_effects_;
    CActor classes_{game_,         crt_,          models_,        keyframed_models_,
                    actor_events_, actor_set_,    actor_mission_, actor_sfx_,
                    actor_sounds_, fire_effects_, gore_effects_,  game_parts_.getConsole()};
    ::testing::NiceMock<MockActorLookup> actors_;
    CTestCharacter character_{classes_};
    CCarriable crate_{kTestBaseType};
    CTestActor hook_{kTestBaseType};
    CGrabbingCharacter grabber_{classes_};
};

// The grabber lets go and is told; with no one holding it, nothing happens.
TEST_F(CCharacterArchiveTest, ReleasedFromAGrabTheGrabberIsToldItLostItsVictim) {
    readAs(6, "50\n0\n\"\"\n\"Grabber\"\n3\n{\n0\n}\n1\n0\n\"\"\n80\n");
    ASSERT_EQ(character_.getGrabber(), &grabber_);
    character_.releaseFromGrab();
    EXPECT_EQ(character_.getGrabber(), nullptr);
    EXPECT_EQ(grabber_.lost, &character_);
    grabber_.lost = nullptr;
    character_.releaseFromGrab();
    EXPECT_EQ(grabber_.lost, nullptr);
}

// Mob carries Crate in its second hand, wears no cloth and is called The Mob.
constexpr std::string_view kCarryingFields =
    "50\n2\n1\n\"Crate\"\n0\n\"(none)\"\n\"\"\n\"(none)\"\n0\n{\n0\n}\n1.5\n2\n\"The Mob\"\n80\n";

TEST_F(CCharacterArchiveTest, SettingUpPicksUpWhatItCarries) {
    readAs(6, kCarryingFields);
    character_.setup();
    EXPECT_EQ(crate_.picked_up_by, &character_);
    EXPECT_EQ(character_.getDescriptiveName(), "The Mob");
}

TEST_F(CCharacterArchiveTest, WhatItAlreadyCarriesIsntPickedUpAgain) {
    readAs(6, kCarryingFields);
    crate_.carrier = &character_;
    character_.setup();
    EXPECT_EQ(crate_.picked_up_by, nullptr);
}

TEST_F(CCharacterArchiveTest, CarryingWhatSomethingElseCarriesIsFatal) {
    readAs(6, kCarryingFields);
    crate_.carrier = &hook_;
    EXPECT_THAT([this] { character_.setup(); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("Mob is carrying Crate, but Crate thinks it is being carried by Hook")));
}

TEST_F(CCharacterArchiveTest, ACharacterWithNoDescriptiveNameIsNamedAfterItsClass) {
    readAs(1, "30\n");
    character_.setup();
    EXPECT_EQ(character_.getDescriptiveName(), "Character");
}

// The disk here holds no cloth.
TEST_F(CCharacterArchiveTest, ItsClothIsLoadedFromTheFilesItLists) {
    readAs(5, "40\n0\n\"\"\n\"(none)\"\n0\n{\n1\n\"coat.cls\"\n}\n2\n");
    EXPECT_THAT(
        [this] { character_.setup(); },
        ThrowsMessage<common::CFatalError>(StrEq("CCloth::load - Unable to open file coat.cls")));
}

// With no model there are no bones to take a box from.
TEST_F(CCharacterArchiveTest, ACharacterWithoutAModelKeepsItsBox) {
    readAs(1, "30\n");
    character_.setup();
    CBoundingBox3D box;
    EXPECT_TRUE(character_.getBoundingBox(&box)->min.equals({}));
    EXPECT_TRUE(box.max.equals({}));
}

// Saved, only the hands that carry something are written, each with its number.
TEST_F(CCharacterArchiveTest, ASavedCharacterWritesTheHandsThatCarry) {
    readAs(6, "50\n1\n1\n\"Crate\"\n\"\"\n\"(none)\"\n0\n{\n0\n}\n1\n0\n\"\"\n80\n");
    CSaveText save;
    character_.save(save, {.actor_classes = classes_, .actors = actors_, .crt_random = crt_});
    EXPECT_THAT(save.getText(),
                ::testing::HasSubstr("\t50\n\t1\n\t1\n\t\"Crate\"\t\t// carry actor\n\t\"\"\n"));
}

TEST_F(CCharacterArchiveTest, ACharacterIsReadWithAllItsFields) {
    readAs(6, "50 // hitPoints\n2 // numCarryHands\n1 // carry hand\n\"Crate\" // carry actor\n"
              "0\n\"(none)\"\n\"ask_mob\" // talkToMeEvent\n\"Hook\" // grabbedBy\n3\n"
              "{ // clothList\n1\n\"coat.cls\"\n}\n1.5 // sizeScale\n2\n\"The Mob\"\n80\n");
    EXPECT_EQ(character_.getHitPoints(), 50.0F);
    EXPECT_EQ(character_.getCarriedActor(0), nullptr);
    EXPECT_EQ(character_.getCarriedActor(1), &crate_);
    EXPECT_TRUE(character_.isCarryingAnything());
    EXPECT_EQ(character_.getTalkToMeEvent(), "ask_mob");
    EXPECT_EQ(character_.getGrabber(), &hook_);
    EXPECT_EQ(character_.getGrabbedType(), 3);
    EXPECT_THAT(character_.getClothList().getFilenames(), ElementsAre("coat.cls"));
    EXPECT_EQ(character_.getSizeScale(), 1.5F);
    EXPECT_EQ(character_.getHealthBarMode(), EHealthBarMode::kAlways);
    EXPECT_EQ(character_.getDescriptiveName(), "The Mob");
    EXPECT_EQ(character_.getMaxHitPoints(), 80.0F);
}

// Hit points regained stop at 100, whatever the most it may have; above 100 it keeps them all.
TEST_F(CCharacterArchiveTest, ACharacterRegainsHitPointsUpToAHundred) {
    readAs(6, "99.5\n0\n\"\"\n\"(none)\"\n0\n{\n0\n}\n1\n0\n\"\"\n150\n");
    character_.regainHitPoints(0.25F);
    EXPECT_EQ(character_.getHitPoints(), 99.75F);
    character_.regainHitPoints(0.5F);
    EXPECT_EQ(character_.getHitPoints(), 100.0F);
    readAs(6, "120\n0\n\"\"\n\"(none)\"\n0\n{\n0\n}\n1\n0\n\"\"\n150\n");
    character_.regainHitPoints(1.0F);
    EXPECT_EQ(character_.getHitPoints(), 120.0F);
}

// Before version 6 the most hit points aren't saved, and are the hit points read.
TEST_F(CCharacterArchiveTest, AnOlderCharacterHasOnlyTheFieldsItsVersionHeld) {
    readAs(5, "40\n0\n\"\"\n\"(none)\"\n0\n{\n0\n}\n2\n");
    EXPECT_EQ(character_.getSizeScale(), 2.0F);
    EXPECT_EQ(character_.getMaxHitPoints(), 40.0F);
    EXPECT_EQ(character_.getHealthBarMode(), EHealthBarMode::kNone);
    readAs(1, "30\n");
    EXPECT_EQ(character_.getHitPoints(), 30.0F);
    EXPECT_EQ(character_.getMaxHitPoints(), 30.0F);
    EXPECT_FALSE(character_.isCarryingAnything());
}

TEST_F(CCharacterArchiveTest, AHandPastTheTwoIsFatal) {
    for (const int hand : {2, -1}) {
        EXPECT_THAT([&] { readAs(2, std::format("50\n1\n{}\n\"Crate\"\n", hand)); },
                    ThrowsMessage<common::CFatalError>(StrEq(
                        std::format("CCharacter::archive - Mob has no carry hand {}", hand))));
    }
}

// Mob, its bar always shown at 50 of 80 hit points and called The Mob, carrying nothing, over
// ground one below.
class CCharacterProcessTest : public CCharacterArchiveTest {
protected:
    CCharacterProcessTest() {
        actor_set_.setGround(-1.0F, nullptr, {.y = 1.0F});
        actor_mission_.setHeroes({&hero_});
        hero_.setLocation({.position = {.x = 1000.0F}});
    }

    void readAlwaysShown() {
        readAs(6, "50\n0\n\"\"\n\"(none)\"\n0\n{\n0\n}\n1\n2\n\"The Mob\"\n80\n");
    }

    CTestHero hero_{classes_};
};

TEST_F(CCharacterProcessTest, ACharacterWhoseBarIsAlwaysShownPostsItForTwoSeconds) {
    readAlwaysShown();
    static_cast<void>(character_.processCharacter(0.1F));
    const CGame::SStatusLine *bar = game_.findStatusDisplay("the mob");
    ASSERT_NE(bar, nullptr);
    EXPECT_EQ(bar->value, 0.625F);
    EXPECT_EQ(bar->timer, 2.0F);
}

TEST_F(CCharacterProcessTest, ACharacterWhoseBarIsntAlwaysShownPostsNone) {
    readAs(6, "50\n0\n\"\"\n\"(none)\"\n0\n{\n0\n}\n1\n1\n\"The Mob\"\n80\n");
    static_cast<void>(character_.processCharacter(0.1F));
    EXPECT_EQ(game_.findStatusDisplay("The Mob"), nullptr);
}

TEST_F(CCharacterProcessTest, ACharacterDrawnIntoTheBackdropPostsItsBarButGoesNoFurther) {
    readAlwaysShown();
    character_.setRenderActive(true);
    EXPECT_FALSE(character_.processCharacter(0.1F));
    EXPECT_NE(game_.findStatusDisplay("The Mob"), nullptr);
    EXPECT_TRUE(actor_set_.getGroundProbes().empty());
}

// The Mob as CCharacterProcessTest reads it, but its bar shown when hurt, and a blow of 10.
class CCharacterDamageTest : public CCharacterProcessTest {
protected:
    CCharacterDamageTest() {
        damage_.damage_amount = 10.0F;
    }

    void readShownWhenHurt(std::string_view hit_points = "50") {
        readAs(6, std::format("{}\n0\n\"\"\n\"(none)\"\n0\n{{\n0\n}}\n1\n1\n\"The Mob\"\n80\n",
                              hit_points));
    }

    SDamageInfo damage_;
};

// The class takes the hit points off; the bar shows what is left.
TEST_F(CCharacterDamageTest, AHurtCharacterShowsItsBarForFiveSeconds) {
    readShownWhenHurt();
    character_.processDamage(&damage_);
    const CGame::SStatusLine *bar = game_.findStatusDisplay("The Mob");
    ASSERT_NE(bar, nullptr);
    EXPECT_EQ(bar->value, 0.625F);
    EXPECT_EQ(bar->timer, 5.0F);
    EXPECT_EQ(character_.getHitPoints(), 50.0F);
}

TEST_F(CCharacterDamageTest, ACharacterWhoseBarIsAlwaysShownShowsNoneForABlow) {
    readAlwaysShown();
    character_.processDamage(&damage_);
    EXPECT_EQ(game_.findStatusDisplay("The Mob"), nullptr);
}

TEST_F(CCharacterDamageTest, ABlowDealingNothingDoesNothing) {
    readShownWhenHurt();
    damage_.damage_amount = 0.0F;
    damage_.damage_type = EDamageType::kExplode;
    character_.processDamage(&damage_);
    EXPECT_EQ(game_.findStatusDisplay("The Mob"), nullptr);
}

// Electrocution only staggers, which nothing reads yet.
TEST_F(CCharacterDamageTest, AnElectrocutedCharacterIsOnlyHurt) {
    readShownWhenHurt();
    damage_.damage_type = EDamageType::kElectrocute;
    character_.processDamage(&damage_);
    EXPECT_NE(game_.findStatusDisplay("The Mob"), nullptr);
}

TEST_F(CCharacterDamageTest, TheHarmsNotPortedYetQuit) {
    readShownWhenHurt();
    const auto struck = [this](EDamageType damage_type) {
        return [this, damage_type] {
            damage_.damage_type = damage_type;
            character_.processDamage(&damage_);
        };
    };
    expectEachQuitsNotPorted("CCharacter", {{"explode", struck(EDamageType::kExplode)},
                                            {"dismember", struck(EDamageType::kFallApart)},
                                            {"dismember", struck(EDamageType::kChopped)},
                                            {"shatter", struck(EDamageType::kShatter)},
                                            {"addDamageDecal", struck(EDamageType::kAttackStake)}});
}

TEST_F(CCharacterDamageTest, FlamingAmmoQuits) {
    readShownWhenHurt();
    damage_.ammo_type = EAmmoType::kFlaming;
    expectEachQuitsNotPorted("CCharacter",
                             {{"igniteBone", [this] { character_.processDamage(&damage_); }}});
}

// Where it lands on the character, the way it was going: a drop for each point of harm by its
// gore, whole ones only, and one more.
TEST_F(CCharacterDamageTest, AGoryBlowDrawsBlood) {
    readShownWhenHurt();
    character_.setLocation({.position = {.x = 5.0F}});
    character_.updateOrientationMatrix();
    damage_.gore_multiplier = 0.79F;
    damage_.impact_direction = {.x = 1.0F, .y = 2.0F, .z = 3.0F};
    damage_.impact_point = {.z = 8.0F};
    const auto is = [](const common::CVector3f &expected) {
        return ::testing::Truly(
            [expected](const common::CVector3f &vector) { return vector.equals(expected); });
    };
    EXPECT_CALL(gore_effects_,
                spawnBloodBurst(is({.x = 6.0F, .y = 2.0F, .z = 3.0F}),
                                ::testing::Optional(is({.z = 8.0F})), 8, EBloodType::kRed));
    character_.processDamage(&damage_);
}

TEST_F(CCharacterDamageTest, ABlowWithNoGoreDrawsNone) {
    readShownWhenHurt();
    EXPECT_CALL(gore_effects_, spawnBloodBurst).Times(0);
    character_.processDamage(&damage_);
}

TEST_F(CCharacterDamageTest, ACharacterWithNoHitPointsLeftQuitsDroppingWhatItCarries) {
    readShownWhenHurt("0");
    expectEachQuitsNotPorted(
        "CCharacter", {{"dropAllCarriedObjects", [this] { character_.processDamage(&damage_); }}});
}

TEST_F(CCharacterProcessTest, ACharacterCarryingSomethingBeforeItKnowsItsGroundQuits) {
    readAs(6, kCarryingFields);
    character_.setup();
    expectEachQuitsNotPorted(
        "CCharacter",
        {{"computePickup", [this] { static_cast<void>(character_.processCharacter(0.1F)); }}});
}

// Its ground is looked for a unit about its place, once.
TEST_F(CCharacterProcessTest, ACharacterFindsItsGroundOnceAndWaitsWithNoHeroNear) {
    character_.setLocation({.position = {.x = 1.0F, .y = 2.0F, .z = 3.0F}});
    EXPECT_FALSE(character_.processCharacter(0.1F));
    EXPECT_FALSE(character_.processCharacter(0.1F));
    ASSERT_EQ(actor_set_.getGroundProbes().size(), 1U);
    EXPECT_THAT(actor_set_.getGroundProbes()[0].position, ::testing::FieldsAre(1.0F, 2.0F, 3.0F));
    EXPECT_EQ(actor_set_.getGroundProbes()[0].radius, 1.0F);
    EXPECT_EQ(character_.getGroundHeight(), -1.0F);
    EXPECT_FALSE(character_.isOnGround());
}

// One walking to an actor keeps on with no hero near, until its walk ends.
TEST_F(CCharacterProcessTest, ACharacterWalkingToAnActorKeepsOnWithNoHeroNear) {
    character_.setWalkTarget(&hero_, 0.0F, 0.0F);
    EXPECT_TRUE(character_.processCharacter(0.1F));
    character_.setWalkTarget(nullptr, 0.0F, 0.0F);
    EXPECT_FALSE(character_.processCharacter(0.1F));
}

// Its line runs down with the frames, and once it has run out the script's speaker is let go of
// it, once.
TEST_F(CCharacterProcessTest, ACharactersLineRunsOutAndLetsTheSpeakerGo) {
    character_.setSpeechTimer(0.15F);
    static_cast<void>(character_.processCharacter(0.1F));
    EXPECT_FLOAT_EQ(character_.getSpeechTimer(), 0.05F);
    EXPECT_TRUE(actor_mission_.getReleasedSpeakers().empty());
    static_cast<void>(character_.processCharacter(0.1F));
    static_cast<void>(character_.processCharacter(0.1F));
    EXPECT_EQ(character_.getSpeechTimer(), 0.0F);
    EXPECT_THAT(actor_mission_.getReleasedSpeakers(), ElementsAre(&character_));
}

// Placed again, it looks again.
TEST_F(CCharacterProcessTest, APlacedCharacterLooksForItsGroundAgain) {
    static_cast<void>(character_.processCharacter(0.1F));
    common::CVector3f place{.y = 5.0F};
    common::CVector3f turn;
    character_.setPositionAndOrientation(&place, &turn);
    EXPECT_EQ(character_.getGroundHeight(), kNoGroundYet);
    static_cast<void>(character_.processCharacter(0.1F));
    EXPECT_EQ(actor_set_.getGroundProbes().size(), 2U);
}

TEST_F(CCharacterProcessTest, ACharacterWithinAHundredthAboveItsGroundIsOnIt) {
    character_.setLocation({.position = {.y = -0.991F}});
    static_cast<void>(character_.processCharacter(0.1F));
    EXPECT_TRUE(character_.isOnGround());
}

TEST_F(CCharacterProcessTest, APlatformRaisesTheCharacterByItsRiseOnce) {
    character_.setLocation({.position = {.y = 1.0F}});
    character_.setPlatformDeltas({.x = 4.0F, .y = 2.0F}, {.y = 0.5F});
    static_cast<void>(character_.processCharacter(0.1F));
    EXPECT_EQ(character_.getLocation().position.y, 3.0F);
    EXPECT_EQ(character_.getLocation().position.x, 0.0F);
    EXPECT_THAT(character_.getPlatformPositionDelta(), ::testing::FieldsAre(4.0F, 0.0F, 0.0F));
    EXPECT_EQ(actor_set_.getGroundProbes()[0].position.y, 3.0F);
}

// On a platform the ground moves, so it is looked for every frame.
TEST_F(CCharacterProcessTest, ACharacterOnAPlatformLooksForItsGroundEachFrameAndMoves) {
    CPlatform platform{classes_};
    actor_set_.setGround(-1.0F, &platform, {.y = 1.0F});
    EXPECT_TRUE(character_.processCharacter(0.1F));
    EXPECT_TRUE(character_.processCharacter(0.1F));
    EXPECT_EQ(actor_set_.getGroundProbes().size(), 2U);
}

// Within 50 across and 20 above or below.
TEST_F(CCharacterProcessTest, ACharacterWithAHeroNearMoves) {
    hero_.setLocation({.position = {.x = 49.0F, .y = 20.0F}});
    EXPECT_TRUE(character_.processCharacter(0.1F));
}

TEST_F(CCharacterProcessTest, ACharacterWithAHeroTooFarAboveWaits) {
    hero_.setLocation({.position = {.y = 20.5F}});
    EXPECT_FALSE(character_.processCharacter(0.1F));
}

// A character holds no victim to let go of, so placing it is the actor's placing.
TEST(CCharacter, PlacingACharacterMovesAndTurnsIt) {
    CTestClasses classes;
    CTestCharacter character(classes.get());
    common::CVector3f place{.x = 1.0F, .y = -2.0F, .z = 3.0F};
    common::CVector3f turn{.x = 0.25F, .y = 0.5F, .z = 0.75F};
    character.setPositionAndOrientation(&place, &turn);
    EXPECT_TRUE(common::isSameVector(character.getLocation().position, place));
    EXPECT_TRUE(common::isSameVector(character.getOrientation(), turn));
}

TEST(CCharacter, ItCanBeHurt) {
    CTestClasses classes;
    CTestCharacter character(classes.get());
    EXPECT_EQ(character.isInvulnerable(), 0);
}

TEST(CCharacter, TheFunctionsNotPortedYetQuit) {
    CTestClasses classes;
    CTestCharacter character(classes.get());
    const NotPortedCalls calls = {
        {"drop", [&] { character.drop(nullptr, nullptr); }},
        {"spawnFlies", [&] { character.spawnFlies(0, 0.0F); }},
        {"calculateChecksum", [&] { character.calculateChecksum(nullptr); }},
        {"applyDamage", [&] { character.applyDamage(0, 0.0F); }},
        {"kill", [&] { character.kill(0, nullptr, 0.0F); }},
        {"isGrabbable", [&] { static_cast<void>(character.isGrabbable(nullptr)); }},
        {"canBeGrabbed", [&] { static_cast<void>(character.canBeGrabbed(nullptr, 0)); }},
        {"getGrabbed", [&] { static_cast<void>(character.getGrabbed(nullptr, 0)); }},
        {"onVictimLost", [&] { character.onVictimLost(nullptr); }},
        {"testDamageLine",
         [&] { static_cast<void>(character.testDamageLine(nullptr, nullptr, nullptr, nullptr)); }},
        {"attractActorToward",
         [&] { static_cast<void>(character.attractActorToward(nullptr, nullptr)); }},
        {"canBeAttracted", [&] { static_cast<void>(character.canBeAttracted(nullptr)); }},
        {"getPartDominantBone", [&] { static_cast<void>(character.getPartDominantBone(0)); }},
        {"dropCarriedObject", [&] { character.dropCarriedObject(0, nullptr); }},
        {"getCarryObjToBodyXForm",
         [&] { static_cast<void>(character.getCarryObjToBodyXForm(0, nullptr)); }},
    };
    EXPECT_EQ(calls.size(), 15U);
    expectEachQuitsNotPorted("CCharacter", calls);
}

// A character that says where a blow met it and whether it was inside, and keeps what hurt it.
class CStruckCharacter : public CTestCharacter {
public:
    using CTestCharacter::CTestCharacter;

    int testCylinderCollision(SCollisionReturnInfo *collision_info, float tolerance) override {
        tested_at = collision_info->position;
        tested_with = tolerance;
        return static_cast<int>(inside);
    }

    void processDamage(SDamageInfo *damage_info) override {
        hurt_by = damage_info;
    }

    bool inside = false;
    common::CVector3f tested_at;
    float tested_with = 0.0F;
    SDamageInfo *hurt_by = nullptr;
};

class CCharacterBlowTest : public ::testing::Test {
protected:
    CCharacterBlowTest() {
        character_.setLocation({.position = {.x = 1.0F, .y = 2.0F, .z = 3.0F}});
        character_.updateOrientationMatrix();
        damage_.damage_amount = 10.0F;
    }

    int strike() {
        return character_.checkCylinderCollisionWorld(&blow_, 0.5F, &damage_);
    }

    CTestClasses classes_;
    CStruckCharacter character_{classes_.get()};
    common::CVector3f blow_{.x = 2.0F, .y = 4.0F, .z = 3.0F};
    SDamageInfo damage_;
};

// Tested in its own space, a blow inside hurts it with the damage it carries.
TEST_F(CCharacterBlowTest, ABlowInsideItsCylinderHurtsIt) {
    character_.inside = true;
    EXPECT_EQ(strike(), 1);
    EXPECT_TRUE(common::isSameVector(character_.tested_at, {.x = 1.0F, .y = 2.0F, .z = 0.0F}));
    EXPECT_EQ(character_.tested_with, 0.5F);
    EXPECT_EQ(character_.hurt_by, &damage_);
    EXPECT_EQ(damage_.damage_amount, 10.0F);
}

TEST_F(CCharacterBlowTest, ABlowThatMissesDoesNoDamage) {
    EXPECT_EQ(strike(), 0);
    EXPECT_EQ(character_.hurt_by, nullptr);
    EXPECT_EQ(damage_.damage_amount, 0.0F);
}

// A character's motions, one state each, with a dying one, a dead one and their look-alikes.
class CCharacterDeathStateTest : public CCharacterModelFixture {
protected:
    static constexpr auto kMotions =
        std::to_array<std::string_view>({"stand", "die_front", "Dead", "deadly", "undie"});

    static constexpr std::array<std::string_view, 1> kHead = {"Bip01 Head"};

    CCharacterDeathStateTest() {
        givenCharacterModel("priest.dfm", kHead, kOnePart, "", kMotions);
        character_.setup();
    }

    EDeathState deathStateIn(int motion_index) {
        character_.getModel().jumpToMotion(motion_index, 0.0F);
        return character_.getDeathState();
    }

    CNPC character_{classes_};
};

// A state starting DIE is dying, and only DEAD itself is dead, in either case.
TEST_F(CCharacterDeathStateTest, TheMotionsStateSaysHowFarThroughDyingItIs) {
    EXPECT_EQ(deathStateIn(0), EDeathState::DEATH_STATE_ALIVE);
    EXPECT_EQ(deathStateIn(1), EDeathState::DEATH_STATE_DYING);
    EXPECT_EQ(deathStateIn(2), EDeathState::DEATH_STATE_DEAD);
    EXPECT_EQ(deathStateIn(3), EDeathState::DEATH_STATE_ALIVE);
    EXPECT_EQ(deathStateIn(4), EDeathState::DEATH_STATE_ALIVE);
}

TEST_F(CCharacterDeathStateTest, ADestroyedCharacterIsDeadWhateverItsMotion) {
    character_.setLifecycleState(EActorLifecycleState::kDestroyed);
    EXPECT_EQ(deathStateIn(0), EDeathState::DEATH_STATE_DEAD);
}

ECollisionType collisionFor(CCharacter &character, ERayType ray_type, SCollisionInfo &info) {
    info = {.ray_type = ray_type};
    return character.getCollisionType(&info);
}

// An NPC's cylinder has no top of its own, so its model's top stands in.
TEST_F(CCharacterDeathStateTest, ABodyMeetsACharacterAsItsCylinder) {
    SCollisionInfo info;
    EXPECT_EQ(collisionFor(character_, ERayType::kBody, info), ECollisionType::kCylinder);
    EXPECT_EQ(info.cylinder_radius, 0.9F);
    EXPECT_EQ(info.cylinder_bottom_y, 1.6F);
    EXPECT_EQ(info.cylinder_top_y, character_.getModel().getBoundingBox().max.y);
    static_cast<void>(deathStateIn(1));
    EXPECT_EQ(collisionFor(character_, ERayType::kBody, info), ECollisionType::kCylinder);
}

TEST_F(CCharacterDeathStateTest, ShotsAndLasersMeetACharacterAsItsModelsMesh) {
    for (const ERayType ray_type : {ERayType::kShot, ERayType::kLaser}) {
        SCollisionInfo info;
        EXPECT_EQ(collisionFor(character_, ray_type, info), ECollisionType::kMesh);
        EXPECT_EQ(info.deformable_model, &character_.getModel());
    }
}

TEST_F(CCharacterDeathStateTest, SightPassesThroughACharacterAndAnythingPassesThroughTheDead) {
    SCollisionInfo info;
    EXPECT_EQ(collisionFor(character_, ERayType::kSight, info), ECollisionType::kNone);
    static_cast<void>(deathStateIn(2));
    EXPECT_EQ(collisionFor(character_, ERayType::kBody, info), ECollisionType::kNone);
}

// A character with a unit box from its place, which the test can mark as drawn into the backdrop.
class CBackdropCharacter : public CTestCharacter {
public:
    using CTestCharacter::CTestCharacter;

    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override {
        *out_box = {.min = {}, .max = {.x = 1.0F, .y = 1.0F, .z = 1.0F}};
        return out_box;
    }
};

class CCharacterBackgroundTest : public CActorRenderFixture {
protected:
    CCharacterBackgroundTest() {
        placeInView(character_);
        markBoxUntested();
    }

    CTestClasses classes_;
    CBackdropCharacter character_{classes_.get()};
};

TEST_F(CCharacterBackgroundTest, ACharacterNotInTheBackdropIsLeftOut) {
    character_.renderBackground(1, render_owners_);
    EXPECT_FALSE(boxTested());
}

// The test body has no model, so drawing it quits as it reaches for one.
void expectTheModelIsDrawn(const std::function<void()> &render) {
    EXPECT_THAT(render, ::testing::ThrowsMessage<common::CFatalError>(::testing::StrEq(
                            "CDeformableModelInstance::getModelPtr - modelPtr=NULL, and no name "
                            "specified.")));
}

TEST_F(CCharacterBackgroundTest, ACharacterInTheBackdropIsDrawnWhileItsBoxIsVisible) {
    character_.setRenderActive(true);
    hideEverything();
    character_.renderBackground(0, render_owners_);
    EXPECT_TRUE(boxTested());
    depths_.fill(kFarthest);
    expectTheModelIsDrawn([this] { character_.renderBackground(0, render_owners_); });
}

// A body in the backdrop isn't drawn again with the opaque actors.
TEST_F(CCharacterBackgroundTest, ACharacterInTheBackdropIsLeftOutOfTheOpaquePass) {
    character_.setRenderActive(true);
    EXPECT_EQ(character_.renderOpaque(render_owners_), 0);
    EXPECT_FALSE(boxTested());
    EXPECT_EQ(character_.renderTransparent(render_owners_), 0);
}

TEST_F(CCharacterBackgroundTest, AHiddenCharacterIsNotDrawnInTheOpaquePass) {
    hideEverything();
    EXPECT_EQ(character_.renderOpaque(render_owners_), 0);
    EXPECT_TRUE(boxTested());
    EXPECT_EQ(character_.renderTransparent(render_owners_), 0);
}

} // namespace
} // namespace nocturne::core
