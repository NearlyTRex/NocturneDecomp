#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "common/random/watcomrandom.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/ammo/ammotype.h"
#include "core/box/boundingbox3d.h"
#include "core/box/box.h"
#include "core/dglobe/demonglobe.h"
#include "core/dglobe/globecorona.h"
#include "core/dlight/demonlight.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/game/flashlightrange.h"
#include "core/game/game.h"
#include "core/hero/hero.h"
#include "core/icepick/icepick.h"
#include "core/weapon/weapon.h"
#include "core/weapon/weaponstate.h"
#include "core/weapon/weapontype.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/fakeactormission.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/gameparts.h"
#include "tests/mocks/core/keyframedactorfixture.h"
#include "tests/mocks/core/lightparts.h"
#include "tests/mocks/core/mockactorlookup.h"
#include "tests/mocks/core/mockactorsounds.h"
#include "tests/mocks/core/mockdeformablemodels.h"
#include "tests/mocks/core/mockeventconditions.h"
#include "tests/mocks/core/mockfireeffects.h"
#include "tests/mocks/core/mockkeyframedmodels.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/setparts.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testhero.h"
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/engine/podfixture.h"
#include "tests/mocks/sound/mocksfxplayer.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <format>
#include <numbers>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

TEST(CWeapon, DerivesFromCDemonActor) {
    static_assert(std::is_base_of_v<CDemonActor, CWeapon>);
}

TEST(CWeapon, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CWeapon>);
}

TEST(CWeapon, IsAbstract) {
    static_assert(std::is_abstract_v<CWeapon>);
}

TEST(CWeapon, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CWeapon::setup), void (CWeapon::*)()>);
    static_assert(std::is_same_v<decltype(&CWeapon::process), void (CWeapon::*)(float)>);
    static_assert(std::is_same_v<decltype(&CWeapon::renderOpaque),
                                 int (CWeapon::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CWeapon::getBoundingBox),
                                 CBoundingBox3D *(CWeapon::*)(CBoundingBox3D *)>);
    static_assert(std::is_same_v<decltype(&CWeapon::getCollisionType),
                                 ECollisionType (CWeapon::*)(SCollisionInfo *)>);
    static_assert(std::is_same_v<decltype(&CWeapon::onPickup), void (CWeapon::*)(CDemonActor *)>);
    static_assert(std::is_same_v<decltype(&CWeapon::canPickup), int (CWeapon::*)(CDemonActor *)>);
    static_assert(std::is_same_v<decltype(&CWeapon::pickup), void (CWeapon::*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CWeapon::onDropped), void (CWeapon::*)(common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CWeapon::getCarrier), CDemonActor *(CWeapon::*)()>);
    static_assert(std::is_same_v<decltype(&CWeapon::archive), void (CWeapon::*)(CActorArchive &)>);
    static_assert(std::is_same_v<decltype(&CWeapon::onFired), void (CWeapon::*)()>);
    static_assert(std::is_same_v<decltype(&CWeapon::setWeaponState), void (CWeapon::*)(int)>);
    static_assert(std::is_same_v<decltype(&CWeapon::getMuzzlePoint),
                                 common::CVector3f *(CWeapon::*)(common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CWeapon::fire), int (CWeapon::*)()>);
    static_assert(std::is_same_v<decltype(&CWeapon::isReadyToFire), int (CWeapon::*)()>);
    static_assert(std::is_same_v<decltype(&CWeapon::getDamage), float (CWeapon::*)()>);
    static_assert(std::is_same_v<decltype(&CWeapon::renderAimBeam), void (CWeapon::*)()>);
    static_assert(std::is_same_v<decltype(&CWeapon::updateLighting), void (CWeapon::*)()>);
}

TEST(CWeapon, ItsRecordIsVersion7UnderCDemonActor) {
    EXPECT_EQ(CWeapon::kType.class_name, "CWeapon");
    EXPECT_EQ(CWeapon::kType.parent_type, &CDemonActor::kType);
    EXPECT_EQ(CWeapon::kType.factory_func, nullptr);
    EXPECT_EQ(CWeapon::kType.latest_version, 7);
}

