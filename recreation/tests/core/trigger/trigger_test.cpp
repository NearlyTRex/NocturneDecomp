#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/box/boundingbox3d.h"
#include "core/trigger/trigger.h"
#include "core/trigger/triggercause.h"
#include "core/trigger/triggereventtype.h"
#include "core/trigger/triggershape.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/renderownersstandin.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <format>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

namespace nocturne::core {
namespace {

class CTriggerTest : public ::testing::Test {
protected:
    CTestClasses classes_;
};

TEST(CTrigger, DerivesFromCDemonActor) {
    static_assert(std::is_base_of_v<CDemonActor, CTrigger>);
}

TEST(CTrigger, ItsRecordIsAVersionElevenActorThatMissionsCanCreate) {
    EXPECT_EQ(CTrigger::kType.class_name, "CTrigger");
    EXPECT_EQ(CTrigger::kType.parent_type, &CDemonActor::kType);
    EXPECT_EQ(CTrigger::kType.latest_version, 11);
    EXPECT_EQ(CTrigger::kType.name_hash, hashClassName("CTrigger"));
    ASSERT_NE(CTrigger::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CTrigger::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CTrigger::kType);
}

TEST_F(CTriggerTest, ATriggerIsAHeroTriggerFiveByNineByFiveUntilToldOtherwise) {
    const CTrigger trigger(classes_.get());
    EXPECT_EQ(trigger.getTriggerSize().x, 5.0F);
    EXPECT_EQ(trigger.getTriggerSize().y, 9.0F);
    EXPECT_EQ(trigger.getTriggerSize().z, 5.0F);
    EXPECT_EQ(trigger.getTriggerShape(), ETriggerShape::kBox);
    EXPECT_EQ(trigger.getEventType(), ETriggerEventType::kMomentary);
    EXPECT_EQ(trigger.getOnEvent(), "");
    EXPECT_EQ(trigger.getOffEvent(), "");
    EXPECT_EQ(trigger.getTriggerState(), 0);
    EXPECT_EQ(trigger.getTriggerCause(), ETriggerCause::kHero);
    EXPECT_EQ(trigger.getActorTriggerName(), "nobody");
    EXPECT_EQ(trigger.getActorTriggerTypes(), "CDemonActor");
    EXPECT_FALSE(trigger.isPressurePlate());
    EXPECT_EQ(trigger.getLightMin(), 0.25F);
    EXPECT_EQ(trigger.getLightMax(), 1.0F);
    EXPECT_EQ(trigger.getLaserType(), 1);
    EXPECT_EQ(trigger.getHitPoints(), 100.0F);
    EXPECT_EQ(trigger.getTestRadius(), 99999.9F);
    EXPECT_TRUE(trigger.isAutoAimAtMe());
    EXPECT_EQ(trigger.getDamageActorWildcard(), "");
    EXPECT_EQ(trigger.getTriggeringActor(), nullptr);
}

TEST_F(CTriggerTest, ItsBoxIsCentredAndReachesATenthPastItsFloorAndHeight) {
    CTrigger trigger(classes_.get());
    CBoundingBox3D box;
    EXPECT_EQ(trigger.getBoundingBox(&box), &box);
    EXPECT_EQ(box.min.x, -2.5F);
    EXPECT_EQ(box.min.y, -0.1F);
    EXPECT_EQ(box.min.z, -2.5F);
    EXPECT_EQ(box.max.x, 2.5F);
    EXPECT_EQ(box.max.y, 9.0F + 0.1F);
    EXPECT_EQ(box.max.z, 2.5F);
}

TEST_F(CTriggerTest, ATriggerIsReadWithAllItsFields) {
    CTrigger trigger(classes_.get());
    CTestFieldsArchive archive(
        trigger, CTrigger::kType, 11,
        "1 // triggerState\n2,3,4 // triggerSize\n1 // triggerType\n\"open\" // onName\n"
        "\"close\"\n1 // whoTriggers\n\"Door*\"\n\"CDoor\"\n0.5\n0.75\n2\n40\n1\n25\n0\n1\n"
        "\"Imp*\"\n");
    trigger.archive(archive.get());
    EXPECT_EQ(trigger.getLocation().area_id, CTestFieldsArchive::kArea);
    EXPECT_EQ(trigger.getTriggerState(), 1);
    EXPECT_EQ(trigger.getTriggerSize().z, 4.0F);
    EXPECT_EQ(trigger.getEventType(), ETriggerEventType::kOneShot);
    EXPECT_EQ(trigger.getOnEvent(), "open");
    EXPECT_EQ(trigger.getOffEvent(), "close");
    EXPECT_EQ(trigger.getTriggerCause(), ETriggerCause::kActor);
    EXPECT_EQ(trigger.getActorTriggerName(), "Door*");
    EXPECT_EQ(trigger.getActorTriggerTypes(), "CDoor");
    EXPECT_EQ(trigger.getLightMin(), 0.5F);
    EXPECT_EQ(trigger.getLightMax(), 0.75F);
    EXPECT_EQ(trigger.getLaserType(), 2);
    EXPECT_EQ(trigger.getHitPoints(), 40.0F);
    EXPECT_TRUE(trigger.isPressurePlate());
    EXPECT_EQ(trigger.getTestRadius(), 25.0F);
    EXPECT_FALSE(trigger.isAutoAimAtMe());
    EXPECT_EQ(trigger.getTriggerShape(), ETriggerShape::kCylinder);
    EXPECT_EQ(trigger.getDamageActorWildcard(), "Imp*");
    EXPECT_TRUE(archive.isFinished());
}

// The events, then version 7's fields with no test radius, here for the given cause.
std::string versionSevenFields(int cause) {
    return std::format("0\n2,3,4\n0\n\"\"\n\"\"\n{}\n\"\"\n\"\"\n0\n1\n1\n100\n0\n", cause);
}

// Before version 8 a hero or actor trigger works its test radius out from its box: here 2 by
// 3.2 by 4, whose diagonal of 5.5 and margin of 10 round up to 16.
TEST_F(CTriggerTest, AVersionSevenHeroOrActorTriggerWorksOutItsTestRadius) {
    for (const int cause : {0, 1}) {
        CTrigger trigger(classes_.get());
        CTestFieldsArchive archive(trigger, CTrigger::kType, 7, versionSevenFields(cause));
        trigger.archive(archive.get());
        EXPECT_EQ(trigger.getTestRadius(), 16.0F);
        EXPECT_TRUE(trigger.isAutoAimAtMe());
        EXPECT_EQ(trigger.getTriggerShape(), ETriggerShape::kBox);
        EXPECT_TRUE(archive.isFinished());
    }
}

TEST_F(CTriggerTest, AVersionSevenTriggerOfAnyOtherCauseKeepsItsTestRadius) {
    CTrigger trigger(classes_.get());
    CTestFieldsArchive archive(trigger, CTrigger::kType, 7, versionSevenFields(5));
    trigger.archive(archive.get());
    EXPECT_EQ(trigger.getTriggerCause(), ETriggerCause::kLaser);
    EXPECT_EQ(trigger.getTestRadius(), 99999.9F);
}

// Version 8 holds the radius, and 9 and 10 auto aim and the shape, without the wildcard.
TEST_F(CTriggerTest, VersionsEightToTenHoldTheFieldsUpToTheirOwn) {
    CTrigger eight(classes_.get());
    CTestFieldsArchive eight_archive(eight, CTrigger::kType, 8, versionSevenFields(0) + "30\n");
    eight.archive(eight_archive.get());
    EXPECT_EQ(eight.getTestRadius(), 30.0F);
    EXPECT_TRUE(eight_archive.isFinished());
    CTrigger ten(classes_.get());
    CTestFieldsArchive ten_archive(ten, CTrigger::kType, 10, versionSevenFields(0) + "30\n0\n1\n");
    ten.archive(ten_archive.get());
    EXPECT_FALSE(ten.isAutoAimAtMe());
    EXPECT_EQ(ten.getTriggerShape(), ETriggerShape::kCylinder);
    EXPECT_EQ(ten.getDamageActorWildcard(), "");
    EXPECT_TRUE(ten_archive.isFinished());
}

// Before version 7 each field came with its own version, and some only for the cause that
// reads them.
TEST_F(CTriggerTest, AnOlderTriggerHoldsTheFieldsOfItsVersionAndCause) {
    const std::string events = "0\n2,3,4\n0\n\"\"\n\"\"\n";
    CTrigger damage(classes_.get());
    CTestFieldsArchive six(damage, CTrigger::kType, 6, events + "7\n\"Me\"\n0.5\n0.75\n60\n1\n");
    damage.archive(six.get());
    EXPECT_EQ(damage.getTriggerCause(), ETriggerCause::kDamage);
    EXPECT_EQ(damage.getHitPoints(), 60.0F);
    EXPECT_TRUE(damage.isPressurePlate());
    EXPECT_EQ(damage.getTestRadius(), 99999.9F);
    EXPECT_TRUE(six.isFinished());
    CTrigger actor(classes_.get());
    CTestFieldsArchive five(actor, CTrigger::kType, 5, events + "1\n\"Me\"\n0.5\n0.75\n\"CImp\"\n");
    actor.archive(five.get());
    EXPECT_EQ(actor.getActorTriggerTypes(), "CImp");
    EXPECT_TRUE(five.isFinished());
    CTrigger laser(classes_.get());
    CTestFieldsArchive four(laser, CTrigger::kType, 4, events + "5\n\"Me\"\n0.5\n0.75\n3\n");
    laser.archive(four.get());
    EXPECT_EQ(laser.getLaserType(), 3);
    EXPECT_EQ(laser.getActorTriggerTypes(), "CDemonActor");
    EXPECT_TRUE(four.isFinished());
}

TEST_F(CTriggerTest, TheOldestTriggersHoldFewerFields) {
    const std::string events = "0\n2,3,4\n0\n\"\"\n\"\"\n";
    CTrigger light(classes_.get());
    CTestFieldsArchive four(light, CTrigger::kType, 4, events + "2\n\"Me\"\n0.5\n0.75\n");
    light.archive(four.get());
    EXPECT_EQ(light.getLaserType(), 1);
    EXPECT_TRUE(four.isFinished());
    CTrigger three(classes_.get());
    CTestFieldsArchive three_archive(three, CTrigger::kType, 3, events + "0\n\"Me\"\n0.5\n0.75\n");
    three.archive(three_archive.get());
    EXPECT_EQ(three.getLightMin(), 0.5F);
    EXPECT_TRUE(three_archive.isFinished());
    CTrigger two(classes_.get());
    CTestFieldsArchive two_archive(two, CTrigger::kType, 2, events + "1\n\"Me\"\n");
    two.archive(two_archive.get());
    EXPECT_EQ(two.getActorTriggerName(), "Me");
    EXPECT_EQ(two.getLightMin(), 0.25F);
    EXPECT_TRUE(two_archive.isFinished());
    CTrigger one(classes_.get());
    CTestFieldsArchive one_archive(one, CTrigger::kType, 1, events);
    one.archive(one_archive.get());
    EXPECT_EQ(one.getActorTriggerName(), "nobody");
    EXPECT_TRUE(one_archive.isFinished());
}

// A trigger the cause sets off, read as the latest version.
void readCause(CTrigger &trigger, ETriggerCause cause) {
    CTestFieldsArchive archive(
        trigger, CTrigger::kType, 11,
        std::format("0\n1,1,1\n0\n\"\"\n\"\"\n{}\n\"\"\n\"\"\n0\n0\n0\n0\n0\n0\n1\n0\n\"\"\n",
                    static_cast<int>(cause)));
    trigger.archive(archive.get());
}

// A laser trigger set off by the third laser.
void readThirdLaser(CTrigger &trigger) {
    CTestFieldsArchive archive(trigger, CTrigger::kType, 4,
                               "0\n2,3,4\n0\n\"\"\n\"\"\n5\n\"Me\"\n0.5\n0.75\n3\n");
    trigger.archive(archive.get());
}

[[nodiscard]] ECollisionType collisionFor(CTrigger &trigger, ERayType ray_type,
                                          int laser_type = 0) {
    SCollisionInfo collision_info;
    collision_info.ray_type = ray_type;
    collision_info.laser_type = laser_type;
    return trigger.getCollisionType(&collision_info);
}

TEST_F(CTriggerTest, AShotMeetsATriggerABulletOrDamageSetsOff) {
    for (const ETriggerCause cause : {ETriggerCause::kBullet, ETriggerCause::kDamage}) {
        CTrigger trigger(classes_.get());
        readCause(trigger, cause);
        EXPECT_EQ(collisionFor(trigger, ERayType::kShot), ECollisionType::kMesh);
        EXPECT_EQ(collisionFor(trigger, ERayType::kBody), ECollisionType::kNone);
    }
}

TEST_F(CTriggerTest, AShotPassesThroughATriggerAHeroOrLaserSetsOff) {
    CTrigger hero(classes_.get());
    readCause(hero, ETriggerCause::kHero);
    EXPECT_EQ(collisionFor(hero, ERayType::kShot), ECollisionType::kNone);
    CTrigger laser(classes_.get());
    readThirdLaser(laser);
    EXPECT_EQ(collisionFor(laser, ERayType::kShot), ECollisionType::kNone);
}

TEST_F(CTriggerTest, OnlyItsOwnLaserMeetsALaserTrigger) {
    CTrigger trigger(classes_.get());
    readThirdLaser(trigger);
    EXPECT_EQ(collisionFor(trigger, ERayType::kLaser, 3), ECollisionType::kMesh);
    EXPECT_EQ(collisionFor(trigger, ERayType::kLaser, 2), ECollisionType::kNone);
}

TEST_F(CTriggerTest, ALaserPassesThroughATriggerABulletSetsOff) {
    CTrigger trigger(classes_.get());
    readCause(trigger, ETriggerCause::kBullet);
    EXPECT_EQ(collisionFor(trigger, ERayType::kLaser, 1), ECollisionType::kNone);
}

TEST_F(CTriggerTest, TheFunctionsNotPortedYetQuit) {
    CTrigger trigger(classes_.get());
    const NotPortedCalls calls = {
        {"getTargetPoints", [&] { static_cast<void>(trigger.getTargetPoints(nullptr)); }},
        {"onLaserHit", [&] { trigger.onLaserHit(nullptr); }},
    };
    EXPECT_EQ(calls.size(), 2U);
    expectEachQuitsNotPorted("CTrigger", calls);
}

TEST_F(CTriggerTest, ATriggerIsNeverDrawn) {
    CTrigger trigger(classes_.get());
    EXPECT_EQ(trigger.renderTransparent(CRenderOwnersStandIn().get()), 0);
}

TEST(CTrigger, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CTrigger>);
}

TEST(CTrigger, IsConcrete) {
    static_assert(!std::is_abstract_v<CTrigger>);
}

TEST(CTrigger, Constructors) {
    static_assert(std::is_constructible_v<CTrigger, CActor &>);
    static_assert(!std::is_default_constructible_v<CTrigger>);
}

TEST(CTrigger, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CTrigger::setup), void (CTrigger::*)()>);
    static_assert(std::is_same_v<decltype(&CTrigger::process), void (CTrigger::*)(float)>);
    static_assert(std::is_same_v<decltype(&CTrigger::renderTransparent),
                                 int (CTrigger::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CTrigger::getBoundingBox),
                                 CBoundingBox3D *(CTrigger::*)(CBoundingBox3D *)>);
    static_assert(std::is_same_v<decltype(&CTrigger::getCollisionType),
                                 ECollisionType (CTrigger::*)(SCollisionInfo *)>);
    static_assert(std::is_same_v<decltype(&CTrigger::getTargetPoints),
                                 int (CTrigger::*)(common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CTrigger::evaluateTriggerCondition),
                                 float (CTrigger::*)(CDemonActor *, common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CTrigger::processActionButton), int (CTrigger::*)()>);
    static_assert(
        std::is_same_v<decltype(&CTrigger::onLaserHit), void (CTrigger::*)(SLaserInfo *)>);
    static_assert(std::is_same_v<decltype(&CTrigger::getActorType),
                                 const CDemonActorType &(CTrigger::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CTrigger::archive), void (CTrigger::*)(CActorArchive &)>);
    static_assert(std::is_same_v<decltype(&CTrigger::onProjectileHit), void (CTrigger::*)()>);
    static_assert(std::is_same_v<decltype(&CTrigger::acceptsDamageFrom),
                                 bool (CTrigger::*)(const CDemonActor *) const>);
    static_assert(std::is_same_v<decltype(&CTrigger::applyDamage), void (CTrigger::*)(float)>);
    static_assert(std::is_same_v<decltype(&CTrigger::getTriggeringActor),
                                 CDemonActor *(CTrigger::*)() const>);
}

