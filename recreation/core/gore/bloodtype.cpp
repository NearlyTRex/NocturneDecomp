#include "core/gore/bloodtype.h"

#include "core/color3i.h"
#include "engine/package/gamecontent.h"

#include <utility>

namespace nocturne::core {
namespace {

constexpr CColor3i kRedBlood{.r = 0x2000};

} // namespace

EBloodType toBloodType(int number) {
    for (const EBloodType type : {EBloodType::kIchor, EBloodType::kNone}) {
        if (std::cmp_equal(number, std::to_underlying(type))) {
            return type;
        }
    }
    return EBloodType::kRed;
}

// deferred: BW3's fourth type, a random hue each time it is drawn, with whatever gives it
// nocedit 0x004eb950
// nocturne 0x004ae020
// bw3 0x004cc970
CColor3i getBloodColor(EBloodType blood_type, const engine::SBlood &blood) {
    switch (blood_type) {
    case EBloodType::kIchor:
        return {.r = blood.ichor_colour[0], .g = blood.ichor_colour[1], .b = blood.ichor_colour[2]};
    case EBloodType::kNone:
        return {};
    default:
        return kRedBlood;
    }
}

} // namespace nocturne::core
