#include "core/actor/notported.h"
#include "core/hero/hero.h"

#include <string_view>

// The CHero functions not ported yet. Each quits, naming itself, until its port replaces it
// here.

namespace nocturne::core {
namespace {

[[noreturn]] void notPorted(std::string_view function) {
    quitNotPorted("CHero", function);
}

} // namespace

int CHero::isInMotion() {
    notPorted("isInMotion");
}

} // namespace nocturne::core
