#pragma once

#include <cstdint>

namespace nocturne::core {

// What kind of weapon it is, which decides how a hero holds, aims and fires it.
enum class EWeaponType : std::uint8_t {
    kGun = 0,
    kShotgun = 1,
    kLightGun = 2,
    kDynamite = 3,
    kTommyGun = 4,
    kFlashlight = 5,
    kUnused = 6,
    kMelee = 7,
    kBaron = 8,
};

// How holding the fire button fires it.
enum class EFireMode : std::uint8_t {
    kAutomatic = 0,
    kSingle = 1,
    kPump = 2,
};

} // namespace nocturne::core
