#include "core/actor/notported.h"
#include "core/gabriela/gabriella.h"

#include <string_view>

// The CGabriella functions not ported yet. Each quits, naming itself, until its port replaces it
// here.

namespace nocturne::core {
namespace {

[[noreturn]] void notPorted(std::string_view function) {
    quitNotPorted("CGabriella", function);
}

} // namespace

void CGabriella::process(float /*delta_time*/) {
    notPorted("process");
}

int CGabriella::renderOpaque(const SActorRenderOwners & /*owners*/) {
    notPorted("renderOpaque");
}

int CGabriella::renderTransparent(const SActorRenderOwners & /*owners*/) {
    notPorted("renderTransparent");
}

void CGabriella::processDamage(SDamageInfo * /*damage_info*/) {
    notPorted("processDamage");
}

common::CMatrix3x4f *CGabriella::getCarryObjToBodyXForm(int /*hand_index*/,
                                                        common::CMatrix3x4f * /*out_matrix*/) {
    notPorted("getCarryObjToBodyXForm");
}

void CGabriella::drawWeapon(int /*drawn*/) {
    notPorted("drawWeapon");
}

int CGabriella::isWeaponDrawn() {
    notPorted("isWeaponDrawn");
}

} // namespace nocturne::core