// A weapon of no class but its own, so its calls reach CWeapon's.
class CTestWeapon : public CWeapon {
public:
    using CWeapon::CWeapon;
    using CWeapon::getPhysicsBox;
    using CWeapon::setCanAttachLight;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kType;
    }
};

TEST(CWeapon, AWeaponLiesAroundWithTwentyRoundsUntilCarried) {
    CTestClasses classes;
    CTestWeapon weapon{classes.get()};
    EXPECT_TRUE(weapon.isCollisionDisabled());
    EXPECT_EQ(weapon.getModel().getModelName(), "gat.kfm");
    EXPECT_EQ(weapon.getCarrier(), nullptr);
    EXPECT_EQ(weapon.getWeaponState(), EWeaponState::kLyingAround);
    EXPECT_EQ(weapon.getAmmoCount(), 20);
    EXPECT_EQ(weapon.getAmmoType(), EAmmoType::kGeneric);
    EXPECT_EQ(weapon.getSimTimer(), 0.0F);
}

TEST(CWeapon, AWeaponIsAGunFiringAutomaticallyAtTwoHundredUnitsASecondAndHarmingNoOne) {
    CTestClasses classes;
    CTestWeapon weapon{classes.get()};
    EXPECT_EQ(weapon.getWeaponType(), EWeaponType::kGun);
    EXPECT_EQ(weapon.getFireMode(), EFireMode::kAutomatic);
    EXPECT_FALSE(weapon.canPenetrate());
    EXPECT_EQ(weapon.getBoltVelocity(), 200.0F);
    EXPECT_EQ(weapon.getFireCooldownTimer(), 0.0F);
    EXPECT_EQ(weapon.isReadyToFire(), 1);
    EXPECT_EQ(weapon.getDamage(), 0.0F);
}

TEST(CWeapon, FiringSpendsARound) {
    CTestClasses classes;
    CTestWeapon weapon{classes.get()};
    EXPECT_NE(weapon.fire(), 0);
    EXPECT_EQ(weapon.getAmmoCount(), 19);
    EXPECT_EQ(weapon.isReadyToFire(), 1);
}

// The decomp's NOCTURNE_AUTHENTIC_INPUT_REPEAT fix: the original could click every frame.
TEST(CWeapon, AnEmptyWeaponWaitsThreeTenthsOfASecondBeforeItCanClickAgain) {
    CTestClasses classes;
    CTestWeapon weapon{classes.get()};
    weapon.setAmmoCount(0);
    EXPECT_EQ(weapon.fire(), 0);
    EXPECT_EQ(weapon.getAmmoCount(), 0);
    EXPECT_EQ(weapon.getFireCooldownTimer(), 0.3F);
    EXPECT_EQ(weapon.isReadyToFire(), 0);
    weapon.process(0.2F);
    EXPECT_FLOAT_EQ(weapon.getFireCooldownTimer(), 0.1F);
    EXPECT_EQ(weapon.isReadyToFire(), 0);
    weapon.process(0.2F);
    EXPECT_EQ(weapon.getFireCooldownTimer(), 0.0F);
    EXPECT_EQ(weapon.isReadyToFire(), 1);
}

TEST(CWeapon, ItsStateIsSetByNumber) {
    CTestClasses classes;
    CTestWeapon weapon{classes.get()};
    weapon.setWeaponState(std::to_underlying(EWeaponState::kInHand));
    EXPECT_EQ(weapon.getWeaponState(), EWeaponState::kInHand);
}

TEST(CWeapon, FiringLeavesAWeaponOfNoKindAsItWas) {
    CTestClasses classes;
    CTestWeapon weapon{classes.get()};
    weapon.onFired();
    EXPECT_EQ(weapon.getAmmoCount(), 20);
    EXPECT_EQ(weapon.getWeaponState(), EWeaponState::kLyingAround);
    EXPECT_EQ(weapon.getFireCooldownTimer(), 0.0F);
}

