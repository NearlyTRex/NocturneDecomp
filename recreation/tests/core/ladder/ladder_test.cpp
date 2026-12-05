#include "core/actor/demonactortype.h"
#include "core/ladder/ladder.h"

#include <gtest/gtest.h>

#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CLadder, DerivesFromCDemonActor) {
    static_assert(std::is_base_of_v<CDemonActor, CLadder>);
}

TEST(CLadder, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CLadder>);
}

TEST(CLadder, IsConcrete) {
    static_assert(!std::is_abstract_v<CLadder>);
}

TEST(CLadder, Constructors) {
    static_assert(std::is_constructible_v<CLadder>);
}

TEST(CLadder, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CLadder::setup), void (CLadder::*)()>);
    static_assert(std::is_same_v<decltype(&CLadder::process), void (CLadder::*)(float)>);
    static_assert(std::is_same_v<decltype(&CLadder::renderOpaque),
                                 int (CLadder::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CLadder::getBoundingBox),
                                 CBoundingBox3D *(CLadder::*)(CBoundingBox3D *)>);
    static_assert(std::is_same_v<decltype(&CLadder::getCollisionType),
                                 ECollisionType (CLadder::*)(SCollisionInfo *)>);
    static_assert(std::is_same_v<decltype(&CLadder::getGroundType), EGroundType (CLadder::*)()>);
    static_assert(std::is_same_v<decltype(&CLadder::getActorType),
                                 const CDemonActorType &(CLadder::*)() const>);
    static_assert(std::is_same_v<decltype(&CLadder::archive), void (CLadder::*)(CActorArchive &)>);
}

TEST(CLadder, ItsRecordIsVersion2UnderCDemonActor) {
    EXPECT_EQ(CLadder::kType.class_name, "CLadder");
    EXPECT_EQ(CLadder::kType.parent_type, &CDemonActor::kType);
    EXPECT_EQ(CLadder::kType.factory_func, nullptr);
    EXPECT_EQ(CLadder::kType.latest_version, 2);
}

} // namespace
} // namespace nocturne::core
