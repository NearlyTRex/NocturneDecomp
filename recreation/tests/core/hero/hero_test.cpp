#include "common/random/watcomrandom.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/actor/savetext.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/deathstate.h"
#include "core/charactr/healthbarmode.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/enemy/enemy.h"
#include "core/game/game.h"
#include "core/gun/gun.h"
#include "core/hero/gasmaskstate.h"
#include "core/hero/hero.h"
#include "core/hero/herocontroltype.h"
#include "core/hero/herotask.h"
#include "core/inv/inventory.h"
#include "core/mobster/mobster.h"
#include "core/path/path.h"
#include "core/path/pathmap.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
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
#include "tests/mocks/core/testenemy.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/sound/mocksfxplayer.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <deque>
#include <format>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

TEST(CHero, DerivesFromCCharacter) {
    static_assert(std::is_base_of_v<CCharacter, CHero>);
}

TEST(CHero, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CHero>);
}

TEST(CHero, IsAbstract) {
    static_assert(std::is_abstract_v<CHero>);
}

TEST(CHero, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CHero::setup), void (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::isInMotion), int (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::testCylinderCollision),
                                 int (CHero::*)(SCollisionReturnInfo *, float)>);
    static_assert(std::is_same_v<decltype(&CHero::testLineIntersection),
                                 int (CHero::*)(common::CVector3f *, common::CVector3f *,
                                                common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CHero::getPathMap), CPathMap *(CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::archive), void (CHero::*)(CActorArchive &)>);
    static_assert(std::is_same_v<decltype(&CHero::kill),
                                 void (CHero::*)(EDamageType, const common::CVector3f *, float)>);
    static_assert(std::is_same_v<decltype(&CHero::isInvulnerable), int (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::isGrabbable), int (CHero::*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CHero::canBeGrabbed), int (CHero::*)(CDemonActor *, int)>);
    static_assert(std::is_same_v<decltype(&CHero::getGrabbed), int (CHero::*)(CDemonActor *, int)>);
    static_assert(std::is_same_v<decltype(&CHero::releaseFromGrab), void (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::createDefaultWeapon), void (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::drawWeapon), void (CHero::*)(int)>);
    static_assert(std::is_same_v<decltype(&CHero::isWeaponDrawn), int (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::reset), void (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::tryInteract), int (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::tryTalkToNearbyCharacter), int (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::tryOpenNearbyDoor), int (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::tryOpenDoor), int (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::tryPullLever), int (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::executeLeverPull), int (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::tryPushNearbyBox), int (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::stopPushingBox), void (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::tryApproachNearbyActor), int (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::stopNearbyInteraction), void (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::tryUseSelectedItem), int (CHero::*)()>);
    static_assert(std::is_same_v<decltype(&CHero::executeObjectPickup), void (CHero::*)(int)>);
    static_assert(
        std::is_same_v<decltype(&CHero::addCarriedItemToInventory), void (CHero::*)(int)>);
    static_assert(
        std::is_same_v<decltype(&CHero::removeMatchingKeys), void (CHero::*)(std::uint32_t)>);
    static_assert(std::is_same_v<decltype(&CHero::setAiTask), void (CHero::*)(EHeroTask)>);
    static_assert(
        std::is_same_v<decltype(&CHero::setControlType), void (CHero::*)(EHeroControlType)>);
    static_assert(std::is_same_v<decltype(&CHero::closestEnemy), CEnemy *(CHero::*)(float *)>);
}

// A hero of no class but its own, so its calls reach CHero's.
class CTestHero : public CHero {
public:
    using CHero::CHero;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kType;
    }

    void drawWeapon(int /*drawn*/) override {}

    int isWeaponDrawn() override {
        return 0;
    }
};

TEST(CHero, ItsRecordIsAVersionTwelveCharacterThatMissionsCantCreate) {
    EXPECT_EQ(CHero::kType.class_name, "CHero");
    EXPECT_EQ(CHero::kType.parent_type, &CCharacter::kType);
    EXPECT_EQ(CHero::kType.factory_func, nullptr);
    EXPECT_EQ(CHero::kType.latest_version, 12);
    EXPECT_EQ(CHero::kType.name_hash, hashClassName("CHero"));
}