// "none" in any case is no event; nor is a trigger drawn as transparent outside the editor.
TEST_F(CTriggerTest, SettingUpTakesAnEventOfNoneAsNone) {
    CTrigger trigger(classes_.get());
    CTestFieldsArchive archive(trigger, CTrigger::kType, 1,
                               "0\n0.5,1,0.5\n0\n\"NONE\"\n\"open\"\n");
    trigger.archive(archive.get());
    trigger.setTransparent(true);
    trigger.setup();
    EXPECT_EQ(trigger.getOnEvent(), "");
    EXPECT_EQ(trigger.getOffEvent(), "open");
    EXPECT_FALSE(trigger.isTransparent());
    EXPECT_FALSE(trigger.isRenderable());
}

// Only a trigger a laser, a bullet or damage sets off collides.
TEST_F(CTriggerTest, OnlyTriggersSetOffByHitsCollide) {
    for (int cause = 0; cause <= 9; ++cause) {
        CTrigger trigger(classes_.get());
        CTestFieldsArchive archive(
            trigger, CTrigger::kType, 11,
            std::format("0\n1,1,1\n0\n\"\"\n\"\"\n{}\n\"\"\n\"\"\n0\n0\n0\n0\n0\n0\n1\n0\n\"\"\n",
                        cause));
        trigger.archive(archive.get());
        trigger.setup();
        EXPECT_EQ(trigger.isCollisionDisabled(), cause != 4 && cause != 5 && cause != 7)
            << "cause " << cause;
    }
}