// A weapon whose carriedByActor field finds the actor Svetlana.
class CWeaponArchiveTest : public ::testing::Test {
protected:
    CWeaponArchiveTest() {
        carrier_.setActorName("Svetlana");
        ON_CALL(actors_, loadActor)
            .WillByDefault([this](common::CTextScanner &scanner, const CDemonActor &,
                                  std::string_view) -> CDemonActor * {
                return scanner.readLine().starts_with("\"Svetlana\"") ? &carrier_ : nullptr;
            });
    }

    // Reads the weapon's own fields as the version given, after CDemonActor's.
    void readAs(int saved_version, std::string_view fields) {
        classes_.setSavedVersion(CWeapon::kType, saved_version);
        const std::string text = std::format("0,0,0,0\n0,0,0\n0\n{}next", fields);
        common::CTextScanner scanner(text);
        CActorArchive archive(scanner, weapon_,
                              {.actor_classes = classes_, .actors = actors_, .crt_random = crt_});
        weapon_.archive(archive);
        EXPECT_EQ(scanner.readLine(), "next");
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
    CActor classes_{game_,
                    crt_,
                    models_,
                    keyframed_models_,
                    actor_events_,
                    actor_set_,
                    actor_mission_,
                    actor_sfx_,
                    actor_sounds_,
                    fire_effects_,
                    game_parts_.getConsole()};
    ::testing::NiceMock<MockActorLookup> actors_;
    CTestWeapon weapon_{classes_};
    CTestActor carrier_{kTestBaseType};
};

TEST_F(CWeaponArchiveTest, AWeaponIsReadWithAllItsFields) {
    readAs(7,
           "\"gat.kfm\"    // modelName\n\"Svetlana\"\t\t// carriedByActor\n1    // weaponState\n"
           "15    // ammoCount\n3    // ammoType\n2.5    // simTimer\n");
    EXPECT_EQ(weapon_.getModel().getModelName(), "gat.kfm");
    EXPECT_EQ(weapon_.getCarrier(), &carrier_);
    EXPECT_EQ(weapon_.getWeaponState(), EWeaponState::kInInventory);
    EXPECT_EQ(weapon_.getAmmoCount(), 15);
    EXPECT_EQ(weapon_.getAmmoType(), EAmmoType::kSilver);
    EXPECT_EQ(weapon_.getSimTimer(), 2.5F);
}

// Version 5 held a shown name, passed over; before 7 there was no clock, before 4 no state or
// ammunition, and before 3 no carrier.
TEST_F(CWeaponArchiveTest, AnOlderWeaponHasFewerFields) {
    readAs(5, "\"pistol.kfm\"\n\"(none)\"\n2\n6\n1\n\"Pistol\"\n");
    EXPECT_EQ(weapon_.getModel().getModelName(), "pistol.kfm");
    EXPECT_EQ(weapon_.getWeaponState(), EWeaponState::kInHand);
    EXPECT_EQ(weapon_.getSimTimer(), 0.0F);
    readAs(4, "\"a.kfm\"\n\"Svetlana\"\n3\n1\n2\n");
    EXPECT_EQ(weapon_.getWeaponState(), EWeaponState::kOnHook);
    readAs(3, "\"b.kfm\"\n\"(none)\"\n");
    EXPECT_EQ(weapon_.getCarrier(), nullptr);
    EXPECT_EQ(weapon_.getAmmoCount(), 1);
    readAs(2, "\"c.kfm\"\n");
    EXPECT_EQ(weapon_.getModel().getModelName(), "c.kfm");
}

// A hero takes it into the inventory; an ice pick, a hero too, or anyone else carries it.
TEST_F(CWeaponArchiveTest, ALyingWeaponIsTakenByAHeroAndCarriedByAnyoneElse) {
    CTestActor hero{CHero::kType};
    CTestActor ice_pick{CIcePick::kType};
    CTestActor other{kTestBaseType};
    EXPECT_EQ(weapon_.canPickup(&hero), 2);
    EXPECT_EQ(weapon_.canPickup(&ice_pick), 3);
    EXPECT_EQ(weapon_.canPickup(&other), 3);
}

// Only a hero takes one from the inventory or a hand; one on its hook is carried like one lying.
TEST_F(CWeaponArchiveTest, AWeaponNotLyingIsTakenOnlyByAHeroUnlessItHangs) {
    CTestActor hero{CHero::kType};
    CTestActor other{kTestBaseType};
    readAs(4, "\"gat.kfm\"\n\"(none)\"\n2\n1\n0\n");
    EXPECT_EQ(weapon_.canPickup(&hero), 2);
    EXPECT_EQ(weapon_.canPickup(&other), 0);
    readAs(4, "\"gat.kfm\"\n\"(none)\"\n1\n1\n0\n");
    EXPECT_EQ(weapon_.canPickup(&other), 0);
    readAs(4, "\"gat.kfm\"\n\"(none)\"\n3\n1\n0\n");
    EXPECT_EQ(weapon_.canPickup(&other), 3);
}

TEST_F(CWeaponArchiveTest, ACarriedWeaponCantBePickedUp) {
    CTestActor hero{CHero::kType};
    readAs(4, "\"gat.kfm\"\n\"Svetlana\"\n0\n1\n0\n");
    EXPECT_EQ(weapon_.canPickup(&hero), 0);
}

// Its valid box moving faster than 0.5 along its axes, a lying weapon is still flying; at 0.5, or
// with its box not valid, it has landed.
TEST_F(CWeaponArchiveTest, AWeaponStillFlyingCantBePickedUp) {
    CTestActor hero{CHero::kType};
    const auto withBox = [this](std::string_view velocity, int validity) {
        const std::string text =
            std::format("v\n1\ns\n0,0,0\n0,0,0\n1,1,1\n1\n{}\n0,0,0\n{}\n", velocity, validity);
        common::CTextScanner scanner(text);
        weapon_.getPhysicsBox().loadFromFile(scanner);
    };
    withBox("0.3,0.4,0.1", 1);
    EXPECT_EQ(weapon_.canPickup(&hero), 0);
    withBox("0,0.5,0", 1);
    EXPECT_EQ(weapon_.canPickup(&hero), 2);
    withBox("3,4,0", 0);
    EXPECT_EQ(weapon_.canPickup(&hero), 2);
    readAs(4, "\"gat.kfm\"\n\"(none)\"\n3\n1\n0\n");
    withBox("3,4,0", 1);
    EXPECT_EQ(weapon_.canPickup(&hero), 2);
}

// A gun of one frame, one unit wide and high and flat, lying at (1,2,3) unturned.
class CWeaponSetupTest : public engine::CPodFixture {
protected:
    CWeaponSetupTest() {
        givenFile("models\\gat.kfm", "/\n5\n;\n3,1,1,0,1\n;\n1\n;\n0,0,0\n256,0,0\n0,256,0\n"
                                     ";\n0,3, 0,0,0, 1,0,0, 2,0,0\n;\nSKIN.RAW\n");
        classes_.getKeyFramedModel().load("gat.kfm");
        weapon_.setLocation({.position = {.x = 1.0F, .y = 2.0F, .z = 3.0F}});
        weapon_.setOrientation({});
    }