TEST(CHero, AHeroIsSteeredByTheGameToKillUntilToldOtherwise) {
    CTestClasses classes;
    const CTestHero hero(classes.get());
    EXPECT_EQ(hero.getControlType(), EHeroControlType::kAi);
    EXPECT_EQ(hero.getAiTask(), EHeroTask::kKill);
    EXPECT_EQ(hero.getGasMaskState(), EGasMaskState::kAway);
    EXPECT_EQ(hero.getHealthBarMode(), EHealthBarMode::kWhenHurt);
    EXPECT_EQ(hero.getObjectToPickUp(), nullptr);
    EXPECT_EQ(hero.getPushedObject(), nullptr);
    EXPECT_FALSE(hero.isFlashlightOn());
}

TEST(CHero, AHeroLooksForItsGroundSixTenthsAboutAndIsAlwaysNearAHero) {
    CTestClasses classes;
    const CTestHero hero(classes.get());
    EXPECT_EQ(hero.getGroundProbeRadius(), 0.6F);
    EXPECT_EQ(hero.getDetectionRange().min, 1e6F);
    EXPECT_EQ(hero.getDetectionRange().max, 1e6F);
}

// The game's [hud.inventory] says whether a hero's panels start in the description view, as
// BW1's and BW3's do; Nocturne's don't.
TEST(CHero, AHerosPanelsStartInTheViewTheGameSays) {
    CTestClasses classes;
    CTestHero nocturnes(classes.get());
    EXPECT_FALSE(nocturnes.getInventory().isDetailView());
    classes.getContent().inventory_detail_view = true;
    CTestHero blair_witchs(classes.get());
    EXPECT_TRUE(blair_witchs.getInventory().isDetailView());
}

// A hero Gabriel, whose actor fields name the actors Box and Hook, read with CCharacter's
// fields as version 1, only its hit points.
class CHeroArchiveTest : public ::testing::Test {
protected:
    // CDemonActor's fields, and a motion state and parts as the archive reads them.
    static constexpr std::string_view kDemonFields = "0,0,0,0\n0,0,0\n0\n";
    static constexpr std::string_view kMotion = "{\n5,2.5\n}\n";
    static constexpr std::string_view kParts = "{\n2\n0 1\n3 4\n}\n";

    CHeroArchiveTest() {
        hero_.setActorName("Gabriel");
        box_.setActorName("Box");
        hook_.setActorName("Hook");
        classes_.setSavedVersion(CCharacter::kType, 1);
        // The inventory's ammunition counter finds its model.
        ON_CALL(keyframed_models_, loadModel(::testing::_))
            .WillByDefault(::testing::ReturnRef(ammo_model_));
        ON_CALL(actors_, loadActor)
            .WillByDefault([this](common::CTextScanner &scanner, const CDemonActor &,
                                  std::string_view) -> CDemonActor * {
                const std::string_view line = scanner.readLine();
                if (line.starts_with("\"Box\"")) {
                    return &box_;
                }
                return line.starts_with("\"Hook\"") ? &hook_ : nullptr;
            });
    }

    void readAs(int saved_version, std::string_view fields) {
        classes_.setSavedVersion(CHero::kType, saved_version);
        const std::string text =
            std::format("{{ CHero \"Gabriel\"\n{}{}}} CHero \"Gabriel\"\n", kDemonFields, fields);
        common::CTextScanner scanner(text);
        hero_.load(scanner, {.actor_classes = classes_, .actors = actors_, .crt_random = crt_});
    }

    // From version 6 the fields end with an inventory, here holding nothing.
    void readWithInventory(int saved_version, const std::string &fields) {
        readAs(saved_version,
               fields + "{ // Inventory\n// fileVersion\n2\n// itemCount\n0\n// currentWeapon\n-1\n"
                        "// battery strength\n40\n// actor name list\n// actor data list\n}\n");
    }

    void expectMotionAndParts() {
        const CDeformableModelInstance &model = hero_.getModel();
        EXPECT_EQ(model.getCurrentMotionIndex(), 5);
        EXPECT_EQ(model.getCurrentFrameNumber(), 2.5F);
        EXPECT_EQ(model.getPartVisibility(0), EPartVisibility::kHidden);
        EXPECT_EQ(model.getPartVisibility(1), EPartVisibility::kShown);
        EXPECT_EQ(model.getPartTextureSet(1), 4);
    }

