#include "core/actor/demonactortype.h"
#include "core/turret/turret.h"

#include <gtest/gtest.h>

#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CTurret, DerivesFromCWeapon) {
    static_assert(std::is_base_of_v<CWeapon, CTurret>);
}

TEST(CTurret, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CTurret>);
}

TEST(CTurret, IsConcrete) {
    static_assert(!std::is_abstract_v<CTurret>);
}

TEST(CTurret, Constructors) {
    static_assert(std::is_constructible_v<CTurret, CActor &>);
}

TEST(CTurret, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CTurret::setup), void (CTurret::*)()>);
    static_assert(std::is_same_v<decltype(&CTurret::process), void (CTurret::*)(float)>);
    static_assert(std::is_same_v<decltype(&CTurret::renderOpaque),
                                 int (CTurret::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CTurret::getBoundingBox),
                                 CBoundingBox3D *(CTurret::*)(CBoundingBox3D *)>);
    static_assert(std::is_same_v<decltype(&CTurret::canPickup), int (CTurret::*)(CDemonActor *)>);
    static_assert(std::is_same_v<decltype(&CTurret::getInteractionInfo),
                                 void (CTurret::*)(SInteractionInfo *)>);
    static_assert(
        std::is_same_v<decltype(&CTurret::startInteraction), int (CTurret::*)(CDemonActor *)>);
    static_assert(std::is_same_v<decltype(&CTurret::updateInteraction),
                                 int (CTurret::*)(common::UOrientationVector *, SPlayerInput *)>);
    static_assert(
        std::is_same_v<decltype(&CTurret::stopInteraction), void (CTurret::*)(CDemonActor *)>);
    static_assert(std::is_same_v<decltype(&CTurret::getActorType),
                                 const CDemonActorType &(CTurret::*)() const>);
    static_assert(std::is_same_v<decltype(&CTurret::archive), void (CTurret::*)(CActorArchive &)>);
    static_assert(std::is_same_v<decltype(&CTurret::getMuzzlePoint),
                                 common::CVector3f *(CTurret::*)(common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CTurret::fire), int (CTurret::*)()>);
    static_assert(std::is_same_v<decltype(&CTurret::getDamage), float (CTurret::*)()>);
}

TEST(CTurret, ItsRecordIsVersion2UnderCWeapon) {
    EXPECT_EQ(CTurret::kType.class_name, "CTurret");
    EXPECT_EQ(CTurret::kType.parent_type, &CWeapon::kType);
    EXPECT_EQ(CTurret::kType.factory_func, nullptr);
    EXPECT_EQ(CTurret::kType.latest_version, 2);
}

} // namespace
} // namespace nocturne::core
