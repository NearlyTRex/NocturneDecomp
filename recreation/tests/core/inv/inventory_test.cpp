#include "common/error/fatalerror.h"
#include "common/random/watcomrandom.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/actor/savetext.h"
#include "core/ammo/ammo.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/game/game.h"
#include "core/inv/inventory.h"
#include "core/melee/melee.h"
#include "core/weapon/weapon.h"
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
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/sound/mocksfxplayer.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <cstdio>
#include <format>
#include <memory>
#include <numbers>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::Return;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

TEST(CInventory, IsConcrete) {
    static_assert(!std::is_abstract_v<CInventory>);
}

TEST(CInventory, Constructors) {
    static_assert(std::is_constructible_v<CInventory>);
}

TEST(CInventory, PublicInterface) {
    static_assert(
        std::is_same_v<decltype(&CInventory::initialize), void (CInventory::*)(CActor &)>);
    static_assert(
        std::is_same_v<decltype(&CInventory::addItem), std::unique_ptr<CDemonActor> (CInventory::*)(
                                                           std::unique_ptr<CDemonActor>, bool)>);
    static_assert(std::is_same_v<decltype(&CInventory::findItemByName),
                                 CDemonActor *(CInventory::*)(char *)>);
    static_assert(
        std::is_same_v<decltype(&CInventory::hasItemOfClass), int (CInventory::*)(char *)>);
    static_assert(
        std::is_same_v<decltype(&CInventory::removeItem),
                       std::unique_ptr<CDemonActor> (CInventory::*)(const CDemonActor &)>);
    static_assert(std::is_same_v<decltype(&CInventory::selectWeapon),
                                 void (CInventory::*)(CDemonActor *, int, int)>);
    static_assert(std::is_same_v<decltype(&CInventory::selectItem), void (CInventory::*)(int)>);
    static_assert(
        std::is_same_v<decltype(&CInventory::cycleWeaponOfSameClass), void (CInventory::*)(int)>);
    static_assert(
        std::is_same_v<decltype(&CInventory::load), void (CInventory::*)(CActorArchive &)>);
    static_assert(std::is_same_v<decltype(&CInventory::setupItems), void (CInventory::*)()>);
    static_assert(
        std::is_same_v<decltype(&CInventory::select), int (CInventory::*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CInventory::getActiveGasMask), CGasMask *(CInventory::*)()>);
    static_assert(
        std::is_same_v<decltype(&CInventory::updateInventory), void (CInventory::*)(float)>);
    static_assert(std::is_same_v<decltype(&CInventory::calculateTotalBatteryCharge),
                                 float (CInventory::*)(float) const>);
    static_assert(
        std::is_same_v<decltype(&CInventory::resetWeaponSwitchTimers), void (CInventory::*)(bool)>);
    static_assert(
        std::is_same_v<decltype(&CInventory::resetInventoryDisplayTimer), void (CInventory::*)()>);
    static_assert(
        std::is_same_v<decltype(&CInventory::renderSelectedItems),
                       void (CInventory::*)(const SInventoryHud &, const SInventoryPanelOwners &)>);
    static_assert(std::is_same_v<decltype(&CInventory::renderAllItems),
                                 void (CInventory::*)(const SInventoryHud &) const>);
    static_assert(std::is_same_v<decltype(&CInventory::checkHasMatchingKey),
                                 int (CInventory::*)(std::uint32_t, int)>);
    static_assert(std::is_same_v<decltype(&CInventory::removeMatchingKeys),
                                 void (CInventory::*)(std::uint32_t)>);
    static_assert(std::is_same_v<decltype(&CInventory::toggleDetailView), void (CInventory::*)()>);
    static_assert(std::is_same_v<decltype(&CInventory::autoUseHealthItem),
                                 void (CInventory::*)(CCharacter &, engine::CConsole &)>);
}

std::unique_ptr<CDemonActor> makeItem(CActor &classes);
std::unique_ptr<CDemonActor> makeGun(CActor &classes);

const CDemonActorType kItemType = makeActorType("CTestItem", &kTestBaseType, &makeItem, 1);
// Of a weapon's class, by its record.
const CDemonActorType kGunType = makeActorType("CTestGun", &CWeapon::kType, &makeGun, 1);

