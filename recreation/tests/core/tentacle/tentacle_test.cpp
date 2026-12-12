#include "core/actor/demonactortype.h"
#include "core/tentacle/tentacle.h"

#include <gtest/gtest.h>

#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CTentacle, DerivesFromCEnemy) {
    static_assert(std::is_base_of_v<CEnemy, CTentacle>);
}

TEST(CTentacle, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CTentacle>);
}

TEST(CTentacle, IsConcrete) {
    static_assert(!std::is_abstract_v<CTentacle>);
}

TEST(CTentacle, Constructors) {
    static_assert(std::is_constructible_v<CTentacle>);
}

TEST(CTentacle, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CTentacle::setup), void (CTentacle::*)()>);
    static_assert(std::is_same_v<decltype(&CTentacle::process), void (CTentacle::*)(float)>);
    static_assert(std::is_same_v<decltype(&CTentacle::renderOpaque),
                                 int (CTentacle::*)(const SActorRenderOwners &)>);
    static_assert(
        std::is_same_v<decltype(&CTentacle::shouldIgnoreForTargeting), int (CTentacle::*)()>);
    static_assert(std::is_same_v<decltype(&CTentacle::getActorType),
                                 const CDemonActorType &(CTentacle::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CTentacle::archive), void (CTentacle::*)(CActorArchive &)>);
    static_assert(std::is_same_v<decltype(&CTentacle::attractActorToward),
                                 int (CTentacle::*)(CDemonActor *, common::CVector3f *)>);
}

TEST(CTentacle, ItsRecordIsVersion2UnderCEnemy) {
    EXPECT_EQ(CTentacle::kType.class_name, "CTentacle");
    EXPECT_EQ(CTentacle::kType.parent_type, &CEnemy::kType);
    EXPECT_EQ(CTentacle::kType.factory_func, nullptr);
    EXPECT_EQ(CTentacle::kType.latest_version, 2);
}

} // namespace
} // namespace nocturne::core
