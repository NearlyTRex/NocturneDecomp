#include "common/random/watcomrandom.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/hero/hero.h"
#include "core/inv/inventory.h"
#include "core/lightgun/lightgun.h"
#include "core/weapon/weaponstate.h"
#include "core/weapon/weapontype.h"
#include "tests/mocks/core/mockactorlookup.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"
#include "tests/mocks/sound/mocksfxplayer.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstdint>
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
using ::testing::Return;

TEST(CLightGun, DerivesFromCWeapon) {
    static_assert(std::is_base_of_v<CWeapon, CLightGun>);
}

TEST(CLightGun, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CLightGun>);
}

TEST(CLightGun, IsConcrete) {
    static_assert(!std::is_abstract_v<CLightGun>);
}

TEST(CLightGun, Constructors) {
    static_assert(std::is_constructible_v<CLightGun, CActor &>);
}

TEST(CLightGun, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CLightGun::process), void (CLightGun::*)(float)>);
    static_assert(std::is_same_v<decltype(&CLightGun::getActorType),
                                 const CDemonActorType &(CLightGun::*)() const>);
    static_assert(std::is_same_v<decltype(&CLightGun::fire), int (CLightGun::*)()>);
    static_assert(std::is_same_v<decltype(&CLightGun::getDamage), float (CLightGun::*)()>);
    static_assert(std::is_same_v<decltype(&CLightGun::renderAimBeam), void (CLightGun::*)()>);
    static_assert(
        std::is_same_v<decltype(&CLightGun::getChargeRatio), float (CLightGun::*)() const>);
}

