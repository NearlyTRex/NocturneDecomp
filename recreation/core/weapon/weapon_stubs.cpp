#include "core/actor/notported.h"
#include "core/weapon/weapon.h"

#include <string_view>

// The virtual functions every weapon class reaches before their own steps port them. Each quits,
// naming itself, until its port replaces it here.

namespace nocturne::core {
namespace {

[[noreturn]] void notPorted(std::string_view function) {
    quitNotPorted("CWeapon", function);
}

} // namespace

void CWeapon::renderAimBeam() {
    notPorted("renderAimBeam");
}

} // namespace nocturne::core