// An actor always in motion.
class CMovingActor : public CTestActor {
public:
    CMovingActor() : CTestActor(kTestBaseType) {}

    int isInMotion() override {
        return 1;
    }
};

// What a trigger in process tests is read with; the rest of its fields are as files leave them.
struct STriggerFields {
    int event_type = 0;
    int cause = 0;
    const char *actor_name = "";
    const char *actor_types = "";
    float light_min = 0.0F;
    float light_max = 0.0F;
    float hit_points = 0.0F;
    bool pressure_plate = false;
    float test_radius = 10.0F;
    int shape = 0;
    std::string size = "2,3,2";
    const char *damage_actor = "";
};

// A trigger at the origin, raising "on" and "off", with its box 2 across and 3 high.
class CTriggerProcessTest : public CTriggerTest {
protected:
    CTriggerProcessTest() {
        trigger_.setActorName("Gate");
        classes_.getMission().setHeroes({&hero_});
    }

    void read(const STriggerFields &fields) {
        CTestFieldsArchive archive(
            trigger_, CTrigger::kType, 11,
            std::format(
                "0\n{}\n{}\n\"on\"\n\"off\"\n{}\n\"{}\"\n\"{}\"\n{}\n{}\n0\n{}\n{}\n{}\n1\n{}\n"
                "\"{}\"\n",
                fields.size, fields.event_type, fields.cause, fields.actor_name, fields.actor_types,
                fields.light_min, fields.light_max, fields.hit_points,
                fields.pressure_plate ? 1 : 0, fields.test_radius, fields.shape,
                fields.damage_actor));
        trigger_.archive(archive.get());
        ASSERT_TRUE(archive.isFinished());
        trigger_.setup();
    }