TEST(CLightGun, ItsRecordIsAVersion1WeaponThatMissionsCanCreate) {
    EXPECT_EQ(CLightGun::kType.class_name, "CLightGun");
    EXPECT_EQ(CLightGun::kType.parent_type, &CWeapon::kType);
    EXPECT_EQ(CLightGun::kType.latest_version, 1);
    ASSERT_NE(CLightGun::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> gun = CLightGun::kType.factory_func(classes.get());
    EXPECT_EQ(&gun->getActorType(), &CLightGun::kType);
}

TEST(CLightGun, ALightGunIsTheCreModelWeighsEightAndStartsCharged) {
    CTestClasses classes;
    const CLightGun gun{classes.get()};
    EXPECT_EQ(gun.getModel().getModelName(), "cre.kfm");
    EXPECT_EQ(gun.getWeaponType(), EWeaponType::kLightGun);
    EXPECT_EQ(gun.getFireMode(), EFireMode::kAutomatic);
    EXPECT_FALSE(gun.canPenetrate());
    EXPECT_EQ(gun.getBoltVelocity(), 32.0F);
    EXPECT_EQ(gun.getWeight(), 8.0F);
    EXPECT_EQ(gun.getChargeRatio(), 1.0F);
}

// The hero Gabriel, whose inventory holds what a test gives it, and a light gun.
class CLightGunProcessTest : public ::testing::Test {
protected:
    static constexpr std::uint32_t kHum = 7;

    // The items' carrier is found by name: Gabriel, or nobody.
    CLightGunProcessTest() {
        hero_.setActorName("Gabriel");
        gun_.setActorName("Gun");
        ON_CALL(actors_, loadActor)
            .WillByDefault([this](common::CTextScanner &reference, const CDemonActor &,
                                  std::string_view) -> CDemonActor * {
                reference.skipWhitespace();
                return reference.readLine().starts_with("\"Gabriel\"") ? &hero_ : nullptr;
            });
    }

    // The gun carried by Gabriel or nobody, where the state says, showing 5 rounds.
    void givenGun(EWeaponState state, std::string_view carrier = "(none)") {
        const std::string fields =
            std::format("\"cre.kfm\"\n\"{}\"\n{}\n5\n0\n0\n", carrier, std::to_underlying(state));
        CTestFieldsArchive archive(gun_, CWeapon::kType, kWeaponVersion, fields);
        archive.addActor(hero_);
        gun_.archive(archive.get());
        ASSERT_TRUE(archive.isFinished());
    }

    // Gabriel's items, each a class, a name and its fields.
    void givenItems(const std::vector<std::array<std::string, 3>> &items) {
        std::string list;
        std::string bodies;
        for (const auto &[type, name, fields] : items) {
            list += std::format("{} \"{}\"\n", type, name);
            bodies += std::format("{{ {0} \"{1}\"\n{2}}} {0} \"{1}\"\n", type, name, fields);
        }
        const std::string text = std::format(
            "{{\n// fileVersion\n2\n// itemCount\n{}\n// currentWeapon\n-1\n// battery strength\n"
            "50\n// actor name list\n{}// actor data list\n{}}}\n",
            items.size(), list, bodies);
        common::CTextScanner scanner(text);
        CActorArchive archive(
            scanner, hero_,
            {.actor_classes = classes_.get(), .actors = actors_, .crt_random = crt_});
        hero_.getInventory().load(archive);
    }

    // A battery's fields, charging in the seconds given.
    static std::string battery(int recharge_seconds) {
        return std::format("{}\"question.kfm\"\n{}\n30\n", kDemonFields, recharge_seconds);
    }

    [[nodiscard]] sound::MockSfxPlayer &sfx() {
        return classes_.getSfx();
    }

    static constexpr int kWeaponVersion = 7;
    static constexpr std::string_view kDemonFields = "3,0,0,0\n0,0,0\n0\n";

    CTestClasses classes_;
    common::CWatcomRandom crt_;
    ::testing::NiceMock<MockActorLookup> actors_;
    CTestHero hero_{classes_.get()};
    CLightGun gun_{classes_.get()};
};

TEST_F(CLightGunProcessTest, AFullGunStaysFullAndShowsAHundredRounds) {
    givenGun(EWeaponState::kInInventory);
    gun_.process(0.0F);
    EXPECT_EQ(gun_.getChargeLevel(), 30.0F);
    EXPECT_EQ(gun_.getAmmoCount(), 100);
    gun_.process(1.0F);
    EXPECT_EQ(gun_.getChargeLevel(), 30.0F);
    EXPECT_EQ(gun_.getChargeRatio(), 1.0F);
    EXPECT_EQ(gun_.getAmmoCount(), 100);
}

// Nothing that drains it is ported yet, so a frame run backwards shows how fast it charges.
TEST_F(CLightGunProcessTest, AGunNothingCarriesChargesInThirtySeconds) {
    givenGun(EWeaponState::kLyingAround);
    gun_.process(-15.0F);
    EXPECT_EQ(gun_.getChargeLevel(), 15.0F);
    EXPECT_EQ(gun_.getChargeRatio(), 0.5F);
    EXPECT_EQ(gun_.getAmmoCount(), 50);
    gun_.process(7.5F);
    EXPECT_EQ(gun_.getChargeLevel(), 22.5F);
    EXPECT_EQ(gun_.getAmmoCount(), 75);
}

// With a battery charging in 10 seconds alongside its own 30, it charges in 7.5.
TEST_F(CLightGunProcessTest, EachBatteryItsCarrierHoldsChargesItAlongside) {
    givenItems({{"CBattery", "Battery", battery(10)}});
    EXPECT_FLOAT_EQ(hero_.getInventory().calculateTotalBatteryCharge(30.0F), 7.5F);
    givenGun(EWeaponState::kInInventory, "Gabriel");
    gun_.process(-1.0F);
    EXPECT_FLOAT_EQ(gun_.getChargeLevel(), 26.0F);
    EXPECT_EQ(gun_.getAmmoCount(), 86);
}

TEST_F(CLightGunProcessTest, OutOfHandItsHumStops) {
    givenGun(EWeaponState::kInInventory);
    EXPECT_CALL(sfx(), killSfx(0));
    EXPECT_CALL(sfx(), startSfx(_)).Times(0);
    gun_.process(0.0F);
}

// The hum is louder and higher the fuller the gun is: from 2 to 2.5 loud, and 1 to 2 times its
// pitch.
TEST_F(CLightGunProcessTest, InHandItHumsWithItsCharge) {
    givenGun(EWeaponState::kInHand);
    {
        const ::testing::InSequence in_order;
        EXPECT_CALL(sfx(), isSfxPlaying(0)).WillOnce(Return(false));
        EXPECT_CALL(sfx(), pushSfxOptions());
        EXPECT_CALL(sfx(), setNextSfxTrackedFloatPosition(&gun_.getLocation().position));
        EXPECT_CALL(sfx(), setNextSfxVolume(2.5F));
        EXPECT_CALL(sfx(), setNextSfxBaseFrequency(2.0F));
        EXPECT_CALL(sfx(), startSfx(std::string_view("cre-charge.wav"))).WillOnce(Return(kHum));
        EXPECT_CALL(sfx(), popSfxOptions());
    }
    gun_.process(0.0F);
    ::testing::Mock::VerifyAndClearExpectations(&sfx());
    EXPECT_CALL(sfx(), isSfxPlaying(kHum)).WillOnce(Return(true));
    EXPECT_CALL(sfx(), setSfxVolume(kHum, 2.25F));
    EXPECT_CALL(sfx(), setSfxBaseFrequency(kHum, 1.5F));
    EXPECT_CALL(sfx(), startSfx(_)).Times(0);
    EXPECT_CALL(sfx(), killSfx(_)).Times(0);
    gun_.process(-15.0F);
}

// The inventory charges the light guns its hero holds but doesn't hold in hand; the hero's frame
// does the one in hand.
TEST_F(CLightGunProcessTest, TheInventoryChargesTheLightGunsNotInHand) {
    const std::string held = std::format("{}\"cre.kfm\"\n\"Gabriel\"\n2\n5\n0\n0\n", kDemonFields);
    const std::string carried =
        std::format("{}\"cre.kfm\"\n\"Gabriel\"\n1\n5\n0\n0\n", kDemonFields);
    classes_.get().setSavedVersion(CWeapon::kType, kWeaponVersion);
    givenItems({{"CLightGun", "Held", held}, {"CLightGun", "Carried", carried}});
    hero_.getInventory().updateInventory(0.0F);
    const auto items = hero_.getInventory().getItems();
    EXPECT_EQ(dynamic_cast<const CWeapon &>(*items[0]).getAmmoCount(), 5);
    EXPECT_EQ(dynamic_cast<const CWeapon &>(*items[1]).getAmmoCount(), 100);
}

TEST(CLightGun, TheFunctionsNotPortedYetQuit) {
    CTestClasses classes;
    CLightGun gun{classes.get()};
    const NotPortedCalls calls = {
        {"fire", [&] { static_cast<void>(gun.fire()); }},
        {"getDamage", [&] { static_cast<void>(gun.getDamage()); }},
        {"renderAimBeam", [&] { gun.renderAimBeam(); }},
    };
    expectEachQuitsNotPorted("CLightGun", calls);
}

} // namespace
} // namespace nocturne::core