    CTestClasses classes_{dosio_};
    CTestWeapon weapon_{classes_.get()};
};

TEST_F(CWeaponSetupTest, AWeaponOfFiveIsPutInThePhysicsWhereItsFirstFrameSits) {
    EXPECT_EQ(weapon_.getWeight(), 5.0F);
    weapon_.setup();
    const CBox &box = std::as_const(weapon_).getPhysicsBox();
    EXPECT_EQ(box.getValidity(), 1);
    EXPECT_EQ(box.getPosition().x, 1.5F);
    EXPECT_EQ(box.getPosition().y, 2.5F);
    EXPECT_EQ(box.getPosition().z, 3.0F);
    EXPECT_EQ(box.getExtents().x, 1.0F);
    EXPECT_EQ(box.getExtents().y, 1.0F);
    EXPECT_EQ(box.getExtents().z, 0.0F);
    CBoundingBox3D bounds;
    EXPECT_EQ(weapon_.getBoundingBox(&bounds), &bounds);
    EXPECT_EQ(bounds.max.x, 1.0F);
    EXPECT_EQ(bounds.max.y, 1.0F);
}

TEST_F(CWeaponSetupTest, APickedUpWeaponIsCarriedByWhoTookIt) {
    CTestActor carrier{kTestBaseType};
    weapon_.pickup(&carrier);
    weapon_.onPickup(&carrier);
    EXPECT_EQ(weapon_.getCarrier(), &carrier);
}

// A weapon dropped before its model is found lies around, but out of the physics.
TEST_F(CWeaponSetupTest, AWeaponWhoseModelIsntFoundIsLeftOutOfThePhysics) {
    const int validity = std::as_const(weapon_).getPhysicsBox().getValidity();
    weapon_.onDropped(nullptr);
    EXPECT_EQ(std::as_const(weapon_).getPhysicsBox().getValidity(), validity);
    EXPECT_EQ(weapon_.getWeaponState(), EWeaponState::kLyingAround);
    EXPECT_EQ(weapon_.getSimTimer(), 5.0F);
}

// The gun, set up.
class CWeaponDropTest : public CWeaponSetupTest {
protected:
    CWeaponDropTest() {
        weapon_.setup();
    }
};

// Dropped, it lies around and is put back into the physics where it is, still, for five seconds.
TEST_F(CWeaponDropTest, ADroppedWeaponLiesAroundInThePhysicsForFiveSeconds) {
    CTestActor carrier{kTestBaseType};
    weapon_.pickup(&carrier);
    weapon_.setWeaponState(std::to_underlying(EWeaponState::kInHand));
    weapon_.onDropped(nullptr);
    EXPECT_EQ(weapon_.getCarrier(), nullptr);
    EXPECT_EQ(weapon_.getWeaponState(), EWeaponState::kLyingAround);
    EXPECT_EQ(weapon_.getSimTimer(), 5.0F);
    const CBox &box = std::as_const(weapon_).getPhysicsBox();
    EXPECT_EQ(box.getValidity(), 1);
    EXPECT_THAT(box.getPosition(), ::testing::FieldsAre(1.5F, 2.5F, 3.0F));
    EXPECT_THAT(box.getLinearVelocity(), ::testing::FieldsAre(0.0F, 0.0F, 0.0F));
}

// Thrown, its box moves at the velocity given, the same along its own axes as it lies unturned.
TEST_F(CWeaponDropTest, AThrownWeaponMovesAtTheVelocityGiven) {
    common::CVector3f velocity{.x = 2.0F, .y = 1.0F, .z = -3.0F};
    weapon_.onDropped(&velocity);
    const CBox &box = std::as_const(weapon_).getPhysicsBox();
    EXPECT_THAT(box.getLinearVelocity(), ::testing::FieldsAre(2.0F, 1.0F, -3.0F));
    EXPECT_THAT(box.getLocalLinearVelocity(), ::testing::FieldsAre(2.0F, 1.0F, -3.0F));
}

// While its timer runs the weapon goes where its box does; once it has run out it rests.
TEST_F(CWeaponDropTest, ADroppedWeaponFallsWithItsBoxUntilItsTimerRunsOut) {
    common::CVector3f velocity{.x = 2.0F};
    weapon_.onDropped(&velocity);
    const CBox &box = std::as_const(weapon_).getPhysicsBox();
    weapon_.process(0.5F);
    EXPECT_EQ(weapon_.getSimTimer(), 4.5F);
    EXPECT_GT(box.getPosition().x, 1.5F);
    EXPECT_TRUE(common::isSameVector(weapon_.getLocation().position, box.getPosition()));
    weapon_.process(5.0F);
    EXPECT_EQ(weapon_.getSimTimer(), 0.0F);
    const common::CVector3f rested = weapon_.getLocation().position;
    weapon_.process(0.5F);
    EXPECT_TRUE(common::isSameVector(weapon_.getLocation().position, rested));
}

// Neither a carried weapon nor one in a hand is moved by its box, nor is its timer counted down.
TEST_F(CWeaponDropTest, OnlyAWeaponLyingAroundFalls) {
    CTestActor carrier{kTestBaseType};
    weapon_.onDropped(nullptr);
    weapon_.pickup(&carrier);
    weapon_.process(0.5F);
    EXPECT_EQ(weapon_.getSimTimer(), 5.0F);
    weapon_.pickup(nullptr);
    weapon_.setWeaponState(std::to_underlying(EWeaponState::kInHand));
    weapon_.process(0.5F);
    EXPECT_EQ(weapon_.getSimTimer(), 5.0F);
    EXPECT_THAT(weapon_.getLocation().position, ::testing::FieldsAre(1.0F, 2.0F, 3.0F));
}

// The test classes' one model has no frames until it is loaded.
TEST(CWeapon, AModelWithNoFramesHasNoBounds) {
    CTestClasses classes;
    CTestWeapon weapon{classes.get()};
    weapon.setup();
    CBoundingBox3D bounds{.min = {.x = 1.0F}, .max = {.x = 2.0F}};
    static_cast<void>(weapon.getBoundingBox(&bounds));
    EXPECT_EQ(bounds.min.x, 0.0F);
    EXPECT_EQ(bounds.max.x, 0.0F);
    EXPECT_EQ(weapon.getPhysicsBox().getValidity(), 1);
}

// Turned a quarter about z, its x becomes y once a frame has passed.
TEST(CWeapon, AFrameTakesUpTheWeaponsTurn) {
    CTestClasses classes;
    CTestWeapon weapon{classes.get()};
    weapon.setOrientation({.z = std::numbers::pi_v<float> / 2.0F});
    common::CVector3f local{.x = 1.0F};
    common::CVector3f world;
    weapon.process(0.1F);
    static_cast<void>(weapon.localToWorldPoint(&world, &local));
    EXPECT_NEAR(world.x, 0.0F, 1e-6F);
    EXPECT_NEAR(world.y, 1.0F, 1e-6F);
}

TEST(CWeapon, NothingMeetsAWeapon) {
    CTestClasses classes;
    CTestWeapon weapon{classes.get()};
    SCollisionInfo collision_info;
    EXPECT_EQ(weapon.getCollisionType(&collision_info), ECollisionType::kNone);
}

TEST(CWeapon, TheFunctionsNotPortedYetQuit) {
    CTestClasses classes;
    CTestWeapon weapon{classes.get()};
    const NotPortedCalls calls = {
        {"renderAimBeam", [&] { weapon.renderAimBeam(); }},
    };
    EXPECT_EQ(calls.size(), 1U);
    expectEachQuitsNotPorted("CWeapon", calls);
}

class CWeaponDrawTest : public CKeyFramedActorFixture {
protected:
    CWeaponDrawTest() {
        ready(weapon_);
    }

