#include "core/actor/notported.h"
#include "core/backgnd/backgroundactor.h"

#include <string_view>

// The CBackgroundActor functions not ported yet. Each quits, naming itself, until its port
// replaces it here.

namespace nocturne::core {
namespace {

[[noreturn]] void notPorted(std::string_view function) {
    quitNotPorted("CBackgroundActor", function);
}

} // namespace

int CBackgroundActor::renderOpaque(const SActorRenderOwners & /*owners*/) {
    notPorted("renderOpaque");
}

ECollisionType CBackgroundActor::getCollisionType(SCollisionInfo * /*collision_info*/) {
    notPorted("getCollisionType");
}

} // namespace nocturne::core
