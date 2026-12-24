#include "common/error/fatalerror.h"
#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/ammo/ammotype.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/charactr/deathstate.h"
#include "core/crate/crate.h"
#include "core/flamecan/flamecan.h"
#include "core/glass/glass.h"
#include "core/gun/gun.h"
#include "core/trigger/trigger.h"
#include "core/weapon/weapontype.h"
#include "engine/console/console.h"
#include "engine/package/gamecontent.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testenemy.h"
#include "tests/mocks/core/testfieldsarchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cmath>
#include <format>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::ElementsAre;
using ::testing::StartsWith;
using ::testing::StrEq;

TEST(CGun, DerivesFromCWeapon) {
    static_assert(std::is_base_of_v<CWeapon, CGun>);
}

TEST(CGun, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CGun>);
}

TEST(CGun, IsConcrete) {
    static_assert(!std::is_abstract_v<CGun>);
}

TEST(CGun, Constructors) {
    static_assert(std::is_constructible_v<CGun, CActor &>);
}

TEST(CGun, PublicInterface) {
    static_assert(
        std::is_same_v<decltype(&CGun::getActorType), const CDemonActorType &(CGun::*)() const>);
    static_assert(std::is_same_v<decltype(&CGun::fire), int (CGun::*)()>);
    static_assert(std::is_same_v<decltype(&CGun::getDamage), float (CGun::*)()>);
}