std::unique_ptr<CDemonActor> makeKey(CActor &classes);

// A key's class name, standing in for CKeyActor's own record.
const CDemonActorType kKeyType = makeActorType("CKeyActor", &kTestBaseType, &makeKey, 1);

std::unique_ptr<CDemonActor> makeItem(CActor & /*classes*/) {
    return std::make_unique<CTestActor>(kItemType);
}

std::unique_ptr<CDemonActor> makeKey(CActor & /*classes*/) {
    return std::make_unique<CTestActor>(kKeyType);
}

std::unique_ptr<CDemonActor> makeGun(CActor & /*classes*/) {
    return std::make_unique<CTestActor>(kGunType);
}

TEST(CInventory, AnInventoryStartsEmptyWithAFullBattery) {
    const CInventory inventory;
    EXPECT_TRUE(inventory.getItems().empty());
    EXPECT_EQ(inventory.getSelectedWeapon(), nullptr);
    EXPECT_EQ(inventory.getBatteryCharge(), 100.0F);
}

// Without a key, only a door that wants none opens; saying so isn't ported yet.
TEST(CInventory, WithoutAKeyOnlyAnUnlockedDoorOpens) {
    CInventory inventory;
    EXPECT_EQ(inventory.checkHasMatchingKey(0, 0), 1);
    EXPECT_EQ(inventory.checkHasMatchingKey(0, 1), 1);
    EXPECT_EQ(inventory.checkHasMatchingKey(4, 0), 0);
    expectEachQuitsNotPorted("CInventory",
                             {{"checkHasMatchingKey's messages",
                               [&] { static_cast<void>(inventory.checkHasMatchingKey(4, 1)); }}});
}

// A hero's inventory, read for the hero Gabriel, with the item classes registered.
class CInventoryLoadTest : public ::testing::Test {
protected:
    CInventoryLoadTest() {
        owner_.setActorName("Gabriel");
        classes_.registerActorClass(kItemType);
        classes_.registerActorClass(kGunType);
        classes_.registerActorClass(kKeyType);
        ON_CALL(keyframed_models_, loadModel(::testing::_))
            .WillByDefault(::testing::ReturnRef(ammo_model_));
    }

    // An inventory of the version, held weapon and battery given, listing the items, each of
    // whose bodies is empty.
    static std::string text(int version, int held, const std::vector<std::string> &items) {
        std::string list;
        std::string bodies;
        for (const std::string &item : items) {
            list += std::format("\t\t{}\n", item);
            bodies += std::format("\t\t{{ {}\n\t\t}} {}\n", item, item);
        }
        const std::string battery = version >= 1 ? "\t\t// battery strength\n\t\t60.5\n" : "";
        const std::string closing = version >= 2 ? "\t}\n" : "";
        return std::format("\t{{ // Inventory\n\t\t// fileVersion\n\t\t{}\n\t\t// itemCount\n"
                           "\t\t{}\n\t\t// currentWeapon\n\t\t{}\n{}\t\t// actor name list\n{}"
                           "\t\t// actor data list\n{}{}next",
                           version, items.size(), held, battery, list, bodies, closing);
    }

    // Reads it, then gives what is left after.
    std::string load(const std::string &inventory_text) {
        common::CTextScanner scanner(inventory_text);
        CActorArchive archive(scanner, owner_,
                              {.actor_classes = classes_, .actors = actors_, .crt_random = crt_});
        inventory_.load(archive);
        return std::string(scanner.readLine());
    }

