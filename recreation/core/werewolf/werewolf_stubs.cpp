#include "core/actor/notported.h"
#include "core/werewolf/werewolf.h"

#include <string_view>

// The CWerewolf virtual functions not ported yet. Each quits, naming itself, until its port
// replaces it here.

namespace nocturne::core {
namespace {

[[noreturn]] void notPorted(std::string_view function) {
    quitNotPorted("CWerewolf", function);
}

} // namespace

int CWerewolf::getTargetPoints(common::CVector3f * /*out_points_array*/) {
    notPorted("getTargetPoints");
}

} // namespace nocturne::core