    static void place(CDemonActor &actor, const common::CVector3f &position) {
        common::CVector3f where = position;
        common::CVector3f facing;
        actor.setPositionAndOrientation(&where, &facing);
    }

    // Processes a frame, expecting the event given to run.
    void expectProcessRuns(std::string_view event) {
        EXPECT_CALL(classes_.getEvents(), executeCommands(::testing::StrEq(event)));
        trigger_.process(kFrame);
        ::testing::Mock::VerifyAndClearExpectations(&classes_.getEvents());
    }

    static constexpr float kFrame = 0.05F;

    CTrigger trigger_{classes_.get()};
    CTestHero hero_{classes_.get()};
};

TEST_F(CTriggerProcessTest, AHeroInItsBoxSetsAHeroTriggerOff) {
    read({});
    place(hero_, {.x = 1.0F, .y = 3.1F, .z = -1.0F});
    expectProcessRuns("on");
    EXPECT_EQ(trigger_.getTriggerState(), 1);
    EXPECT_EQ(trigger_.getTriggeringActor(), &hero_);
}

TEST_F(CTriggerProcessTest, AHeroNearButOutOfItsBoxDoesNot) {
    read({});
    place(hero_, {.x = 1.5F});
    expectProcessRuns("off");
    EXPECT_EQ(trigger_.getTriggerState(), 0);
    EXPECT_EQ(trigger_.getTriggeringActor(), nullptr);
}

