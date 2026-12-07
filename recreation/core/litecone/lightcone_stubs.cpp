#include "core/actor/notported.h"
#include "core/litecone/lightcone.h"

#include <string_view>

// The CLightCone functions not ported yet. Each quits, naming itself, until its port replaces it
// here.

namespace nocturne::core {
namespace {

[[noreturn]] void notPorted(std::string_view function) {
    quitNotPorted("CLightCone", function);
}

} // namespace

ECollisionType CLightCone::getCollisionType(SCollisionInfo * /*collision_info*/) {
    notPorted("getCollisionType");
}

} // namespace nocturne::core