    CTestWeapon weapon_{classes_.get()};
};

TEST_F(CWeaponDrawTest, AWeaponInViewIsDrawnWithTheOpaqueActors) {
    EXPECT_EQ(weapon_.renderOpaque(render_owners_), 1);
    EXPECT_TRUE(drawn());
}

TEST_F(CWeaponDrawTest, AHiddenWeaponIsNotDrawn) {
    hideEverything();
    EXPECT_EQ(weapon_.renderOpaque(render_owners_), 0);
    EXPECT_FALSE(drawn());
}

// A weapon the local hero carries, the set's flashlight to aim, and a hero who doesn't play.
class CWeaponFlashlightTest : public CKeyFramedActorFixture {
protected:
    CWeaponFlashlightTest() {
        hero_.setActorName("Hero");
        other_hero_.setActorName("Other");
        hero_.flashlight_on = true;
        classes_.getMission().setHeroes({&hero_, &other_hero_});
        classes_.getSet().setFlashlight(flashlight_);
        flashlight_.init();
        flashlight_.setVolumetricIntensity(0.0F);
        flashlight_.setLightEnabled(false);
        carriedBy("Hero");
        ready(weapon_);
    }

    // Read as carried by the actor named.
    void carriedBy(std::string_view name) {
        ON_CALL(actors_, loadActor)
            .WillByDefault([this](common::CTextScanner &scanner, const CDemonActor &,
                                  std::string_view) -> CDemonActor * {
                const std::string_view line = scanner.readLine();
                if (line.starts_with("\"Hero\"")) {
                    return &hero_;
                }
                return line.starts_with("\"Other\"") ? &other_hero_ : nullptr;
            });
        classes_.get().setSavedVersion(CWeapon::kType, 3);
        const std::string text =
            std::format("0,0,0,0\n0,0,0\n0\n\"one.kfm\"\n\"{}\"\n", std::string(name));
        common::CTextScanner scanner(text);
        CActorArchive archive(
            scanner, weapon_,
            {.actor_classes = classes_.get(), .actors = actors_, .crt_random = crt_});
        weapon_.archive(archive);
    }