// The heroes must be within the test radius before any box is looked at; one not made yet is
// passed over.
TEST_F(CTriggerProcessTest, AHeroTriggerLooksOnlyWhileAHeroIsNear) {
    read({.test_radius = 0.5F});
    place(hero_, {.x = 0.75F});
    expectProcessRuns("off");
    read({});
    classes_.getMission().setHeroes({nullptr, &hero_});
    expectProcessRuns("on");
    EXPECT_EQ(trigger_.getTriggeringActor(), &hero_);
}

// Within the radius here is on it too; a hero standing there would not be near.
TEST_F(CTriggerProcessTest, ANamedActorSetsOffItsTriggerOnlyWhileInTheMission) {
    read({.cause = 1,
          .actor_name = "Imp",
          .pressure_plate = true,
          .test_radius = 5.0F,
          .size = "20,3,20"});
    CTestActor imp{kTestBaseType};
    imp.setActorName("IMP");
    place(imp, {.x = 3.0F, .z = 4.0F});
    expectProcessRuns("off");
    classes_.getMission().setActors({&imp});
    expectProcessRuns("off");
    imp.setLifecycleState(EActorLifecycleState::kCreated);
    expectProcessRuns("on");
    EXPECT_EQ(trigger_.getTriggeringActor(), &imp);
    place(imp, {.x = 3.0F, .z = 4.1F});
    expectProcessRuns("off");
}

