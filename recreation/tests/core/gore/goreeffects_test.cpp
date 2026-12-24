#include "common/math/vector3f.h"
#include "core/gore/goreeffects.h"

#include <gtest/gtest.h>

#include <optional>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(IGoreEffects, IsAnInterface) {
    static_assert(std::is_abstract_v<IGoreEffects>);
    static_assert(std::has_virtual_destructor_v<IGoreEffects>);
}

TEST(IGoreEffects, PublicInterface) {
    static_assert(std::is_same_v<decltype(&IGoreEffects::spawnBloodBurst),
                                 void (IGoreEffects::*)(const common::CVector3f &,
                                                        const std::optional<common::CVector3f> &,
                                                        int, EBloodType)>);
    static_assert(std::is_same_v<decltype(&IGoreEffects::spawnBloodParticles),
                                 void (IGoreEffects::*)(const common::CVector3f &,
                                                        const std::optional<common::CVector3f> &,
                                                        EBloodType)>);
    static_assert(std::is_same_v<decltype(&IGoreEffects::createGroundBloodSplat),
                                 void (IGoreEffects::*)(const common::CVector3f &, EBloodType)>);
    static_assert(std::is_same_v<decltype(&IGoreEffects::createWallBloodSplat),
                                 void (IGoreEffects::*)(const common::CVector3f &,
                                                        const common::CVector3f &, EBloodType)>);
    static_assert(std::is_same_v<decltype(&IGoreEffects::createBloodPool),
                                 void (IGoreEffects::*)(const common::CVector3f &, EBloodType)>);
}

} // namespace
} // namespace nocturne::core