    // The hero's battery as a save gives it.
    void chargedTo(std::string_view charge) {
        const std::string text = std::format(
            "{{ // Inventory\n// fileVersion\n2\n// itemCount\n0\n// currentWeapon\n-1\n"
            "// battery strength\n{}\n// actor name list\n// actor data list\n}}\n",
            std::string(charge));
        common::CTextScanner scanner(text);
        CActorArchive archive(
            scanner, hero_,
            {.actor_classes = classes_.get(), .actors = actors_, .crt_random = crt_});
        hero_.getInventory().load(archive);
    }

    [[nodiscard]] const std::vector<CDemonLight *> &added() {
        return classes_.getSet().getDynamicLights();
    }

    CLightParts parts_;
    CDemonLight flashlight_{
        parts_.owners(screen_, special_, demon_renderer_, dosio_, matrix_, two_d_),
        CSetParts::kFlashlightSize, CSetParts::kFlashlightSize};
    common::CWatcomRandom crt_;
    ::testing::NiceMock<MockActorLookup> actors_;
    CTestHero hero_{classes_.get()};
    CTestHero other_hero_{classes_.get()};
    CTestWeapon weapon_{classes_.get()};
};

// Its shots leave from the top front of its model, on its own centre line.
TEST_F(CWeaponFlashlightTest, ItsMuzzleIsItsModelsTopFront) {
    const CBoundingBox3D &bounds = weapon_.getModel().getModelPtr().getBounds();
    common::CVector3f muzzle{.x = 1.0F};
    EXPECT_EQ(weapon_.getMuzzlePoint(&muzzle), &muzzle);
    EXPECT_TRUE(common::isSameVector(muzzle, {.x = 0.0F, .y = bounds.max.y, .z = bounds.max.z}));
}

// Lit, the flashlight sits at the muzzle, aimed 20 degrees down from the weapon's turn, reaching
// the game's range with a 32 mm lens, and its beam lights the scene.
TEST_F(CWeaponFlashlightTest, TheLocalHerosLitWeaponAimsTheFlashlightAndAddsItsBeam) {
    weapon_.setOrientation({.y = 0.5F});
    classes_.getGame().flashlight_range = EFlashlightRange::Long;
    weapon_.process(0.1F);
    common::CVector3f muzzle;
    common::CVector3f world;
    static_cast<void>(weapon_.localToWorldPoint(&world, weapon_.getMuzzlePoint(&muzzle)));
    common::CMatrix3x3f aim;
    aim.buildRotationMatrix({.x = 0.3490658F, .y = 0.5F});
    EXPECT_TRUE(flashlight_.isLightEnabled());
    EXPECT_TRUE(common::isSameVector(flashlight_.getPosition(), world));
    for (std::size_t row = 0; row < aim.m.size(); ++row) {
        EXPECT_TRUE(common::isSameVector(flashlight_.getRotationMatrix().m[row], aim.m[row]));
    }
    EXPECT_EQ(flashlight_.getMaxDistance(),
              static_cast<float>(classes_.getGame().getFlashlightRange()));
    EXPECT_EQ(flashlight_.getFocalLength(), 32.0F);
    EXPECT_TRUE(flashlight_.isAntialiasingEnabled());
    EXPECT_EQ(flashlight_.getVolumetricIntensity(), 1.0F);
    EXPECT_THAT(added(), ::testing::ElementsAre(&flashlight_));
    const CDemonGlobe &lens = weapon_.getLensGlobe();
    EXPECT_THAT(classes_.getSet().getCoronaGlobes(), ::testing::ElementsAre(&lens));
    EXPECT_TRUE(common::isSameVector(lens.getPosition(), world));
    EXPECT_EQ(lens.getRadius(), 3.0F);
    EXPECT_EQ(lens.getIntensityMultiplier(), 0x8000);
    EXPECT_EQ(lens.getIntensity(), 32);
    // 32 in 16.16 over 9, rounded to nearest.
    EXPECT_EQ(lens.getFalloffValue(), 233017);
    EXPECT_EQ(lens.getCoronaMode(), EGlobeCorona::kWithHalos);
}

// Aimed while the local hero's flashlight is off, the lens has no glow.
TEST_F(CWeaponFlashlightTest, TheLensGlowsOnlyWhileTheLocalHerosFlashlightIsOn) {
    hero_.flashlight_on = false;
    weapon_.updateLighting();
    EXPECT_TRUE(flashlight_.isLightEnabled());
    classes_.getMission().setHeroes({});
    weapon_.updateLighting();
    EXPECT_TRUE(classes_.getSet().getCoronaGlobes().empty());
}

// Below a charge of 15 the beam dims with it; with none it lights nothing.
TEST_F(CWeaponFlashlightTest, ALowBatteryDimsTheBeam) {
    chargedTo("7.5");
    weapon_.process(0.1F);
    EXPECT_FLOAT_EQ(flashlight_.getVolumetricIntensity(), 0.5F);
    chargedTo("15");
    weapon_.process(0.1F);
    EXPECT_EQ(flashlight_.getVolumetricIntensity(), 1.0F);
    EXPECT_EQ(added().size(), 2U);
    chargedTo("0");
    weapon_.process(0.1F);
    EXPECT_EQ(flashlight_.getVolumetricIntensity(), 0.0F);
    EXPECT_EQ(added().size(), 2U);
}

// Off, carried by another, by no one, or unable to take the light, it leaves the flashlight be.
TEST_F(CWeaponFlashlightTest, OnlyTheLocalHerosLitWeaponTouchesTheFlashlight) {
    hero_.flashlight_on = false;
    weapon_.process(0.1F);
    hero_.flashlight_on = true;
    weapon_.setCanAttachLight(false);
    weapon_.process(0.1F);
    weapon_.setCanAttachLight(true);
    carriedBy("Other");
    other_hero_.flashlight_on = true;
    weapon_.process(0.1F);
    carriedBy("(none)");
    weapon_.process(0.1F);
    classes_.getMission().setHeroes({});
    weapon_.process(0.1F);
    EXPECT_FALSE(flashlight_.isLightEnabled());
    EXPECT_TRUE(added().empty());
}

// Carried by no hero, its beam has a full battery's intensity, however low the hero's is.
TEST_F(CWeaponFlashlightTest, AWeaponNoHeroCarriesLightsAtFullIntensity) {
    chargedTo("3");
    carriedBy("(none)");
    weapon_.setup();
    weapon_.updateLighting();
    EXPECT_EQ(flashlight_.getVolumetricIntensity(), 1.0F);
}

} // namespace
} // namespace nocturne::core
