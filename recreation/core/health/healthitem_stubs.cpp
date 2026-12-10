#include "core/actor/notported.h"
#include "core/health/healthitem.h"

#include <string_view>

// The CHealthItem functions not ported yet. Each quits, naming itself, until its port replaces it
// here.

namespace nocturne::core {
namespace {

[[noreturn]] void notPorted(std::string_view function) {
    quitNotPorted("CHealthItem", function);
}

} // namespace

void CHealthItem::onPickup(CDemonActor * /*owner*/) {
    notPorted("onPickup");
}

} // namespace nocturne::core
