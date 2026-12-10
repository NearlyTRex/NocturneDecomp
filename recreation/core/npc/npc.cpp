#include "core/npc/npc.h"

#include "core/actor/actorarchive.h"
#include "core/actor/demonactortype.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <memory>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 4;
// Before this version only CDemonActor's fields and the hit points were saved.
constexpr int kCharacterVersion = 2;
constexpr int kModelVersion = 3;
constexpr int kShootableVersion = 4;
constexpr int kBloodPoolVersion = 5;
// As tall as its model.
constexpr CCharacter::SCollisionCylinder kNpcCylinder{
    .radius = 0.9F, .bottom = 1.6F, .top = CCharacter::kNoCylinderTop};
constexpr float kNpcGroundProbeRadius = 0.6F;

} // namespace

// nocedit 0x00544770
constinit const CDemonActorType CNPC::kType =
    makeActorType("CNPC", &CCharacter::kType, &CNPC::create, kVersion);

// deferred: the path map and catching fire from a gun's flame, with CCharacter::process
// nocedit 0x005447e0
CNPC::CNPC(CActor &classes) : CCharacter(classes) {
    getModel().init("priest.dfm");
    setCollisionCylinder(kNpcCylinder);
    setGroundProbeRadius(kNpcGroundProbeRadius);
}

// deferred: a priest, priest.dfm in any case, bleeding nothing, with CCharacter::processDamage
//   and the gore it spawns
// nocedit 0x00544870
void CNPC::setup() {
    CCharacter::setup();
}

// nocedit 0x004f4700
// bw1 0x004ed400
// bw2 0x004d11c0
// bw3 0x00509af0
CNPC::~CNPC() = default;

// nocedit 0x005447d0
const CDemonActorType &CNPC::getActorType() const {
    return kType;
}

// nocedit 0x005447a0
// bw1 0x00531640
// bw2 0x00510430
// bw3 0x00508f10
std::unique_ptr<CDemonActor> CNPC::create(CActor &classes) {
    return std::make_unique<CNPC>(classes);
}

// A body left lying where it fell is drawn into the camera's backdrop.
// nocedit 0x00544b70
void CNPC::renderBackground(int layer_flag, const SActorRenderOwners &owners) {
    if (!left_blood_pool_) {
        return;
    }
    if (layer_flag != 0) {
        setRenderActive(true);
    }
    CCharacter::renderBackground(layer_flag, owners);
}

// nocedit 0x00544ba0
void CNPC::archive(CActorArchive &actor_archive) {
    const int version = actor_archive.getSavedVersion(kType);
    if (version < kCharacterVersion) {
        archiveDemonActorFields(actor_archive);
        archiveHitPoints(actor_archive);
        return;
    }
    CCharacter::archive(actor_archive);
    if (version >= kModelVersion) {
        actor_archive.archiveDeformableModelInstance(getModel(), "modelName");
        actor_archive.archiveMotionState(getModel(), "motion state");
    }
    if (version >= kShootableVersion) {
        actor_archive.archiveFlag(shootable_, "shootMe");
    }
    if (version >= kBloodPoolVersion) {
        actor_archive.archiveFlag(left_blood_pool_, "poolMe");
    }
}

// nocedit 0x00544e10
int CNPC::isInvulnerable() {
    return shootable_ ? 0 : 1;
}

bool CNPC::isShootable() const {
    return shootable_;
}

bool CNPC::hasLeftBloodPool() const {
    return left_blood_pool_;
}

} // namespace nocturne::core
