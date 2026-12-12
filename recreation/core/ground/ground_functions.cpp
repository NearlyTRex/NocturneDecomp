#include "core/ground/ground_functions.h"

#include "core/actor/groundtype.h"

#include <string_view>

namespace nocturne::core {

// Grass sounds as dirt; a type of no code, the default among them, as "df".
// deferred: BW1's leaves (type 14, "lv"), BW2's words ("dirt", "rock", "wood", "leaves") and
//   BW3's type 14 as dirt, with a manifest table of each game's ground codes
// nocedit 0x004eece0
// nocturne 0x004b11b0
// bw1 0x004e7010
// bw2 0x004ca7c0
// bw3 0x004cf9a0
std::string_view getGroundTypeCode(EGroundType type) {
    switch (type) {
    case EGroundType::kNone:
        return "no";
    case EGroundType::kConcrete:
        return "ct";
    case EGroundType::kDirt:
    case EGroundType::kGrass:
        return "dt";
    case EGroundType::kMetal:
        return "mt";
    case EGroundType::kWater:
        return "wt";
    case EGroundType::kWood:
        return "wd";
    case EGroundType::kMarble:
        return "mb";
    case EGroundType::kMud:
        return "md";
    case EGroundType::kCarpet:
        return "cp";
    case EGroundType::kBlood:
        return "bd";
    case EGroundType::kGlass:
        return "gl";
    case EGroundType::kGravel:
        return "gr";
    default:
        return "df";
    }
}

} // namespace nocturne::core
