#include "core/actor/notported.h"
#include "core/battery/battery.h"

#include <string_view>

// The CBattery virtual functions not ported yet. Each quits, naming itself, until its port
// replaces it here.

namespace nocturne::core {
namespace {

[[noreturn]] void notPorted(std::string_view function) {
    quitNotPorted("CBattery", function);
}

} // namespace

void CBattery::setup() {
    notPorted("setup");
}

void CBattery::process(float /*delta_time*/) {
    notPorted("process");
}

int CBattery::renderOpaque(const SActorRenderOwners & /*owners*/) {
    notPorted("renderOpaque");
}

CBoundingBox3D *CBattery::getBoundingBox(CBoundingBox3D * /*out_box*/) {
    notPorted("getBoundingBox");
}

ECollisionType CBattery::getCollisionType(SCollisionInfo * /*collision_info*/) {
    notPorted("getCollisionType");
}

int CBattery::canPickup(CDemonActor * /*picker*/) {
    notPorted("canPickup");
}

void CBattery::pickup(CDemonActor * /*carrier*/) {
    notPorted("pickup");
}

void CBattery::onDropped(common::CVector3f * /*drop_position*/) {
    notPorted("onDropped");
}

CDemonActor *CBattery::getCarrier() {
    notPorted("getCarrier");
}

} // namespace nocturne::core