TEST(CGun, ItsRecordIsAVersion1WeaponThatMissionsCanCreate) {
    EXPECT_EQ(CGun::kType.class_name, "CGun");
    EXPECT_EQ(CGun::kType.parent_type, &CWeapon::kType);
    EXPECT_EQ(CGun::kType.latest_version, 1);
    ASSERT_NE(CGun::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> gun = CGun::kType.factory_func(classes.get());
    EXPECT_EQ(&gun->getActorType(), &CGun::kType);
}

TEST(CGun, AGunIsTheGatlingModelFiringOnceAPressThroughWhoItHitsAtFiftyUnitsASecond) {
    CTestClasses classes;
    const CGun gun{classes.get()};
    EXPECT_EQ(gun.getModel().getModelName(), "gat.kfm");
    EXPECT_EQ(gun.getWeaponType(), EWeaponType::kGun);
    EXPECT_EQ(gun.getFireMode(), EFireMode::kSingle);
    EXPECT_TRUE(gun.canPenetrate());
    EXPECT_EQ(gun.getBoltVelocity(), 50.0F);
}

// Whoever a shot meets, as hurt and as dead as the test says, keeping each blow it is dealt.
class CTarget : public CTestEnemy {
public:
    using CTestEnemy::CTestEnemy;

    int isInvulnerable() override {
        return invulnerable;
    }

    void processDamage(SDamageInfo *damage_info) override {
        blows.push_back(*damage_info);
    }

    int invulnerable = 0;
    std::vector<SDamageInfo> blows;
};

// A gun whose shots stop in the first they meet.
class CBluntGun : public CGun {
public:
    explicit CBluntGun(CActor &classes) : CGun(classes) {
        setCanPenetrate(false);
    }
};

// A gun at (1, 2, 3) facing along z, whose model has no size, so its muzzle is where it is.
class CGunFireTest : public ::testing::Test {
protected:
    CGunFireTest() {
        common::CVector3f position = kGun;
        common::CVector3f facing;
        gun_.setPositionAndOrientation(&position, &facing);
        gun_.getModel().preCache();
    }

    using SRayResult = CFakeActorSet::SRayResult;

    // A trigger set off by the cause, with ten hit points, taking damage from actors of the name.
    static void readTrigger(CTrigger &trigger, int cause, std::string_view wildcard) {
        CTestFieldsArchive archive(
            trigger, CTrigger::kType, 11,
            std::format("0\n2,3,2\n0\n\"on\"\n\"off\"\n{}\n\"\"\n\"\"\n0\n0\n0\n10\n0\n10\n1\n0\n"
                        "\"{}\"\n",
                        cause, wildcard));
        trigger.archive(archive.get());
        ASSERT_TRUE(archive.isFinished());
    }

    void expectShot() {
        EXPECT_CALL(classes_.getFireEffects(), createMuzzleFlash);
        EXPECT_CALL(classes_.getFireEffects(), createShell);
        EXPECT_CALL(classes_.getSounds(), playActorSound(&gun_, StrEq("45.wav"), _));
        EXPECT_EQ(gun_.fire(), 1);
    }

    static constexpr common::CVector3f kGun{.x = 1.0F, .y = 2.0F, .z = 3.0F};

    CTestClasses classes_;
    CFakeActorSet &set_ = classes_.getSet();
    CGun gun_{classes_.get()};
    CTarget target_{classes_.get()};
};

TEST_F(CGunFireTest, EmptyItClicks) {
    gun_.setAmmoCount(0);
    EXPECT_CALL(classes_.getSounds(), playActorSound(&gun_, StrEq("45-dry-!.wav"), _));
    EXPECT_CALL(classes_.getFireEffects(), createMuzzleFlash).Times(0);
    EXPECT_EQ(gun_.fire(), 0);
    EXPECT_TRUE(set_.getRaycasts().empty());
}

// Fifty units from the muzzle, starting one and a half behind it, passing by the gun and whoever
// carries it.
TEST_F(CGunFireTest, AShotGoesOutAlongTheGun) {
    CTestActor carrier{kTestBaseType};
    gun_.pickup(&carrier);
    expectShot();
    ASSERT_EQ(set_.getRaycasts().size(), 1U);
    const CFakeActorSet::SRaycast &ray = set_.getRaycasts().front();
    EXPECT_TRUE(common::isSameVector(ray.start, {.x = 1.0F, .y = 2.0F, .z = 1.5F}));
    EXPECT_TRUE(common::isSameVector(ray.end, {.x = 1.0F, .y = 2.0F, .z = 53.0F}));
    EXPECT_EQ(ray.ray_type, ERayType::kShot);
    EXPECT_THAT(ray.ignored, ElementsAre(&gun_, &carrier));
    EXPECT_TRUE(set_.getIgnored().empty());
    EXPECT_EQ(gun_.getAmmoCount(), 19);
    EXPECT_EQ(gun_.getFireCooldownTimer(), 0.333F);
}

TEST_F(CGunFireTest, ItFlashesAndThrowsOutAShell) {
    EXPECT_CALL(classes_.getFireEffects(), createMuzzleFlash)
        .WillOnce([](const common::CVector3f &at, const common::CMatrix3x3f & /*turn*/) {
            EXPECT_TRUE(common::isSameVector(at, {.x = 1.0F, .y = 1.875F, .z = 3.0F}));
        });
    EXPECT_CALL(classes_.getFireEffects(),
                createShell(_, _, _, ::testing::Ref(classes_.getKeyFramedModel())))
        .WillOnce([](const common::CVector3f &at, const common::CVector3f & /*turn*/,
                     const common::CVector3f &velocity, const CKeyFramedModel & /*model*/) {
            EXPECT_TRUE(common::isSameVector(at, kGun));
            EXPECT_NEAR(velocity.length(), std::sqrt(34.0F), 1e-4F);
        });
    EXPECT_CALL(classes_.getKeyFramedModels(), loadModel(StrEq("gatbullet.kfm")));
    EXPECT_EQ(gun_.fire(), 1);
}

TEST_F(CGunFireTest, AShotHurtsWhoItMeetsAndGoesOn) {
    CTestActor carrier{kTestBaseType};
    gun_.pickup(&carrier);
    target_.setLocation({.position = {.z = 13.0F}});
    target_.updateOrientationMatrix();
    set_.setRayResults({SRayResult{.along = 0.2F,
                                   .actor = &target_,
                                   .impact = {.x = 1.0F, .y = 2.0F, .z = 13.0F},
                                   .part = 4}});
    expectShot();
    ASSERT_EQ(target_.blows.size(), 1U);
    const SDamageInfo &blow = target_.blows.front();
    EXPECT_EQ(blow.hit_part_index, 4);
    EXPECT_GE(blow.damage_amount, 10.0F);
    EXPECT_LE(blow.damage_amount, 15.0F);
    EXPECT_EQ(blow.gore_multiplier, 0.4F);
    EXPECT_FLOAT_EQ(blow.impact_point.z, 10.0F);
    EXPECT_TRUE(common::isSameVector(blow.impact_direction, {.x = 1.0F, .y = 2.0F}));
    EXPECT_EQ(blow.ammo_type, EAmmoType::kGeneric);
    EXPECT_EQ(blow.dismember_prob, 0.15F);
    EXPECT_EQ(blow.damage_type, EDamageType::kAttackBullet);
    EXPECT_EQ(blow.attacker, &gun_);
    EXPECT_EQ(blow.wielder, &carrier);
    ASSERT_EQ(set_.getRaycasts().size(), 2U);
    EXPECT_THAT(set_.getRaycasts().back().ignored, ElementsAre(&gun_, &carrier, &target_));
}

// Four at most.
TEST_F(CGunFireTest, AShotEndsInTheFourthItMeets) {
    set_.setRayResults(std::vector(6, SRayResult{.along = 0.2F, .actor = &target_}));
    expectShot();
    EXPECT_EQ(target_.blows.size(), 4U);
}

TEST_F(CGunFireTest, OneThatDoesntPenetrateEndsInTheFirst) {
    CBluntGun blunt{classes_.get()};
    blunt.getModel().preCache();
    set_.setRayResults(std::vector(2, SRayResult{.along = 0.2F, .actor = &target_}));
    EXPECT_EQ(blunt.fire(), 1);
    EXPECT_EQ(target_.blows.size(), 1U);
}

// The round is kept, and nothing is seen or heard.
TEST_F(CGunFireTest, ItWontFireAtSomeoneItCantHurt) {
    target_.invulnerable = 1;
    set_.setRayResults({SRayResult{.along = 0.2F, .actor = &target_}});
    EXPECT_CALL(classes_.getFireEffects(), createMuzzleFlash).Times(0);
    EXPECT_CALL(classes_.getSounds(), playActorSound).Times(0);
    EXPECT_EQ(gun_.fire(), 0);
    EXPECT_EQ(gun_.getAmmoCount(), 20);
    EXPECT_TRUE(target_.blows.empty());
    EXPECT_TRUE(set_.getIgnored().empty());
}

TEST_F(CGunFireTest, SomeoneItCantHurtBehindAnotherStopsTheShot) {
    CTarget hero{classes_.get()};
    hero.invulnerable = 1;
    set_.setRayResults(
        {SRayResult{.along = 0.2F, .actor = &target_}, SRayResult{.along = 0.3F, .actor = &hero}});
    expectShot();
    EXPECT_EQ(target_.blows.size(), 1U);
    EXPECT_TRUE(hero.blows.empty());
    EXPECT_EQ(set_.getRaycasts().size(), 2U);
}

// The dead are met as a wall is.
TEST_F(CGunFireTest, AShotLeavesItsMarkOnWhatElseItMeets) {
    target_.death_state = EDeathState::DEATH_STATE_DEAD;
    for (CDemonActor *met :
         {static_cast<CDemonActor *>(nullptr), static_cast<CDemonActor *>(&target_)}) {
        CTestClasses classes;
        CGun gun{classes.get()};
        gun.getModel().preCache();
        classes.getSet().setRayResults({SRayResult{.along = 0.5F,
                                                   .actor = met,
                                                   .impact = {.z = 9.0F},
                                                   .normal = {.z = -1.0F},
                                                   .ground_type = 5}});
        EXPECT_CALL(classes.getFireEffects(), createBulletImpact(_, _, 5, met))
            .WillOnce([](const common::CVector3f &at, const common::CVector3f &normal,
                         int /*ground*/, const CDemonActor * /*actor*/) {
                EXPECT_TRUE(common::isSameVector(at, {.z = 9.0F}));
                EXPECT_TRUE(common::isSameVector(normal, {.z = -1.0F}));
            });
        EXPECT_EQ(gun.fire(), 1);
        EXPECT_EQ(classes.getSet().getRaycasts().size(), 1U);
    }
    EXPECT_TRUE(target_.blows.empty());
}

TEST_F(CGunFireTest, AShotStartingInSomethingMeetsNothing) {
    set_.setRayResults({SRayResult{.along = -1.0F, .actor = &target_}});
    EXPECT_CALL(classes_.getFireEffects(), createBulletImpact).Times(0);
    expectShot();
    EXPECT_TRUE(target_.blows.empty());
}

// A shot hurts a trigger that takes damage from the gun, and goes on through any.
TEST_F(CGunFireTest, AShotSetsTriggersOffOnItsWay) {
    gun_.setActorName("Colt");
    CTrigger hurt{classes_.get()};
    CTrigger other{classes_.get()};
    readTrigger(hurt, 7, "Colt*");
    readTrigger(other, 7, "Rifle");
    hurt.setActorName("Hurt");
    set_.setRayResults(
        {SRayResult{.along = 0.2F, .actor = &hurt}, SRayResult{.along = 0.3F, .actor = &other}});
    expectShot();
    EXPECT_EQ(set_.getRaycasts().size(), 3U);
    EXPECT_THAT(set_.getRaycasts().back().ignored, ElementsAre(&gun_, &hurt, &other));
    EXPECT_THAT(std::string(classes_.getConsole().getRow(0)), StartsWith("Hurt received 1"));
}

TEST_F(CGunFireTest, WhatShotsBreakIsNotPortedYet) {
    for (const auto &[type, function] :
         {std::pair{&CGlass::kType, "CGlass::checkBreakableCondition is not ported yet"},
          std::pair{&CCrate::kType, "CCrate::explode is not ported yet"},
          std::pair{&CFlameCan::kType, "CFlameCan::ignite is not ported yet"}}) {
        CTestActor met{*type};
        CTestClasses classes;
        CGun gun{classes.get()};
        gun.getModel().preCache();
        classes.getSet().setRayResults({SRayResult{.along = 0.2F, .actor = &met}});
        EXPECT_THAT([&] { static_cast<void>(gun.fire()); },
                    ::testing::ThrowsMessage<common::CFatalError>(StrEq(function)));
    }
}

TEST_F(CGunFireTest, TheGamesWeaponsSayWhatAShotDoes) {
    engine::SWeaponSpec pistol;
    pistol.class_name = "CGun";
    pistol.damage_min = 25.0;
    pistol.damage_max = 25.0;
    pistol.dismember_chance = 0.0;
    pistol.seconds_between_shots = 0.5;
    classes_.getContent().weapons = {pistol};
    set_.setRayResults({SRayResult{.along = 0.2F, .actor = &target_}});
    expectShot();
    ASSERT_EQ(target_.blows.size(), 1U);
    EXPECT_EQ(target_.blows.front().damage_amount, 25.0F);
    EXPECT_EQ(target_.blows.front().dismember_prob, 0.0F);
    EXPECT_EQ(gun_.getFireCooldownTimer(), 0.5F);
}

// Only where the game says so, and only the blanks.
TEST_F(CGunFireTest, BlanksMayDoNoHarm) {
    const auto load = [this](int ammo_type) {
        CTestFieldsArchive archive(
            gun_, CWeapon::kType, 7,
            std::format("\"gat.kfm\"\n\"(none)\"\n2\n6\n{}\n0\n", ammo_type));
        gun_.archive(archive.get());
        ASSERT_EQ(static_cast<int>(gun_.getAmmoType()), ammo_type);
    };
    load(6);
    EXPECT_GE(gun_.getDamage(), 10.0F);
    engine::SWeaponSpec pistol;
    pistol.class_name = "CGun";
    pistol.harmless_blanks = true;
    classes_.getContent().weapons = {pistol};
    EXPECT_EQ(gun_.getDamage(), 0.0F);
    load(0);
    EXPECT_GE(gun_.getDamage(), 10.0F);
}

} // namespace
} // namespace nocturne::core
