#pragma once

#include "core/color3i.h"
#include "engine/fwd.h"

#include <cstdint>

namespace nocturne::core {

// What a character bleeds.
enum class EBloodType : std::uint8_t {
    kRed = 0,
    kIchor = 1,
    kNone = 2,
};

// The type a save's number stands for; any other number is red, as it was drawn.
[[nodiscard]] EBloodType toBloodType(int number);
// What the light on the blood is scaled by, a channel's whole 0xffff; none is black.
[[nodiscard]] CColor3i getBloodColor(EBloodType blood_type, const engine::SBlood &blood);

} // namespace nocturne::core