// An actor's middle is above the plate; on one, its feet count.
TEST_F(CTriggerProcessTest, APressurePlateTakesTheActorAtItsFeet) {
    CTestActor imp{kTestBaseType};
    imp.setActorName("Imp");
    imp.setLifecycleState(EActorLifecycleState::kCreated);
    classes_.getMission().setActors({&imp});
    place(imp, {});
    read({.cause = 1, .actor_name = "Imp"});
    expectProcessRuns("off");
    read({.cause = 1, .actor_name = "Imp", .pressure_plate = true});
    expectProcessRuns("on");
}

TEST_F(CTriggerProcessTest, AnExplosionTriggerNearAHeroQuits) {
    place(hero_, {.x = 20.0F});
    read({.cause = 6});
    expectProcessRuns("off");
    read({.cause = 6, .test_radius = 30.0F});
    EXPECT_THAT([&] { trigger_.process(kFrame); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("CFireEffect::getExplosionEffect is not ported yet")));
}

// A light trigger near a hero is set off while the light at its box's centre, unfaced and in
// 24.8, is between its levels, ends included; with no hero near the light isn't asked.
TEST_F(CTriggerProcessTest, ALightTriggerNearAHeroIsSetOffBetweenItsLevels) {
    place(hero_, {.x = 20.0F});
    place(trigger_, {.x = 1.0F, .y = 2.0F, .z = 3.0F});
    CFakeActorSet &set = classes_.getSet();
    read({.cause = 2, .light_min = 0.25F, .light_max = 0.5F});
    set.setSpatialLevel(0x8000);
    expectProcessRuns("off");
    EXPECT_TRUE(set.getLitPoints().empty());
    read({.cause = 2, .light_min = 0.25F, .light_max = 0.5F, .test_radius = 30.0F});
    for (const auto &[level, event] : {std::pair{0x3fff, "off"}, std::pair{0x4000, "on"},
                                       std::pair{0x8000, "on"}, std::pair{0x8001, "off"}}) {
        set.setSpatialLevel(level);
        expectProcessRuns(event);
    }
    ASSERT_FALSE(set.getLitPoints().empty());
    CBoundingBox3D box;
    trigger_.getBoundingBox(&box);
    common::CVector3f centre{.x = (box.min.x + box.max.x) * 0.5F,
                             .y = (box.min.y + box.max.y) * 0.5F,
                             .z = (box.min.z + box.max.z) * 0.5F};
    common::CVector3f world;
    trigger_.localToWorldPoint(&world, &centre);
    EXPECT_EQ(set.getLitPoints().back().world_position, world.toFixed8());
    EXPECT_FALSE(set.getLitPoints().back().surface_normal.has_value());
}

// For the next frame alone, and no other trigger.
TEST_F(CTriggerProcessTest, ABulletSetsABulletTriggerOff) {
    read({.cause = 4});
    trigger_.onProjectileHit();
    expectProcessRuns("on");
    expectProcessRuns("off");
    read({.cause = 5});
    trigger_.onProjectileHit();
    expectProcessRuns("off");
}

// Its edges count, whatever its shape, and where it stands.
TEST_F(CTriggerProcessTest, TheActionButtonFindsItsTriggerFromInItsBox) {
    read({.cause = 3, .shape = 1});
    place(trigger_, {.x = 10.0F});
    const auto answer = [&](float x, float y, float z) {
        common::CVector3f at{.x = 10.0F + x, .y = y, .z = z};
        return trigger_.evaluateTriggerCondition(&hero_, &at);
    };
    EXPECT_EQ(answer(1.0F, 3.0F, 1.0F), 0.0F);
    EXPECT_EQ(answer(-1.0F, 0.0F, -1.0F), 0.0F);
    EXPECT_EQ(answer(1.5F, 1.0F, 0.0F), -1.0F);
    EXPECT_EQ(answer(-1.5F, 1.0F, 0.0F), -1.0F);
    EXPECT_EQ(answer(0.0F, 3.5F, 0.0F), -1.0F);
    EXPECT_EQ(answer(0.0F, -0.5F, 0.0F), -1.0F);
    EXPECT_EQ(answer(0.0F, 1.0F, 1.5F), -1.0F);
    EXPECT_EQ(answer(0.0F, 1.0F, -1.5F), -1.0F);
    read({.cause = 0});
    place(trigger_, {.x = 10.0F});
    EXPECT_EQ(answer(0.0F, 1.0F, 0.0F), -1.0F);
}

