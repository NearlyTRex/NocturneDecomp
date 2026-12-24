#include "core/actor/notported.h"
#include "core/stranger/stranger.h"

#include <string_view>

// The CStranger functions not ported yet. Each quits, naming itself, until its port replaces it
// here.

namespace nocturne::core {
namespace {

[[noreturn]] void notPorted(std::string_view function) {
    quitNotPorted("CStranger", function);
}

} // namespace

void CStranger::drop(CDemonActor * /*carrier*/, common::CVector3f * /*drop_position*/) {
    notPorted("drop");
}

int CStranger::getGrabbed(CDemonActor * /*grabber*/, int /*grab_type*/) {
    notPorted("getGrabbed");
}

common::CMatrix3x4f *CStranger::getCarryObjToBodyXForm(int /*hand_index*/,
                                                       common::CMatrix3x4f * /*out_matrix*/) {
    notPorted("getCarryObjToBodyXForm");
}

} // namespace nocturne::core
