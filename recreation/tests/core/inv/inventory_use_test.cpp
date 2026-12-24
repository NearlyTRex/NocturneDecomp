#include "core/actor/actor.h"
#include "core/health/healthitem.h"
#include "core/inv/inventory.h"
#include "core/weapon/weapon.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <format>
#include <memory>
#include <string_view>
#include <utility>

namespace nocturne::core {
namespace {

using ::testing::IsEmpty;
using ::testing::SizeIs;

const CDemonActorType kGunType = makeActorType("CTestGun", &CWeapon::kType, nullptr, 1);

// A health item that can be handed over.
class CHandyHealthItem : public CHealthItem {
public:
    using CHealthItem::CHealthItem;

    void onPickup(CDemonActor * /*owner*/) override {}
};

class CInventoryUseTest : public ::testing::Test {
protected:
    CDemonActor *carry(std::unique_ptr<CDemonActor> item) {
        CDemonActor *taken = item.get();
        EXPECT_EQ(inventory_.addItem(std::move(item), false), nullptr);
        return taken;
    }

    const CHealthItem *carryHealth(int uses) {
        auto item = std::make_unique<CHandyHealthItem>(classes_.get());
        CTestFieldsArchive archive(*item, CHealthItem::kType, 3,
                                   std::format("\"medkit.kfm\"\n{}\n25\n", uses));
        item->archive(archive.get());
        const CHealthItem *taken = item.get();
        carry(std::move(item));
        return taken;
    }

    void use() {
        inventory_.autoUseHealthItem(user_, classes_.getConsole());
    }

    CTestClasses classes_;
    CTestHero user_{classes_.get()};
    CInventory inventory_;
};

TEST_F(CInventoryUseTest, AnItemTakenOutIsHandedBack) {
    CDemonActor *item = carry(std::make_unique<CTestActor>(kTestBaseType));
    const CTestActor other{kTestBaseType};
    EXPECT_EQ(inventory_.removeItem(other), nullptr);
    EXPECT_THAT(inventory_.getItems(), SizeIs(1));
    EXPECT_EQ(inventory_.removeItem(*item).get(), item);
    EXPECT_THAT(inventory_.getItems(), IsEmpty());
}

TEST_F(CInventoryUseTest, AWeaponTakenOutIsHeldNoMore) {
    CDemonActor *gun = carry(std::make_unique<CTestActor>(kGunType));
    inventory_.selectWeapon(gun, CInventory::kAnyWeaponGroup, 0);
    ASSERT_EQ(inventory_.getSelectedWeapon(), gun);
    EXPECT_NE(inventory_.removeItem(*gun), nullptr);
    EXPECT_EQ(inventory_.getSelectedWeapon(), nullptr);
}

TEST_F(CInventoryUseTest, TheFirstHealthItemIsUsedWhenNoneIsSelected) {
    carry(std::make_unique<CTestActor>(kTestBaseType));
    const CHealthItem *first = carryHealth(2);
    const CHealthItem *second = carryHealth(2);
    user_.setHitPoints(10.0F);
    use();
    EXPECT_EQ(user_.getHitPoints(), 35.0F);
    EXPECT_EQ(first->getUseCount(), 1);
    EXPECT_EQ(second->getUseCount(), 2);
    EXPECT_EQ(classes_.getConsole().getRow(0), "Auto use health");
}

TEST_F(CInventoryUseTest, TheSelectedHealthItemIsUsedFirst) {
    const CHealthItem *first = carryHealth(2);
    const CHealthItem *second = carryHealth(2);
    inventory_.selectItem(1);
    inventory_.selectItem(1);
    user_.setHitPoints(10.0F);
    use();
    EXPECT_EQ(first->getUseCount(), 2);
    EXPECT_EQ(second->getUseCount(), 1);
    EXPECT_EQ(classes_.getConsole().getRow(0), "Auto use selected health");
}

// Then the next is used, as the one gone is selected no more.
TEST_F(CInventoryUseTest, AnItemUsedUpGoes) {
    carryHealth(1);
    const CHealthItem *second = carryHealth(2);
    inventory_.selectItem(1);
    user_.setHitPoints(10.0F);
    use();
    ASSERT_THAT(inventory_.getItems(), SizeIs(1));
    EXPECT_EQ(inventory_.getItems()[0].get(), second);
    use();
    EXPECT_EQ(second->getUseCount(), 1);
}

TEST_F(CInventoryUseTest, OneWellEnoughUsesNone) {
    const CHealthItem *item = carryHealth(1);
    user_.setHitPoints(98.5F);
    use();
    EXPECT_EQ(user_.getHitPoints(), 98.5F);
    EXPECT_EQ(item->getUseCount(), 1);
}

TEST_F(CInventoryUseTest, WithNoneLeftTheConsoleSaysSo) {
    user_.setHitPoints(10.0F);
    use();
    EXPECT_EQ(user_.getHitPoints(), 10.0F);
    EXPECT_EQ(classes_.getConsole().getRow(0), "no more auto health left");
}

} // namespace
} // namespace nocturne::core
