#include "core/actor/notported.h"
#include "core/charactr/character.h"

#include <cstdint>
#include <string_view>

// The virtual functions every character class reaches before their own steps port them. Each
// quits, naming itself, until its port replaces it here.

namespace nocturne::core {
namespace {

[[noreturn]] void notPorted(std::string_view function) {
    quitNotPorted("CCharacter", function);
}

} // namespace

void CCharacter::drop(CDemonActor * /*carrier*/, common::CVector3f * /*drop_position*/) {
    notPorted("drop");
}

void CCharacter::calculateChecksum(std::uint32_t * /*out_crc*/) {
    notPorted("calculateChecksum");
}

} // namespace nocturne::core