    ::testing::NiceMock<engine::MockGameClock> clock_;
    CGameParts game_parts_{clock_};
    CGame &game_ = game_parts_.getGame();
    common::CWatcomRandom crt_;
    ::testing::NiceMock<MockDeformableModels> models_;
    ::testing::NiceMock<MockKeyFramedModels> keyframed_models_;
    CKeyFramedModel ammo_model_{game_parts_.getDosIo()};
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
    CTestHero hero_{classes_};
    CTestActor box_{kTestBaseType};
    CTestActor hook_{kTestBaseType};
};

// Saved, the hero's fields end with its inventory, a level in.
TEST_F(CHeroArchiveTest, ASavedHeroEndsWithItsInventory) {
    readWithInventory(12,
                      "60\n{\n\"walk\",2.5\n}\n" + std::string(kParts) +
                          "0\n\"(none)\"\n\"(none)\"\n\"(none)\"\n\"(none)\"\n\"(none)\"\n3\n2\n");
    CSaveText save;
    hero_.save(save, {.actor_classes = classes_, .actors = actors_, .crt_random = crt_});
    EXPECT_THAT(save.getText(),
                ::testing::EndsWith("\t2\n\t{ // Inventory\n"
                                    "\t\t// fileVersion\n\t\t2\n\t\t// itemCount\n\t\t0\n"
                                    "\t\t// currentWeapon\n\t\t-1\n\t\t// battery strength\n"
                                    "\t\t40.000000\n\t\t// actor name list\n"
                                    "\t\t// actor data list\n\t} // End inventory\n"
                                    "} CHero \"Gabriel\"\n"));
}

// A reset hero is on the way to nothing and held by nothing.
TEST_F(CHeroArchiveTest, AResetHeroIsOnTheWayToNothing) {
    readWithInventory(12, "60\n" + std::string(kMotion) + std::string(kParts) +
                              "0\n\"Box\"\n\"Hook\"\n\"Box\"\n\"Hook\"\n\"Box\"\n3\n2\n");
    hero_.reset();
    EXPECT_EQ(hero_.getObjectToPickUp(), nullptr);
    EXPECT_EQ(hero_.getDoorToOpen(), nullptr);
    EXPECT_EQ(hero_.getLeverToPull(), nullptr);
    EXPECT_EQ(hero_.getLadderToClimb(), nullptr);
    EXPECT_EQ(hero_.getPushedObject(), nullptr);
    readAs(5, "60\n" + std::string(kMotion) + std::string(kParts) + "\"Hook\" // grabbedBy\n2\n");
    ASSERT_EQ(hero_.getGrabber(), &hook_);
    hero_.reset();
    EXPECT_EQ(hero_.getGrabber(), nullptr);
}

TEST_F(CHeroArchiveTest, AHeroIsReadWithAllItsFields) {
    readWithInventory(12, "60\n" + std::string(kMotion) + std::string(kParts) +
                              "0 // controlType\n\"Box\" // objectToPickUp\n\"(none)\"\n"
                              "\"(none)\"\n\"Hook\"\n\"Box\"\n3 // AITask\n"
                              "2 // isWearingGasMask\n");
    EXPECT_EQ(hero_.getHitPoints(), 60.0F);
    EXPECT_EQ(hero_.getInventory().getBatteryCharge(), 40.0F);
    expectMotionAndParts();
    EXPECT_EQ(hero_.getControlType(), EHeroControlType::kPlayer);
    EXPECT_EQ(hero_.getObjectToPickUp(), &box_);
    EXPECT_EQ(hero_.getDoorToOpen(), nullptr);
    EXPECT_EQ(hero_.getLeverToPull(), nullptr);
    EXPECT_EQ(hero_.getLadderToClimb(), &hook_);
    EXPECT_EQ(hero_.getPushedObject(), &box_);
    EXPECT_EQ(hero_.getAiTask(), EHeroTask::kGuard);
    EXPECT_EQ(hero_.getGasMaskState(), EGasMaskState::kOnFace);
}