// For the next frame alone; any trigger takes the button.
TEST_F(CTriggerProcessTest, TheActionButtonSetsItsTriggerOff) {
    read({.cause = 3});
    EXPECT_EQ(trigger_.processActionButton(), 1);
    expectProcessRuns("on");
    expectProcessRuns("off");
    read({.cause = 4});
    EXPECT_EQ(trigger_.processActionButton(), 1);
    expectProcessRuns("off");
}

TEST_F(CTriggerProcessTest, ADamageTriggerTakesItOnlyFromActorsOfItsName) {
    CTestActor gun{kTestBaseType};
    gun.setActorName("Colt1");
    read({.cause = 7});
    EXPECT_TRUE(trigger_.acceptsDamageFrom(&gun));
    EXPECT_FALSE(trigger_.acceptsDamageFrom(nullptr));
    read({.cause = 7, .damage_actor = "Colt*"});
    EXPECT_TRUE(trigger_.acceptsDamageFrom(&gun));
    read({.cause = 7, .damage_actor = "Rifle*"});
    EXPECT_FALSE(trigger_.acceptsDamageFrom(&gun));
    read({.cause = 4});
    EXPECT_FALSE(trigger_.acceptsDamageFrom(&gun));
}

// Once a second, and no lower than none.
TEST_F(CTriggerProcessTest, DamageWearsADamageTriggerDown) {
    read({.cause = 7, .hit_points = 10.0F});
    trigger_.applyDamage(6.5F);
    EXPECT_EQ(classes_.getConsole().getRow(0), "Gate received 6.5 damage, hitpoints 3.5");
    trigger_.applyDamage(6.5F);
    expectProcessRuns("off");
    trigger_.applyDamage(6.5F);
    trigger_.process(0.5F);
    trigger_.process(0.5F);
    trigger_.applyDamage(6.5F);
    EXPECT_EQ(classes_.getConsole().getRow(1), "Gate received 6.5 damage, hitpoints 0");
    expectProcessRuns("on");
}

TEST_F(CTriggerProcessTest, OnlyADamageTriggerWearsDown) {
    read({.cause = 4, .hit_points = 10.0F});
    trigger_.applyDamage(6.5F);
    EXPECT_EQ(classes_.getConsole().getRow(0), "");
}

// Nothing hits these, and a cause past the editor's list sets nothing off.
TEST_F(CTriggerProcessTest, TriggersSetOffByHitsOrByNothingKnownStayOff) {
    for (const int cause : {3, 4, 5, 10}) {
        read({.cause = cause});
        expectProcessRuns("off");
    }
}

TEST_F(CTriggerProcessTest, ADamageTriggerIsSetOffOnceItsHitPointsAreGone) {
    read({.cause = 7, .hit_points = 0.5F});
    expectProcessRuns("off");
    read({.cause = 7});
    expectProcessRuns("on");
}

// The first actor in the set in motion, within the radius and in the box, while a hero is near.
TEST_F(CTriggerProcessTest, AMotionTriggerIsSetOffByAnActorInMotion) {
    CTestActor still{kTestBaseType};
    CMovingActor far;
    CMovingActor outside;
    CMovingActor inside;
    place(still, {.y = -4.0F});
    place(far, {.x = 20.0F, .y = -4.0F});
    place(outside, {.x = 5.0F, .y = -4.0F});
    place(inside, {.y = -4.0F});
    classes_.getSet().setActors({&still, &far, &outside, &inside});
    read({.cause = 8});
    place(hero_, {.x = 20.0F});
    expectProcessRuns("off");
    place(hero_, {});
    expectProcessRuns("on");
    EXPECT_EQ(trigger_.getTriggeringActor(), &inside);
    classes_.getSet().setActors({&still});
    expectProcessRuns("off");
}