    [[nodiscard]] std::vector<std::string> itemNames() const {
        std::vector<std::string> names;
        for (const std::unique_ptr<CDemonActor> &item : inventory_.getItems()) {
            names.push_back(std::format("{} {}", item->getActorClassName(), item->getActorName()));
        }
        return names;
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
    CTestActor owner_{kTestBaseType};
    CInventory inventory_;
    CKeyFramedModel ammo_model_{game_parts_.getDosIo()};
};

// One draw for each place an item can be drawn at, turned into an angle of up to a full turn, and
// the ammunition counter made and its model found.
TEST_F(CInventoryLoadTest, InitializingDrawsAnAngleForEachPlace) {
    common::CWatcomRandom fresh;
    EXPECT_CALL(keyframed_models_, loadModel(StrEq("bullet.kfm")))
        .WillOnce(::testing::ReturnRef(ammo_model_));
    inventory_.initialize(classes_);
    for (const float angle : inventory_.getItemAngles()) {
        const double expected = fresh.rand() / 32767.0 * 2.0 * std::numbers::pi;
        EXPECT_NEAR(angle, expected, 1e-5);
    }
    EXPECT_EQ(crt_.rand(), fresh.rand());
}

// Other items are passed over for a key.
TEST_F(CInventoryLoadTest, ALockedDoorLooksForAKeyAmongTheItems) {
    load(text(2, -1, {"CTestItem \"Some_ammo\""}));
    EXPECT_EQ(inventory_.checkHasMatchingKey(4, 0), 0);
    load(text(2, -1, {"CTestItem \"Some_ammo\"", "CKeyActor \"Key\""}));
    expectEachQuitsNotPorted("CInventory",
                             {{"checkHasMatchingKey's keys",
                               [&] { static_cast<void>(inventory_.checkHasMatchingKey(4, 0)); }}});
}

// Items the file doesn't list as carried are made from their class and name.
TEST_F(CInventoryLoadTest, TheItemsAreMadeAndTheWeaponHeld) {
    EXPECT_EQ(load(text(2, 1, {"CTestItem \"Some_ammo\"", "CTestGun \"Your_weapon\""})), "next");
    EXPECT_THAT(itemNames(), ::testing::ElementsAre("CTestItem Some_ammo", "CTestGun Your_weapon"));
    EXPECT_EQ(inventory_.getSelectedWeapon(), inventory_.getItems()[1].get());
    EXPECT_EQ(inventory_.getBatteryCharge(), 60.5F);
}

TEST_F(CInventoryLoadTest, ACarriedItemComesFromTheMission) {
    auto carried = std::make_unique<CTestActor>(kGunType);
    const CDemonActor *carried_item = carried.get();
    EXPECT_CALL(actors_, getNextLoadedInventoryActor(StrEq("Your_weapon")))
        .WillOnce(Return(::testing::ByMove(std::move(carried))));
    load(text(2, 0, {"CTestGun \"Your_weapon\""}));
    EXPECT_EQ(inventory_.getItems()[0].get(), carried_item);
}

TEST_F(CInventoryLoadTest, SettingUpTheItemsSetsEachUp) {
    auto carried = std::make_unique<CTestActor>(kGunType);
    const CTestActor &item = *carried;
    EXPECT_CALL(actors_, getNextLoadedInventoryActor(StrEq("Your_weapon")))
        .WillOnce(Return(::testing::ByMove(std::move(carried))));
    load(text(2, 0, {"CTestGun \"Your_weapon\""}));
    inventory_.setupItems();
    EXPECT_EQ(item.getSetupCount(), 1);
}

// Version 0 had no battery and 1 no closing line.
// Saved, the weapon held is its place among the items, the battery %f, and each item is saved in
// full; it reads back as it was.
TEST_F(CInventoryLoadTest, ASavedInventoryReadsBackAsItWas) {
    load(text(2, 1, {"CTestItem \"Some_ammo\"", "CTestGun \"Your_weapon\""}));
    CSaveText save;
    save.indent(1);
    CActorArchive archive(save, owner_,
                          {.actor_classes = classes_, .actors = actors_, .crt_random = crt_});
    inventory_.save(archive);
    const std::string saved = save.getText();
    EXPECT_EQ(saved, "\t{ // Inventory\n\t\t// fileVersion\n\t\t2\n\t\t// itemCount\n\t\t2\n"
                     "\t\t// currentWeapon\n\t\t1\n\t\t// battery strength\n\t\t60.500000\n"
                     "\t\t// actor name list\n\t\tCTestItem \"Some_ammo\"\n"
                     "\t\tCTestGun \"Your_weapon\"\n\t\t// actor data list\n"
                     "\t\t{ CTestItem \"Some_ammo\"\n\t\t} CTestItem \"Some_ammo\"\n"
                     "\t\t{ CTestGun \"Your_weapon\"\n\t\t} CTestGun \"Your_weapon\"\n"
                     "\t} // End inventory\n");
    EXPECT_EQ(load(saved + "next"), "next");
    EXPECT_THAT(itemNames(), ::testing::ElementsAre("CTestItem Some_ammo", "CTestGun Your_weapon"));
    EXPECT_EQ(inventory_.getSelectedWeapon(), inventory_.getItems()[1].get());
    EXPECT_EQ(inventory_.getBatteryCharge(), 60.5F);
}

// With no weapon held, the place written is -1, which reads back as none held.
TEST_F(CInventoryLoadTest, ASavedInventoryHoldingNoWeaponReadsBackHoldingNone) {
    load(text(2, -1, {"CTestItem \"Some_ammo\""}));
    CSaveText save;
    CActorArchive archive(save, owner_,
                          {.actor_classes = classes_, .actors = actors_, .crt_random = crt_});
    inventory_.save(archive);
    const std::string saved = save.getText();
    EXPECT_THAT(saved, ::testing::HasSubstr("// currentWeapon\n\t-1\n"));
    EXPECT_EQ(load(saved + "next"), "next");
    EXPECT_EQ(inventory_.getSelectedWeapon(), nullptr);
}

TEST_F(CInventoryLoadTest, OlderInventoriesHaveFewerParts) {
    EXPECT_EQ(load(text(0, -1, {"CTestItem \"Key\""})), "next");
    EXPECT_EQ(inventory_.getBatteryCharge(), 100.0F);
    EXPECT_EQ(inventory_.getSelectedWeapon(), nullptr);
    EXPECT_EQ(load(text(1, -1, {})), "next");
    EXPECT_EQ(inventory_.getBatteryCharge(), 60.5F);
    EXPECT_TRUE(inventory_.getItems().empty());
}

TEST_F(CInventoryLoadTest, AHeldWeaponThatIsntOneIsFatal) {
    for (const int held : {0, 1}) {
        EXPECT_THAT(
            [&] { load(text(2, held, {"CTestItem \"Key\""})); },
            ThrowsMessage<common::CFatalError>(StrEq("CInventory::load - Can't find your weapon")))
            << held;
    }
}

// The original's hundred places for items overran.
TEST_F(CInventoryLoadTest, MoreItemsThanItHoldsIsFatal) {
    EXPECT_THAT([&] { load("{\n// v\n2\n// count\n101\n// held\n-1\n// list\n"); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("CInventory::load - 101 items is more than it holds")));
}

// Ammunition with no fields of its own to read, for the pistol class CTestGun.
class CTestAmmo : public CAmmo {
public:
    explicit CTestAmmo(CActor &classes) : CAmmo(classes) {
        setWeaponClass("CTestGun");
    }

