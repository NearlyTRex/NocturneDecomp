#include "core/actor/notported.h"
#include "core/enemy/enemy.h"

#include <string_view>

// The CEnemy virtual functions not ported yet. Each quits, naming itself, until its port replaces
// it here.

namespace nocturne::core {
namespace {

[[noreturn]] void notPorted(std::string_view function) {
    quitNotPorted("CEnemy", function);
}

} // namespace

int CEnemy::getTargetPoints(common::CVector3f * /*out_points_array*/) {
    notPorted("getTargetPoints");
}

common::CVector3f *CEnemy::getTargetPoint(common::CVector3f * /*out_point*/) {
    notPorted("getTargetPoint");
}

void CEnemy::updateVictim(float /*delta_time*/) {
    notPorted("updateVictim");
}

} // namespace nocturne::core
