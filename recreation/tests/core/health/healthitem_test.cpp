#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/box/boundingbox3d.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/health/healthitem.h"
#include "core/hero/hero.h"
#include "tests/mocks/core/keyframedactorfixture.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/oneframemodel.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/engine/podfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CHealthItem, DerivesFromCDemonActor) {
    static_assert(std::is_base_of_v<CDemonActor, CHealthItem>);
}

TEST(CHealthItem, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CHealthItem>);
}

TEST(CHealthItem, IsConcrete) {
    static_assert(!std::is_abstract_v<CHealthItem>);
}

TEST(CHealthItem, Constructors) {
    static_assert(std::is_constructible_v<CHealthItem, CActor &>);
}

TEST(CHealthItem, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CHealthItem::setup), void (CHealthItem::*)()>);
    static_assert(std::is_same_v<decltype(&CHealthItem::process), void (CHealthItem::*)(float)>);
    static_assert(std::is_same_v<decltype(&CHealthItem::renderOpaque),
                                 int (CHealthItem::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CHealthItem::getBoundingBox),
                                 CBoundingBox3D *(CHealthItem::*)(CBoundingBox3D *)>);
    static_assert(std::is_same_v<decltype(&CHealthItem::getCollisionType),
                                 ECollisionType (CHealthItem::*)(SCollisionInfo *)>);
    static_assert(
        std::is_same_v<decltype(&CHealthItem::onPickup), void (CHealthItem::*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CHealthItem::canPickup), int (CHealthItem::*)(CDemonActor *)>);
    static_assert(std::is_same_v<decltype(&CHealthItem::getActorType),
                                 const CDemonActorType &(CHealthItem::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CHealthItem::archive), void (CHealthItem::*)(CActorArchive &)>);
    static_assert(
        std::is_same_v<decltype(&CHealthItem::useItem), int (CHealthItem::*)(CCharacter *)>);
}

TEST(CHealthItem, ItsRecordIsVersion3UnderCDemonActorAndMissionsCanCreateOne) {
    EXPECT_EQ(CHealthItem::kType.class_name, "CHealthItem");
    EXPECT_EQ(CHealthItem::kType.parent_type, &CDemonActor::kType);
    EXPECT_EQ(CHealthItem::kType.latest_version, 3);
    ASSERT_NE(CHealthItem::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CHealthItem::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CHealthItem::kType);
}

TEST(CHealthItem, AHealthItemGivesBackFiftyHitPointsOnce) {
    CTestClasses classes;
    const CHealthItem item{classes.get()};
    EXPECT_EQ(item.getModel().getModelName(), "bullet.kfm");
    EXPECT_EQ(item.getUseCount(), 1);
    EXPECT_EQ(item.getHpRestored(), 50.0F);
}

TEST(CHealthItem, AHealthItemIsReadWithItsModelAndUses) {
    CTestClasses classes;
    CHealthItem item{classes.get()};
    CTestFieldsArchive archive(item, CHealthItem::kType, 3,
                               "\"medkit.kfm\"\n3 // useCount\n25 // hpRestored\n");
    item.archive(archive.get());
    EXPECT_EQ(item.getLocation().area_id, CTestFieldsArchive::kArea);
    EXPECT_EQ(item.getModel().getModelName(), "medkit.kfm");
    EXPECT_EQ(item.getUseCount(), 3);
    EXPECT_EQ(item.getHpRestored(), 25.0F);
    EXPECT_TRUE(archive.isFinished());
}

// Version 2 also held a shown name, which is passed over.
TEST(CHealthItem, AVersionTwoHealthItemsNameIsDropped) {
    CTestClasses classes;
    CHealthItem item{classes.get()};
    CTestFieldsArchive archive(item, CHealthItem::kType, 2,
                               "\"medkit.kfm\"\n3\n25\n\"Medkit\" // descriptiveName\n");
    item.archive(archive.get());
    EXPECT_EQ(item.getHpRestored(), 25.0F);
    EXPECT_TRUE(archive.isFinished());
}

TEST(CHealthItem, ProcessingLeavesTheItemAsItIs) {
    CTestClasses classes;
    CHealthItem item{classes.get()};
    item.process(1.0F);
    EXPECT_EQ(item.getUseCount(), 1);
    EXPECT_EQ(item.getHpRestored(), 50.0F);
}

TEST(CHealthItem, NothingMeetsAHealthItem) {
    CTestClasses classes;
    CHealthItem item{classes.get()};
    SCollisionInfo collision_info;
    EXPECT_EQ(item.getCollisionType(&collision_info), ECollisionType::kNone);
}

TEST(CHealthItem, TheFunctionsNotPortedYetQuit) {
    CTestClasses classes;
    CHealthItem item{classes.get()};
    const NotPortedCalls calls = {
        {"onPickup", [&] { item.onPickup(nullptr); }},
    };
    expectEachQuitsNotPorted("CHealthItem", calls);
}

TEST(CHealthItem, OnlyAHeroPicksItUpIntoTheInventory) {
    CTestClasses classes;
    CHealthItem item{classes.get()};
    CTestActor hero{CHero::kType};
    CTestActor other{kTestBaseType};
    EXPECT_EQ(item.canPickup(&hero), 2);
    EXPECT_EQ(item.canPickup(&other), 0);
}

class CHealthItemBoundsTest : public engine::CPodFixture {};

TEST_F(CHealthItemBoundsTest, ItsBoxIsItsModelsFirstFrames) {
    givenFile("models\\bullet.kfm", oneFrameModel());
    CTestClasses classes{dosio_};
    classes.getKeyFramedModel().load("bullet.kfm");
    CHealthItem item{classes.get()};
    item.setup();
    CBoundingBox3D box;
    EXPECT_EQ(item.getBoundingBox(&box), &box);
    expectOneFrameBounds(box);
}

TEST(CHealthItem, SettingUpFindsItsModel) {
    CTestClasses classes;
    CHealthItem item{classes.get()};
    EXPECT_CALL(classes.getKeyFramedModels(), loadModel(::testing::StrEq("bullet.kfm")))
        .WillOnce(::testing::ReturnRef(classes.getKeyFramedModel()));
    item.setup();
}

class CHealthItemDrawTest : public CKeyFramedActorFixture {
protected:
    CHealthItemDrawTest() {
        ready(item_);
    }

    CHealthItem item_{classes_.get()};
};

TEST_F(CHealthItemDrawTest, AnItemInViewIsDrawnWithTheOpaqueActors) {
    EXPECT_EQ(item_.renderOpaque(render_owners_), 1);
    EXPECT_TRUE(drawn());
}

TEST_F(CHealthItemDrawTest, AHiddenItemIsNotDrawn) {
    hideEverything();
    EXPECT_EQ(item_.renderOpaque(render_owners_), 0);
    EXPECT_FALSE(drawn());
}

} // namespace
} // namespace nocturne::core