// The first other actor within the radius, of the classes and the name's wildcard in any case,
// in the box, while a hero is near.
TEST_F(CTriggerProcessTest, AMatchedTriggerIsSetOffByAnActorOfItsClassesAndName) {
    CTestActor far{kTestBaseType};
    CTestActor other_class{kTestOtherType};
    CTestActor other_name{kTestLeafType};
    CTestActor outside{kTestLeafType};
    CTestActor inside{kTestLeafType};
    far.setActorName("ImpFar");
    other_class.setActorName("ImpOther");
    other_name.setActorName("Ghoul");
    outside.setActorName("ImpOut");
    inside.setActorName("imp2");
    place(far, {.x = 20.0F, .y = -4.0F});
    place(other_class, {.y = -4.0F});
    place(other_name, {.y = -4.0F});
    place(outside, {.x = 5.0F, .y = -4.0F});
    place(inside, {.y = -4.0F});
    classes_.getSet().setActors({&trigger_, &far, &other_class, &other_name, &outside, &inside});
    read({.cause = 9, .actor_name = "IMP*", .actor_types = "CTestBase"});
    place(hero_, {.x = 20.0F});
    expectProcessRuns("off");
    place(hero_, {});
    expectProcessRuns("on");
    EXPECT_EQ(trigger_.getTriggeringActor(), &inside);
    classes_.getSet().setActors({&trigger_, &far, &other_class, &other_name, &outside});
    expectProcessRuns("off");
}

TEST_F(CTriggerProcessTest, AOneShotTriggerStaysOnOnceSetOff) {
    read({.event_type = 1});
    place(hero_, {.x = 5.0F});
    expectProcessRuns("off");
    place(hero_, {});
    expectProcessRuns("on");
    place(hero_, {.x = 5.0F});
    expectProcessRuns("on");
    EXPECT_EQ(trigger_.getTriggerState(), 1);
    EXPECT_EQ(trigger_.getTriggeringActor(), nullptr);
}

TEST_F(CTriggerProcessTest, ARisingEdgeIsOnForTheFrameTheCauseArrives) {
    read({.event_type = 2});
    expectProcessRuns("on");
    expectProcessRuns("off");
    place(hero_, {.x = 5.0F});
    expectProcessRuns("off");
    expectProcessRuns("off");
    place(hero_, {});
    expectProcessRuns("on");
}

TEST_F(CTriggerProcessTest, AFallingEdgeIsOnForTheFrameTheCauseLeaves) {
    read({.event_type = 3});
    expectProcessRuns("off");
    expectProcessRuns("off");
    place(hero_, {.x = 5.0F});
    expectProcessRuns("on");
    expectProcessRuns("off");
}

// Its state stays as read: off here, whatever sets it off.
TEST_F(CTriggerProcessTest, AnEventTypePastTheEditorsListKeepsTheState) {
    read({.event_type = 4});
    expectProcessRuns("off");
    EXPECT_EQ(trigger_.getTriggeringActor(), nullptr);
}

// A cylinder stands on the ellipse inside its box, here a circle of radius 1, edge included.
TEST_F(CTriggerProcessTest, ACylinderTakesInOnlyTheEllipseInsideItsBox) {
    read({.shape = 1});
    for (const common::CVector3f &inside :
         {common::CVector3f{.x = 0.8F, .z = 0.5F}, common::CVector3f{.x = 1.0F, .y = 3.1F}}) {
        place(hero_, inside);
        expectProcessRuns("on");
    }
    for (const common::CVector3f &outside :
         {common::CVector3f{.x = 0.9F, .z = 0.9F}, common::CVector3f{.y = 3.5F},
          common::CVector3f{.y = -0.5F}}) {
        place(hero_, outside);
        expectProcessRuns("off");
    }
}

TEST_F(CTriggerProcessTest, AShapePastTheEditorsListIsFatal) {
    read({.shape = 2});
    EXPECT_THAT([&] { trigger_.process(kFrame); },
                ::testing::ThrowsMessage<common::CFatalError>(::testing::StrEq(
                    "CTrigger::containsActor - invalid trigger shape 2 for Gate")));
}

// The box's edges are in it, each axis's both ways.
TEST_F(CTriggerProcessTest, ABoxTakesInItsEdgesAndNothingPast) {
    read({});
    for (const common::CVector3f &outside :
         {common::CVector3f{.x = -1.1F}, common::CVector3f{.y = -0.2F},
          common::CVector3f{.z = -1.1F}, common::CVector3f{.x = 1.1F}, common::CVector3f{.y = 3.2F},
          common::CVector3f{.z = 1.1F}}) {
        place(hero_, outside);
        expectProcessRuns("off");
    }
    place(hero_, {.x = -1.0F, .y = -0.1F, .z = 1.0F});
    expectProcessRuns("on");
}

} // namespace
} // namespace nocturne::core