// Version 10 held the keys as a count, and 8 to 10 the names of 32 keys, which are passed over.
TEST_F(CHeroArchiveTest, TheKeysAreReadAndDropped) {
    std::string key_names;
    for (int i = 0; i < 32; ++i) {
        key_names += "\"\"\n";
    }
    readWithInventory(10, "60\n" + std::string(kMotion) + std::string(kParts) +
                              "2\n\"(none)\"\n\"(none)\"\n\"(none)\"\n\"(none)\"\n"
                              "\"(none)\"\n7 // keys\n" +
                              key_names + "4 // AITask\n");
    EXPECT_EQ(hero_.getAiTask(), EHeroTask::kSuspend);
    readWithInventory(8, "60\n" + std::string(kMotion) + std::string(kParts) +
                             "2\n\"(none)\"\n\"(none)\"\n\"(none)\"\n\"(none)\"\n"
                             "\"(none)\"\n" +
                             key_names);
    EXPECT_EQ(hero_.getAiTask(), EHeroTask::kSuspend);
}

// Until version 8 a second grabber came after the parts, which leaves the ordinary grab, and a
// hero before 6 had no inventory.
TEST_F(CHeroArchiveTest, AnOlderHeroHasASecondGrabberAndNoInventory) {
    readAs(5, "60\n" + std::string(kMotion) + std::string(kParts) + "\"Hook\" // grabbedBy\n2\n");
    expectMotionAndParts();
    EXPECT_EQ(hero_.getGrabber(), &hook_);
    EXPECT_EQ(hero_.getGrabbedType(), CCharacter::kOrdinaryGrab);
    EXPECT_EQ(hero_.getControlType(), EHeroControlType::kAi);
    readAs(4, "50\n" + std::string(kMotion) + std::string(kParts) + "\"(none)\"\n");
    EXPECT_EQ(hero_.getHitPoints(), 50.0F);
    EXPECT_EQ(hero_.getGrabber(), nullptr);
}

// Before version 4 a hero held none of CCharacter's fields but its grabber and hit points, which
// came after the parts from version 3; version 2 had only a motion state.
TEST_F(CHeroArchiveTest, AVeryOldHeroHasFewerFields) {
    readAs(3, std::string(kMotion) + std::string(kParts) + "\"Hook\"\n40\n");
    expectMotionAndParts();
    EXPECT_EQ(hero_.getGrabber(), &hook_);
    EXPECT_EQ(hero_.getHitPoints(), 40.0F);
    readAs(2, "{\n\"walk\" , 1\n}\n");
    EXPECT_EQ(hero_.getModel().getCurrentMotionName(), "walk");
    readAs(1, "");
    EXPECT_EQ(hero_.getHitPoints(), 40.0F);
}

// A hero whose model has the motions, each in a state of its name, the first playing.
class CHeroGrabTest : public CCharacterModelFixture {
protected:
    void givenMotions(std::span<const std::string_view> motions) {
        givenCharacterModel("hero.dfm", {}, kOnePart, "", motions);
        hero_.getModel().init("hero.dfm");
        hero_.getModel().preCache();
    }

    [[nodiscard]] int wantedState() {
        return hero_.getModel().getStateIndex();
    }

    CTestHero hero_{classes_};
};

constexpr auto kGrabbedAndStand = std::to_array<std::string_view>({"getgrabbed", "stand"});
// State 0 is the fixture's own, so stand's is 2.
constexpr int kStandState = 2;

TEST_F(CHeroGrabTest, AHeroBeingGrabbedStandsUpAsItIsLetGo) {
    givenMotions(kGrabbedAndStand);
    hero_.releaseFromGrab();
    EXPECT_EQ(wantedState(), kStandState);
}

TEST_F(CHeroGrabTest, AHeroNotBeingGrabbedIsLeftAsItIs) {
    givenMotions(kGrabbedAndStand);
    hero_.getModel().jumpToMotion(1, 0.0F);
    hero_.releaseFromGrab();
    EXPECT_EQ(wantedState(), -1);
}

TEST_F(CHeroGrabTest, AModelThatCantBeGrabbedIsLeftAsItIs) {
    givenMotions(kStandMotion);
    hero_.releaseFromGrab();
    EXPECT_EQ(wantedState(), -1);
}

TEST_F(CHeroGrabTest, AHeroWithoutAModelIsOnlyLetGo) {
    hero_.releaseFromGrab();
    EXPECT_EQ(hero_.getGrabber(), nullptr);
}

// A standing hero, whose cylinder is 0.9 across and from 1.6 to 6 up.
using CHeroCylinderTest = CHeroGrabTest;

