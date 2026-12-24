#pragma once

#include <cstdint>

namespace nocturne::core {

// What harms a character: what the world does to it, then from 100 what attacks it.
enum class EDamageType : std::uint8_t {
    kGeneric = 0,
    kDrown = 1,
    kFall = 2,
    kExplode = 3,
    kFallApart = 4,
    kShatter = 5,
    kElectrocute = 6,
    kChopped = 7,
    kCrushed = 8,
    kImpale = 9,
    kFire = 10,
    kUnused = 11,
    kAttackGeneric = 100,
    kAttackBullet = 101,
    kAttackFire = 102,
    kAttackBlade = 103,
    kAttackStake = 104,
    kAttackGas = 105,
    kAttackElectrocute = 106,
    kPiercing = 107,
    kBurn = 108,
    kShadow = 109,
};

// Whether something attacks with it, rather than the world harming.
[[nodiscard]] constexpr bool isAttack(EDamageType damage_type) {
    return damage_type >= EDamageType::kAttackGeneric;
}

} // namespace nocturne::core
