#include "common/math/vector3f.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/battery/battery.h"
#include "core/boxactor/boxpickuptype.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/hero/hero.h"
#include "tests/mocks/core/notportedcalls.h"
#include "tests/mocks/core/renderownersstandin.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/core/testfieldsarchive.h"

#include <gtest/gtest.h>

#include <memory>
#include <type_traits>
#include <utility>

namespace nocturne::core {
namespace {

TEST(CBattery, DerivesFromCDemonActor) {
    static_assert(std::is_base_of_v<CDemonActor, CBattery>);
}

TEST(CBattery, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CBattery>);
}

TEST(CBattery, IsConcrete) {
    static_assert(!std::is_abstract_v<CBattery>);
}

TEST(CBattery, Constructors) {
    static_assert(std::is_constructible_v<CBattery, CActor &>);
}

TEST(CBattery, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CBattery::setup), void (CBattery::*)()>);
    static_assert(std::is_same_v<decltype(&CBattery::process), void (CBattery::*)(float)>);
    static_assert(std::is_same_v<decltype(&CBattery::renderOpaque),
                                 int (CBattery::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CBattery::getBoundingBox),
                                 CBoundingBox3D *(CBattery::*)(CBoundingBox3D *)>);
    static_assert(std::is_same_v<decltype(&CBattery::getCollisionType),
                                 ECollisionType (CBattery::*)(SCollisionInfo *)>);
    static_assert(std::is_same_v<decltype(&CBattery::canPickup), int (CBattery::*)(CDemonActor *)>);
    static_assert(std::is_same_v<decltype(&CBattery::pickup), void (CBattery::*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CBattery::onDropped), void (CBattery::*)(common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CBattery::getCarrier), CDemonActor *(CBattery::*)()>);
    static_assert(std::is_same_v<decltype(&CBattery::getActorType),
                                 const CDemonActorType &(CBattery::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CBattery::archive), void (CBattery::*)(CActorArchive &)>);
}

TEST(CBattery, ItsRecordIsVersion1UnderCDemonActorAndMissionsCanCreateOne) {
    EXPECT_EQ(CBattery::kType.class_name, "CBattery");
    EXPECT_EQ(CBattery::kType.parent_type, &CDemonActor::kType);
    EXPECT_EQ(CBattery::kType.latest_version, 1);
    ASSERT_NE(CBattery::kType.factory_func, nullptr);
    CTestClasses classes;
    const std::unique_ptr<CDemonActor> actor = CBattery::kType.factory_func(classes.get());
    EXPECT_EQ(&actor->getActorType(), &CBattery::kType);
}

TEST(CBattery, ABatteryIsAQuestionMarkThatChargesAndRunsDownInThirtySeconds) {
    CTestClasses classes;
    const CBattery battery{classes.get()};
    EXPECT_EQ(battery.getModel().getModelName(), "question.kfm");
    EXPECT_EQ(battery.getRechargeTime(), 30.0F);
    EXPECT_EQ(battery.getDischargeTime(), 30.0F);
}

TEST(CBattery, ABatteryIsReadWithItsModelAndTimes) {
    CTestClasses classes;
    CBattery battery{classes.get()};
    CTestFieldsArchive archive(battery, CBattery::kType, 1,
                               "\t\"BATTERY.KFM\"    // modelName\n\t10    // rechargeTime\n"
                               "\t20    // dischargeTime\n");
    battery.archive(archive.get());
    EXPECT_TRUE(archive.isFinished());
    EXPECT_EQ(battery.getModel().getModelName(), "BATTERY.KFM");
    EXPECT_EQ(battery.getRechargeTime(), 10.0F);
    EXPECT_EQ(battery.getDischargeTime(), 20.0F);
}

TEST(CBattery, NothingMeetsABattery) {
    CTestClasses classes;
    CBattery battery{classes.get()};
    SCollisionInfo collision_info;
    EXPECT_EQ(battery.getCollisionType(&collision_info), ECollisionType::kNone);
}

TEST(CBattery, TheFunctionsNotPortedYetQuit) {
    CTestClasses classes;
    CBattery battery{classes.get()};
    const CRenderOwnersStandIn owners;
    const NotPortedCalls calls = {
        {"setup", [&] { battery.setup(); }},
        {"process", [&] { battery.process(0.0F); }},
        {"renderOpaque", [&] { static_cast<void>(battery.renderOpaque(owners.get())); }},
        {"getBoundingBox", [&] { static_cast<void>(battery.getBoundingBox(nullptr)); }},
    };
    expectEachQuitsNotPorted("CBattery", calls);
}

TEST(CBattery, OnlyAHeroTakesABatteryIntoItsInventory) {
    CTestClasses classes;
    CBattery battery{classes.get()};
    CTestActor hero{CHero::kType};
    CTestActor other{kTestBaseType};
    EXPECT_EQ(battery.canPickup(&hero), std::to_underlying(EBoxPickupType::kInventory));
    EXPECT_EQ(battery.canPickup(&other), std::to_underlying(EBoxPickupType::kCant));
    EXPECT_EQ(battery.canPickup(nullptr), std::to_underlying(EBoxPickupType::kCant));
}

TEST(CBattery, ABatteryIsCarriedFromPickingUpUntilDropped) {
    CTestClasses classes;
    CBattery battery{classes.get()};
    CTestActor hero{CHero::kType};
    EXPECT_EQ(battery.getCarrier(), nullptr);
    battery.pickup(&hero);
    EXPECT_EQ(battery.getCarrier(), &hero);
    common::CVector3f thrown;
    battery.onDropped(&thrown);
    EXPECT_EQ(battery.getCarrier(), nullptr);
}

} // namespace
} // namespace nocturne::core
