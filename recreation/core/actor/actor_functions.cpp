#include "core/actor/actor_functions.h"

#include "common/math/extendedfloat.h"
#include "common/text/scan.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>
#include <string_view>

namespace nocturne::core {
namespace {

void skipWhitespace(std::string_view &text) {
    text.remove_prefix(std::min(text.find_first_not_of(common::kWhitespace), text.size()));
}

// Takes c, and a second c after it if there is one.
void takeOperator(std::string_view &text, char c) {
    text.remove_prefix(1);
    if (text.starts_with(c)) {
        text.remove_prefix(1);
    }
}

std::optional<bool> matchClassExpression(const CDemonActorType &type, std::string_view &text);

// A name runs to the first character that isn't a letter or digit.
// nocedit 0x0040c4f0
std::optional<bool> matchClassTerm(const CDemonActorType &type, std::string_view &text) {
    skipWhitespace(text);
    if (text.starts_with('(')) {
        text.remove_prefix(1);
        const std::optional<bool> inner = matchClassExpression(type, text);
        if (!inner) {
            return std::nullopt;
        }
        skipWhitespace(text);
        if (!text.starts_with(')')) {
            return std::nullopt;
        }
        text.remove_prefix(1);
        return inner;
    }
    if (text.starts_with('!')) {
        text.remove_prefix(1);
        const std::optional<bool> negated = matchClassTerm(type, text);
        if (!negated) {
            return std::nullopt;
        }
        return !*negated;
    }
    if (text.empty() || !isClassNameCharacter(text.front())) {
        return std::nullopt;
    }
    std::uint32_t hash = 0;
    while (!text.empty() && isClassNameCharacter(text.front())) {
        hash = mixClassNameHash(hash, text.front());
        text.remove_prefix(1);
    }
    return checkNameHash(&type, hash);
}

// An '&' can only clear the result and an '|' or a bare term only set it. It stops before a ')'.
// nocedit 0x0040c610
std::optional<bool> matchClassExpression(const CDemonActorType &type, std::string_view &text) {
    bool result = false;
    while (true) {
        skipWhitespace(text);
        if (text.empty() || text.front() == ')') {
            return result;
        }
        const char op = text.front();
        if (op == '|' || op == '&') {
            takeOperator(text, op);
        }
        const std::optional<bool> term = matchClassTerm(type, text);
        if (!term) {
            return std::nullopt;
        }
        if (op == '&') {
            result = result && *term;
        } else {
            result = result || *term;
        }
    }
}

// Pi, a whole turn and turns to a radian, as the original's doubles hold them.
constexpr double kHalfTurn = 3.1415926535;
constexpr double kTurn = 6.283185307;
constexpr double kTurnsPerRadian = 0.15915494309644432;

// nocedit 0x0040c740
bool matchesClassName(const CDemonActorType &type, std::string_view class_name) {
    return matchClassExpression(type, class_name).value_or(false);
}

} // namespace

// nocedit 0x0040c6d0
bool isOfClass(const CDemonActor *actor_ptr, std::string_view class_name) {
    return actor_ptr != nullptr && matchesClassName(actor_ptr->getActorType(), class_name);
}

// nocedit 0x0040c760
bool isOfClassHash(const CDemonActor *actor_ptr, std::uint32_t class_name_hash) {
    return actor_ptr != nullptr && checkNameHash(&actor_ptr->getActorType(), class_name_hash);
}

// nocedit 0x0040c790
CDemonActor *castToClassHash(CDemonActor *actor_ptr, std::uint32_t class_name_hash) {
    return isOfClassHash(actor_ptr, class_name_hash) ? actor_ptr : nullptr;
}

// Whole turns are counted from the scaled angle stored as a double, and taken off at the x87's
// precision. A NaN goes the way of an angle below -pi and stays NaN.
// nocedit 0x0040cd70
float normalizeAngleToPi(float angle_radians) {
    using common::CExtendedFloat;
    const double angle = angle_radians;
    if (!(angle >= -kHalfTurn)) {
        const double turns = std::floor(
            ((CExtendedFloat(angle) + CExtendedFloat(kHalfTurn)) * CExtendedFloat(-kTurnsPerRadian))
                .toDouble());
        return (((CExtendedFloat(turns) + CExtendedFloat(1.0)) * CExtendedFloat(kTurn)) +
                CExtendedFloat(angle))
            .toFloat();
    }
    if (angle > kHalfTurn) {
        const double turns = std::floor(
            ((CExtendedFloat(angle) + CExtendedFloat(-kHalfTurn)) * CExtendedFloat(kTurnsPerRadian))
                .toDouble());
        return (((CExtendedFloat(turns) + CExtendedFloat(1.0)) * CExtendedFloat(-kTurn)) +
                CExtendedFloat(angle))
            .toFloat();
    }
    return angle_radians;
}

// The byte into the top of the state, then each of its bits shifted out, the polynomial taken
// away when a set bit leaves: CRC-32 without the reflection or the final inversion.
// nocedit 0x0040ce30
// bw1 0x0040ce20
// bw2 0x0040d180
// bw3 0x0040d060
void crc32ProcessByte(std::uint32_t *crc_state, std::uint8_t input_byte) {
    constexpr std::uint32_t kPolynomial = 0x04c11db7U;
    constexpr std::uint32_t kTopBit = 0x80000000U;
    constexpr int kByteBits = 8;
    constexpr int kTopByteShift = 24;
    std::uint32_t state = *crc_state ^ (static_cast<std::uint32_t>(input_byte) << kTopByteShift);
    for (int bit = 0; bit < kByteBits; ++bit) {
        state = (state & kTopBit) != 0 ? (state << 1U) ^ kPolynomial : state << 1U;
    }
    *crc_state = state;
}

} // namespace nocturne::core
