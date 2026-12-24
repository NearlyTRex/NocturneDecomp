#include "core/actor/notported.h"
#include "core/charactr/character.h"

#include <cstdint>
#include <string_view>

// The virtual functions every character class reaches before their own steps port them. Each
// quits, naming itself, until its port replaces it here.

namespace nocturne::core {
namespace {

[[noreturn]] void notPorted(std::string_view function) {
    quitNotPorted("CCharacter", function);
}

} // namespace

void CCharacter::drop(CDemonActor * /*carrier*/, common::CVector3f * /*drop_position*/) {
    notPorted("drop");
}

void CCharacter::calculateChecksum(std::uint32_t * /*out_crc*/) {
    notPorted("calculateChecksum");
}

int CCharacter::isGrabbable(CDemonActor * /*grabber*/) {
    notPorted("isGrabbable");
}

int CCharacter::canBeGrabbed(CDemonActor * /*grabber*/, int /*grab_type*/) {
    notPorted("canBeGrabbed");
}

int CCharacter::getGrabbed(CDemonActor * /*grabber*/, int /*grab_type*/) {
    notPorted("getGrabbed");
}

int CCharacter::testDamageLine(common::CVector3f * /*start*/, common::CVector3f * /*end*/,
                               SDamageInfo * /*damage_info*/, common::CVector3f * /*out_hit*/) {
    notPorted("testDamageLine");
}

int CCharacter::attractActorToward(CDemonActor * /*actor*/,
                                   common::CVector3f * /*target_local_point*/) {
    notPorted("attractActorToward");
}

int CCharacter::canBeAttracted(common::CVector3f * /*out_attract_position*/) {
    notPorted("canBeAttracted");
}

int CCharacter::getPartDominantBone(int /*part_index*/) {
    notPorted("getPartDominantBone");
}

common::CMatrix3x4f *CCharacter::getCarryObjToBodyXForm(int /*hand_index*/,
                                                        common::CMatrix3x4f * /*out_matrix*/) {
    notPorted("getCarryObjToBodyXForm");
}

} // namespace nocturne::core
