#include "core/colonel/colonel.h"

#include "core/actor/demonactortype.h"

#include <memory>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 1;

} // namespace

// nocedit 0x0043f770
constinit const CDemonActorType CColonel::kType =
    makeActorType("CColonel", &CHero::kType, &CColonel::create, kVersion);

// deferred: the defaults the constructor gives the Colonel's own fields, with the steps that read
//   them
// deferred: a player Colonel's pistol: draw plays "draw" and puts it in his right hand, the arm
//   aims at the nearest enemy in a 30 degree cone with the laser sight, fire shoots and plays
//   "shoot", both layered from Spine2 up so he keeps moving, the reserve topped up after each
//   shot (the decomp's hero_colonel.h), with CColonel::process and renderOpaque
// deferred: a player Colonel killed going to DIE and DEAD, where the original asks for DAMAGE2
//   and DAMAGE3 and he stands back up (the decomp's nocturne_colonel_death_state), with
//   CColonel::processDamage
// deferred: a player Colonel breaking free of a grab dealing every enemy in reach 10 to 15
//   damage and shoving it back (the decomp's nocturne_colonel_push_off and hero_shove.h), with
//   CColonel::process
// nocedit 0x0043f7e0
// bw2 0x00435610
CColonel::CColonel(CActor &classes) : CHero(classes) {
    getModel().init("colonel.dfm");
}

// nocedit 0x00440670
CColonel::~CColonel() = default;

// nocedit 0x0043f7d0
const CDemonActorType &CColonel::getActorType() const {
    return kType;
}

// nocedit 0x00440490
void CColonel::archive(CActorArchive &actor_archive) {
    CHero::archive(actor_archive);
}

// deferred: the enhanced game's drawn pistol, and its laser sight once the arm is on the aim,
//   after a drawn body, with CColonel::process's aim and its CWeapon::renderAimBeam (the decomp's
//   nocturne_colonel_render_gun, NOCTURNE_AUTHENTIC_HERO_ACTIONS)
// nocedit 0x004404a0
int CColonel::renderOpaque(const SActorRenderOwners &owners) {
    return CCharacter::renderOpaque(owners);
}

// nocedit 0x0043f7a0
// bw1 0x00444300
// bw2 0x004355e0
std::unique_ptr<CDemonActor> CColonel::create(CActor &classes) {
    return std::make_unique<CColonel>(classes);
}

} // namespace nocturne::core
