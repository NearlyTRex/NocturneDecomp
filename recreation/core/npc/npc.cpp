#include "core/npc/npc.h"

#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "common/text/ascii.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/deathstate.h"
#include "core/charactr/walkstate.h"
#include "core/gore/bloodtype.h"
#include "core/gore/goreeffects.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <memory>
#include <string_view>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 4;
// Before this version only CDemonActor's fields and the hit points were saved.
constexpr int kCharacterVersion = 2;
constexpr int kModelVersion = 3;
constexpr int kShootableVersion = 4;
constexpr int kBloodPoolVersion = 5;
// What it is unless its mission says otherwise.
constexpr std::string_view kPriestModel = "priest.dfm";
constexpr int kRootBone = 0;
// As tall as its model.
constexpr CCharacter::SCollisionCylinder kNpcCylinder{
    .radius = 0.9F, .bottom = 1.6F, .top = CCharacter::kNoCylinderTop};
constexpr float kNpcGroundProbeRadius = 0.6F;
// How fast its fall quickens, in units a second each second.
constexpr float kGravity = 32.0F;
// It turns half a turn a second on a walk.
constexpr auto kPi = static_cast<float>(3.1415926535000001);
constexpr float kHalfTurnPerPi = 0.5F;

} // namespace

// nocedit 0x00544770
constinit const CDemonActorType CNPC::kType =
    makeActorType("CNPC", &CCharacter::kType, &CNPC::create, kVersion);

// deferred: catching fire from a gun's flame, with CCharacter::process
// nocedit 0x005447e0
CNPC::CNPC(CActor &classes)
    : CCharacter(classes), classes_(classes), path_map_(classes.getPathMaps()) {
    getModel().init(kPriestModel);
    setCollisionCylinder(kNpcCylinder);
    setGroundProbeRadius(kNpcGroundProbeRadius);
}

// A priest bleeds nothing.
// nocedit 0x00544870
// nocturne 0x004ee9e0
// bw1 0x00531720
// bw2 0x00510510
// bw3 0x00509020
void CNPC::setup() {
    CCharacter::setup();
    if (common::equalsIgnoringAsciiCase(getModel().getModelName(), kPriestModel)) {
        setBloodType(EBloodType::kNone);
    }
}

// nocedit 0x004f4700
// bw1 0x004ed400
// bw2 0x004d11c0
// bw3 0x00509af0
CNPC::~CNPC() = default;

// nocedit 0x00544e30
// nocturne 0x004eefa0
// bw1 0x00531ea0
// bw2 0x00510c90
// bw3 0x00509ae0
CPathMap *CNPC::getPathMap() {
    return &path_map_;
}

// nocedit 0x005447d0
const CDemonActorType &CNPC::getActorType() const {
    return kType;
}

// The motion's move is dropped: the walk moves it.
void CNPC::walkAsScripted() {
    CDeformableModelInstance &model = getModel();
    const EWalkState state = getWalkState();
    const int run = model.getMotionList()->findStateIndex("RUN", false);
    if (state == EWalkState::kRunning && run >= 0) {
        model.setDesiredState(run, true);
    } else if (state == EWalkState::kWalking || state == EWalkState::kRunning) {
        model.setDesiredStateByName("WALK", true);
    } else {
        model.setDesiredStateByName("STAND", true);
        if (state == EWalkState::kNoPath) {
            noteLostWalk();
        }
    }
    model.setAccumulatedRootMotion({});
}

// nocedit 0x005447a0
// bw1 0x00531640
// bw2 0x00510430
// bw3 0x00508f10
std::unique_ptr<CDemonActor> CNPC::create(CActor &classes) {
    return std::make_unique<CNPC>(classes);
}

// Near a hero, on a platform or with somewhere to walk: its breath, its motion played on with each
// signal it gives; on a walk it walks at the motion's step and half a turn a second, standing,
// walking or running as it goes and standing with no way, noting it on the console. Then moved by
// that and by its fall, and posed.
// A dead one off a platform leaves one pool under its root bone, red whatever it bleeds.
// deferred: BW1's NPC speed, playing its motion and turning that much faster, with the speed
//   BW1's CNPC::archive reads
// nocedit 0x005448b0
// nocturne 0x004eea20
// bw1 0x005317c0
// bw2 0x005105b0
// bw3 0x00509120
void CNPC::process(float delta_time) {
    if (!processCharacter(delta_time)) {
        return;
    }
    processSmoking(delta_time);
    CDeformableModelInstance &model = getModel();
    model.setAccumulatedRootMotion({});
    float remaining = delta_time;
    while (0.0F < remaining) {
        static_cast<void>(processMotion(model.advance(remaining)));
    }
    if (getDeathState() > EDeathState::DEATH_STATE_DYING &&
        getLifecycleState() == EActorLifecycleState::kCreated && !left_blood_pool_ &&
        getStandingPlatform() == nullptr) {
        common::CVector3f root;
        model.getBoneModelPosition(&root, kRootBone);
        common::CVector3f at;
        localToWorldPoint(&at, &root);
        classes_.getGoreEffects().createBloodPool(at, EBloodType::kRed);
        left_blood_pool_ = true;
    }
    setWalkSteps(model.getAccumulatedRootMotion().z,
                 (common::CExtendedFloat(delta_time) * common::CExtendedFloat(kPi) *
                  common::CExtendedFloat(kHalfTurnPerPi))
                     .toFloat());
    if (processWalking(delta_time) != 0) {
        walkAsScripted();
    }
    const common::CVector3f &velocity = getVelocity();
    const common::CVector3f &delta = getPositionDelta();
    const common::CVector3f &root_motion = model.getAccumulatedRootMotion();
    const float fall = velocity.y - (delta_time * kGravity);
    const common::CVector3f move{.x = (velocity.x * delta_time) + delta.x + root_motion.x,
                                 .y = (fall * delta_time) + delta.y + root_motion.y,
                                 .z = (velocity.z * delta_time) + delta.z + root_motion.z};
    setPositionDelta({});
    model.setAccumulatedRootMotion({});
    moveAndCollide(move);
    preProcess();
    model.updateAnimation();
    applyGestureLookAt(delta_time);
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