TEST_F(CHeroCylinderTest, ABlowIsTestedAgainstAHerosCylinder) {
    givenMotions(kStandMotion);
    SCollisionReturnInfo within{.position = {.x = 0.9F, .y = 6.0F}};
    EXPECT_EQ(hero_.testCylinderCollision(&within, 0.0F), 1);
    SCollisionReturnInfo above{.position = {.y = 6.5F}};
    EXPECT_EQ(hero_.testCylinderCollision(&above, 0.0F), 0);
}

TEST_F(CHeroCylinderTest, ALineIsTestedAgainstAHerosCylinder) {
    givenMotions(kStandMotion);
    common::CVector3f above{.y = 8.0F};
    common::CVector3f higher{.y = 9.0F};
    common::CVector3f within{.y = 4.0F};
    common::CVector3f met;
    EXPECT_EQ(hero_.testLineIntersection(&above, &within, &met), 1);
    EXPECT_FLOAT_EQ(met.y, 6.0F);
    EXPECT_EQ(hero_.testLineIntersection(&above, &higher, &met), 0);
}

// Set up, the hero is named after its class.
using CHeroHealthBarTest = CHeroGrabTest;

TEST_F(CHeroHealthBarTest, AHurtHerosBarShowsButForTheHeroThisMachinePlays) {
    givenMotions(kStandMotion);
    hero_.setup();
    SDamageInfo damage;
    damage.damage_amount = 10.0F;
    actor_mission_.setHeroes({&hero_});
    hero_.processDamage(&damage);
    EXPECT_EQ(game_parts_.getGame().findStatusDisplay("Hero"), nullptr);
    actor_mission_.setHeroes({});
    hero_.processDamage(&damage);
    EXPECT_NE(game_parts_.getGame().findStatusDisplay("Hero"), nullptr);
}

TEST(CHero, AHeroTakesTheControlItIsGiven) {
    CTestClasses classes;
    CTestHero hero(classes.get());
    hero.setControlType(EHeroControlType::kPlayer);
    EXPECT_EQ(hero.getControlType(), EHeroControlType::kPlayer);
}

// A mobster lying dead.
class CDeadMobster : public CMobster {
public:
    using CMobster::CMobster;

    EDeathState getDeathState() override {
        return EDeathState::DEATH_STATE_DEAD;
    }
};

// A hero at the origin among the set's enemies.
class CHeroClosestEnemyTest : public ::testing::Test {
protected:
    CTestEnemy &addEnemy(const common::CVector3f &position) {
        CTestEnemy &enemy = enemies_.emplace_back(classes_.get());
        enemy.setLocation({.position = position});
        return enemy;
    }

    void listEnemies(std::vector<CEnemy *> more = {}) {
        for (CTestEnemy &enemy : enemies_) {
            more.push_back(&enemy);
        }
        classes_.getSet().setEnemies(std::move(more));
    }

    CTestClasses classes_;
    CTestHero hero_{classes_.get()};
    std::deque<CTestEnemy> enemies_;
    float distance_ = 0.0F;
};

TEST_F(CHeroClosestEnemyTest, WithNoEnemyThereIsNoneAtTheMostDistance) {
    listEnemies();
    EXPECT_EQ(hero_.closestEnemy(&distance_), nullptr);
    EXPECT_EQ(distance_, 9999.9F);
}

// One two up is four away, further than one three and a half across; of two as near, the
// first is kept.
TEST_F(CHeroClosestEnemyTest, TheNearestEnemyCountsHeightDouble) {
    addEnemy({.y = 2.0F});
    const CTestEnemy &nearest = addEnemy({.x = 3.5F});
    addEnemy({.z = -3.5F});
    addEnemy({.x = 5.0F});
    listEnemies();
    EXPECT_EQ(hero_.closestEnemy(&distance_), &nearest);
    EXPECT_EQ(distance_, 3.5F);
}

// Its square is held to 9999.9.
TEST_F(CHeroClosestEnemyTest, AnEnemyAHundredAwayIsntFound) {
    addEnemy({.x = 100.0F});
    listEnemies();
    EXPECT_EQ(hero_.closestEnemy(&distance_), nullptr);
    EXPECT_EQ(distance_, 9999.9F);
}