    void archive(CActorArchive & /*actor_archive*/) override {}
};

// Gabriel's inventory, its items taken from the classes.
class CInventoryTakeTest : public CInventoryLoadTest {
protected:
    // The item, once taken, and the inventory's answer.
    CDemonActor *take(std::unique_ptr<CDemonActor> item) {
        CDemonActor *taken = item.get();
        EXPECT_EQ(owned_.addItem(std::move(item), false), nullptr);
        return taken;
    }

    CWeapon &takeGun() {
        return *castToClass<CWeapon>(take(classes_.createActorByName("CGun")));
    }

    CInventory owned_{false, &owner_};
};

// A weapon lying around is put back into the physics as it is picked up, and isn't held.
TEST_F(CInventoryTakeTest, AnItemTakenIsTheInventorysAndItsOwnerCarriesIt) {
    CWeapon &gun = takeGun();
    EXPECT_THAT(owned_.getItems(), ::testing::SizeIs(1));
    EXPECT_EQ(owned_.getItems()[0].get(), &gun);
    EXPECT_EQ(gun.getCarrier(), &owner_);
    EXPECT_EQ(gun.getSimTimer(), 5.0F);
    EXPECT_EQ(owned_.getSelectedWeapon(), nullptr);
}

TEST_F(CInventoryTakeTest, AnItemItsOwnerCarriesAlreadyIsntDroppedFirst) {
    std::unique_ptr<CDemonActor> gun = classes_.createActorByName("CGun");
    gun->pickup(&owner_);
    CWeapon &weapon = *castToClass<CWeapon>(take(std::move(gun)));
    EXPECT_EQ(weapon.getCarrier(), &owner_);
    EXPECT_EQ(weapon.getSimTimer(), 0.0F);
}

// With no owner, an item another carried is dropped and carried by no one.
TEST_F(CInventoryTakeTest, AnInventoryOfNoOnesLeavesItsItemsUncarried) {
    std::unique_ptr<CDemonActor> gun = classes_.createActorByName("CGun");
    gun->pickup(&owner_);
    CDemonActor *taken = gun.get();
    EXPECT_EQ(inventory_.addItem(std::move(gun), false), nullptr);
    EXPECT_EQ(taken->getCarrier(), nullptr);
}

TEST_F(CInventoryTakeTest, AFullInventoryHandsTheItemBack) {
    for (std::size_t i = 0; i < CInventory::kMaxItems; ++i) {
        take(std::make_unique<CTestActor>(kItemType));
    }
    auto item = std::make_unique<CTestActor>(kItemType);
    const CDemonActor *offered = item.get();
    EXPECT_EQ(owned_.addItem(std::move(item), false).get(), offered);
    EXPECT_THAT(owned_.getItems(), ::testing::SizeIs(CInventory::kMaxItems));
}

// A plain item and a weapon of a class not held go in among the others.
TEST_F(CInventoryTakeTest, ItemsAndWeaponsOfNewClassesGoInAmongTheOthers) {
    take(std::make_unique<CTestActor>(kItemType));
    takeGun();
    take(std::make_unique<CTestActor>(kGunType));
    EXPECT_THAT(owned_.getItems(), ::testing::SizeIs(3));
}

TEST_F(CInventoryTakeTest, SayingWhatWasFoundIsNotPortedYet) {
    expectEachQuitsNotPorted(
        "CInventory",
        {{"addItem's message", [&] {
              static_cast<void>(owned_.addItem(std::make_unique<CTestActor>(kItemType), true));
          }}});
}

TEST_F(CInventoryTakeTest, AmmunitionAndMeleeWeaponsAreNotPortedYet) {
    expectEachQuitsNotPorted(
        "CInventory",
        {{"addItem's ammunition",
          [&] { static_cast<void>(owned_.addItem(std::make_unique<CTestAmmo>(classes_), false)); }},
         {"addItem's melee weapons", [&] {
              static_cast<void>(owned_.addItem(std::make_unique<CTestActor>(CMelee::kType), false));
          }}});
}

// A second weapon of a class held, or one whose ammunition is held, would be merged; ammunition
// for another class is passed over.
TEST_F(CInventoryTakeTest, AWeaponOfAClassHeldIsNotPortedYet) {
    take(std::make_unique<CTestActor>(kGunType));
    expectEachQuitsNotPorted(
        "CInventory",
        {{"addItem's weapons held", [&] {
              static_cast<void>(owned_.addItem(std::make_unique<CTestActor>(kGunType), false));
          }}});
}

TEST_F(CInventoryTakeTest, AWeaponWhoseAmmunitionIsHeldIsNotPortedYet) {
    EXPECT_CALL(actors_, getNextLoadedInventoryActor(StrEq("Ammo")))
        .WillOnce(Return(::testing::ByMove(std::make_unique<CTestAmmo>(classes_))));
    load(text(2, -1, {"CAmmo \"Ammo\""}));
    ASSERT_EQ(inventory_.getItems().size(), 1U);
    EXPECT_EQ(inventory_.addItem(classes_.createActorByName("CGun"), false), nullptr);
    expectEachQuitsNotPorted(
        "CInventory",
        {{"addItem's weapons held", [&] {
              static_cast<void>(inventory_.addItem(std::make_unique<CTestActor>(kGunType), false));
          }}});
}

} // namespace
} // namespace nocturne::core