// HeroDummy of HQ-ACT1.MSN sits in a car.
TEST_F(CHeroClosestEnemyTest, TheDeadThePassedOverTheUnaimableAndAMobsterInACarArent) {
    addEnemy({.x = 1.0F}).death_state = EDeathState::DEATH_STATE_DYING;
    addEnemy({.x = 1.0F}).ignored = 1;
    addEnemy({.x = 1.0F}).target_points = 0;
    CMobster in_car(classes_.get());
    CTestActor car(kTestBaseType);
    car.setActorName("Car");
    CTestFieldsArchive archive(in_car, CMobster::kType, 7,
                               "100\n1.1\n0\n1.09231\n\"mobster1.dfm\"\n{\n\"stand\",0\n}\n1\n"
                               "\"(none)\"\n\"Car\"\n1\n1\n\"@ambush\"\n");
    archive.getClasses().setSavedVersion(CEnemy::kType, 4);
    archive.addActor(car);
    in_car.archive(archive.get());
    ASSERT_EQ(in_car.getVehicle(), &car);
    CDeadMobster dead(classes_.get());
    listEnemies({&in_car, &dead});
    EXPECT_EQ(hero_.closestEnemy(&distance_), nullptr);
    EXPECT_EQ(distance_, 9999.9F);
}

TEST(CHero, AShotCantHurtOne) {
    CTestClasses classes;
    CTestHero hero(classes.get());
    EXPECT_EQ(hero.isInvulnerable(), 1);
}

TEST(CHero, TheFunctionsNotPortedYetQuit) {
    CTestClasses classes;
    CTestHero hero(classes.get());
    const NotPortedCalls calls = {
        {"isInMotion", [&] { static_cast<void>(hero.isInMotion()); }},
        {"canBeGrabbed", [&] { static_cast<void>(hero.canBeGrabbed(nullptr, 0)); }},
        {"getGrabbed", [&] { static_cast<void>(hero.getGrabbed(nullptr, 0)); }},
    };
    EXPECT_EQ(calls.size(), 3U);
    expectEachQuitsNotPorted("CHero", calls);
}

TEST(CHero, AnythingMayHuntAHero) {
    CTestClasses classes;
    CTestHero hero(classes.get());
    EXPECT_EQ(hero.isGrabbable(nullptr), 1);
}

// A pistol named Your_weapon with 100 rounds, the only item, carried by the hero and held.
TEST(CHero, AHeroStartsHoldingHisOwnPistol) {
    CTestClasses classes;
    CTestHero hero(classes.get());
    const std::span<const std::unique_ptr<CDemonActor>> items = hero.getInventory().getItems();
    ASSERT_THAT(items, ::testing::SizeIs(1));
    auto *gun = castToClass<CGun>(items[0].get());
    ASSERT_NE(gun, nullptr);
    EXPECT_EQ(gun->getActorName(), "Your_weapon");
    EXPECT_EQ(gun->getAmmoCount(), 100);
    EXPECT_EQ(gun->getCarrier(), &hero);
    EXPECT_EQ(hero.getInventory().getSelectedWeapon(), gun);
}

// Making it again empties the inventory first.
TEST(CHero, MakingItsPistolAgainLeavesOnlyTheNewOne) {
    CTestClasses classes;
    CTestHero hero(classes.get());
    castToClass<CGun>(hero.getInventory().getItems()[0].get())->setAmmoCount(3);
    hero.createDefaultWeapon();
    ASSERT_THAT(hero.getInventory().getItems(), ::testing::SizeIs(1));
    EXPECT_EQ(castToClass<CGun>(hero.getInventory().getItems()[0].get())->getAmmoCount(), 100);
}

// Made with the hero and kept at it once it is set up, for those following it.
TEST(CHero, ItKeepsAPathMapAtItself) {
    CTestClasses classes;
    const std::size_t maps_before = classes.get().getPathMaps().getPathMapCount();
    {
        CTestHero hero(classes.get());
        EXPECT_EQ(classes.get().getPathMaps().getPathMapCount(), maps_before + 1);
        ASSERT_NE(hero.getPathMap(), nullptr);
        hero.setLocation({.position = {.x = 3.5F, .y = 1.5F, .z = -2.5F}});
        hero.CDemonActor::setup();
        EXPECT_TRUE(hero.getPathMap()->isCentredOn({.x = 3, .y = 1, .z = -3}));
    }
    EXPECT_EQ(classes.get().getPathMaps().getPathMapCount(), maps_before);
}

} // namespace
} // namespace nocturne::core
