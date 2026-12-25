#include "core/werewolf/werewolf.h"

#include "common/math/matrix3x4f.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/demonactortype.h"
#include "core/actor/notported.h"
#include "core/charactr/deathstate.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/pose.h"
#include "core/skeleton/skeleton.h"
#include "core/xform/xform.h"
#include "engine/3d/3d.h"
#include "engine/drender/demonrenderer.h"
#include "engine/special/special.h"
#include "platform/mrglheaderprimitive.h"
#include "platform/rendervertex.h"

#include <array>
#include <cstddef>
#include <memory>
#include <span>
#include <string_view>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 6;
// The versions that first held each field after the motion.
constexpr int kEyesVersion = 2;
// From this version the guard distance is CEnemy's alone to save.
constexpr int kEnemyGuardVersion = 3;
constexpr int kChainVersion = 4;
constexpr int kTypeVersion = 5;
constexpr int kPhaseVersion = 6;
// Seconds before a werewolf first may howl.
constexpr float kSoonestHowl = 10.0F;
constexpr float kLatestHowl = 30.0F;
constexpr float kWerewolfRadius = 2.0F;
constexpr float kTrainWerewolfRadius = 1.5F;
// The share of each turn of their phase the eyes glow through.
constexpr float kEyesGlowUntil = 0.8F;
// Each eye, on the head.
constexpr common::CVector3f kLeftEye{.x = -0.28F, .y = 0.42F, .z = 0.6F};
constexpr common::CVector3f kRightEye{.x = 0.35F, .y = 0.42F, .z = 0.6F};
// A glow's corners about its eye, and where each is on the glow's texture, eight texels in from
// its edges, in 16.16.
struct SGlowCorner {
    float x = 0.0F;
    float y = 0.0F;
    int u = 0;
    int v = 0;
};
constexpr float kGlowReach = 0.2F;
constexpr int kNearTexel = 8 << 16;
constexpr int kFarTexel = 248 << 16;
constexpr std::array<SGlowCorner, 4> kGlowCorners{{
    {.x = kGlowReach, .y = kGlowReach, .u = kNearTexel, .v = kFarTexel},
    {.x = -kGlowReach, .y = kGlowReach, .u = kFarTexel, .v = kFarTexel},
    {.x = -kGlowReach, .y = -kGlowReach, .u = kFarTexel, .v = kNearTexel},
    {.x = kGlowReach, .y = -kGlowReach, .u = kNearTexel, .v = kNearTexel},
}};
constexpr int kGlowRed = 0xffff;
// A quarter opaque.
constexpr int kGlowAlpha = 0x4000;
// The werewolf's motion states for falling dead and lying dead; any before them is alive.
constexpr int kDyingState = 12;
constexpr int kDeadState = 13;
constexpr int kEatingState = 19;

} // namespace

// A werewolf with no hero near, standing on nothing, waits.
// deferred: stopping its eating sound while it waits, its phase, motion's signals, chase,
//   pounces, bites, howls and blood pool, with CCharacter::processMotion and
//   CCharacter::processWalking: its victim (updateVictim), its bite's reach (testAttackRadius),
//   its patrol (updatePatrol), blood (CGore::spawnBloodBurst, createBloodPool), its body deleted
//   (CDemonMission::markActorToDelete), its howl (playHowl) and its chain (processChainConstraint);
//   it quits until then
// deferred: chasing the hero netplay gives it rather than the local one (the decomp's
//   nocturne_net_sim_target_for, NOCTURNE_AUTHENTIC_NETPLAY), with netplay's sim targets
// nocedit 0x005efde0
// nocturne 0x00555c60
// bw1 0x005af4a0
// bw2 0x0058b950
// bw3 0x0057d720
void CWerewolf::process(float delta_time) {
    if (!processCharacter(delta_time)) {
        return;
    }
    quitNotPorted("CWerewolf", "process");
}

// Eating, it isn't sent anywhere, nor stopped.
// nocedit 0x005f11a0
// nocturne 0x00557020
// bw1 0x005b0b70
// bw2 0x0058d020
// bw3 0x0057edf0
void CWerewolf::setWalkTarget(CDemonActor *target, float min_distance, float max_distance) {
    if (getModel().getCurrentMotion().state_index != kEatingState) {
        CCharacter::setWalkTarget(target, min_distance, max_distance);
    }
}

// From its motion's state, by number rather than a character's by name; destroyed, it is dead.
// A state past the dead one is alive.
// nocedit 0x005f1db0
// nocturne 0x00557c30
// bw1 0x005b17a0
// bw2 0x0058dc50
// bw3 0x0057fa20
EDeathState CWerewolf::getDeathState() {
    if (getLifecycleState() == EActorLifecycleState::kDestroyed) {
        return EDeathState::DEATH_STATE_DEAD;
    }
    switch (getModel().getCurrentMotion().state_index) {
    case kDyingState:
        return EDeathState::DEATH_STATE_DYING;
    case kDeadState:
        return EDeathState::DEATH_STATE_DEAD;
    default:
        return EDeathState::DEATH_STATE_ALIVE;
    }
}

// nocedit 0x005efb70
constinit const CDemonActorType CWerewolf::kType =
    makeActorType("CWerewolf", &CEnemy::kType, &CWerewolf::create, kVersion);

// It looks for its ground as widely as any character.
// deferred: chasing the hero netplay gives it rather than the local one (the decomp's
//   nocturne_net_sim_target_for), with CWerewolf::process
// nocedit 0x005efc10
// bw2 0x0058b780
CWerewolf::CWerewolf(CActor &classes) : CEnemy(classes), classes_(classes) {
    getModel().init("wolfbrn.dfm");
    setCollisionRadius(kWerewolfRadius);
    setDetectionRange(kEnemyDetectionRange);
}

// nocedit 0x005f2220
// bw1 0x005b1a40
// bw2 0x0058def0
// bw3 0x0057fcc0
CWerewolf::~CWerewolf() = default;

// Each bone is fatal when the skeleton hasn't it. Lit eyes are drawn as transparent. A train's
// werewolf is narrower.
// nocedit 0x005efcc0
void CWerewolf::setup() {
    CDeformableModelInstance &model = getModel();
    model.preCache();
    const CSkeleton &skeleton = *model.getSkeletonPtr();
    const auto bone = [&skeleton](std::string_view name) { return skeleton.findBone(name, true); };
    bones_.spine3 = bone("Bip01 Spine3");
    bones_.left_finger = bone("Bip01 L Finger1");
    bones_.right_finger = bone("Bip01 R Finger1");
    bones_.jaw = bone("Bip01jaw2");
    bones_.head = bone("Bip01 Head");
    CEnemy::setup();
    setTransparent(eyes_lit_);
    eye_glow_phase_ = classes_.getRandomFloatFromRange(0.0F, 1.0F);
    if (werewolf_type_ == EWerewolfType::kTrain) {
        setCollisionRadius(kTrainWerewolfRadius);
    }
    howl_sound_ = 0;
    howl_cooldown_ = classes_.getRandomFloatFromRange(kSoonestHowl, kLatestHowl);
}

// nocedit 0x005efc00
const CDemonActorType &CWerewolf::getActorType() const {
    return kType;
}

// nocedit 0x005efbd0
// bw1 0x005af2a0
// bw2 0x0058b750
// bw3 0x0057d520
std::unique_ptr<CDemonActor> CWerewolf::create(CActor &classes) {
    return std::make_unique<CWerewolf>(classes);
}

// The speed is saved again after CEnemy's.
// nocedit 0x005f1980
// bw1 0x005b1330
// bw2 0x0058d7e0
// bw3 0x0057f5b0
void CWerewolf::archive(CActorArchive &actor_archive) {
    CEnemy::archive(actor_archive);
    archiveSpeed(actor_archive);
    actor_archive.archiveDeformableModelInstance(getModel(), "modelName");
    const int version = actor_archive.getSavedVersion(kType);
    if (version < kEnemyGuardVersion) {
        archiveGuardDistance(actor_archive);
    }
    actor_archive.archiveMotionState(getModel(), "motion state");
    if (version >= kEyesVersion) {
        actor_archive.archiveFlag(eyes_lit_, "lightUpEyes");
    }
    if (version >= kChainVersion) {
        actor_archive.archiveActor(chain_anchor_, "chainAnchor");
        actor_archive.archiveFloat(chain_length_, "chainLength");
    }
    if (version >= kTypeVersion) {
        actor_archive.archiveEnum(werewolf_type_, "type");
    }
    if (version >= kPhaseVersion) {
        actor_archive.archiveInteger(phase_, "phase");
        actor_archive.archiveFloat(phase_timer_, "phaseTimer");
        actor_archive.archiveActor(first_alpha_, "alpha1");
        actor_archive.archiveActor(second_alpha_, "alpha2");
    }
}

EWerewolfType CWerewolf::getWerewolfType() const {
    return werewolf_type_;
}

bool CWerewolf::areEyesLit() const {
    return eyes_lit_;
}

CDemonActor *CWerewolf::getChainAnchor() const {
    return chain_anchor_;
}

float CWerewolf::getChainLength() const {
    return chain_length_;
}

int CWerewolf::getPhase() const {
    return phase_;
}

float CWerewolf::getPhaseTimer() const {
    return phase_timer_;
}

CDemonActor *CWerewolf::getFirstAlpha() const {
    return first_alpha_;
}

CDemonActor *CWerewolf::getSecondAlpha() const {
    return second_alpha_;
}

const SWerewolfBones &CWerewolf::getBones() const {
    return bones_;
}

float CWerewolf::getEyeGlowPhase() const {
    return eye_glow_phase_;
}

float CWerewolf::getHowlCooldown() const {
    return howl_cooldown_;
}

// Drawn by the opaque pass and not yet a pool of blood, its eyes glow through the first 0.8 of
// each turn of their phase, at its head as the opaque pass posed it.
// deferred: the phase taken back by one once past 1, here before the glow, with
//   CWerewolf::process, which alone takes it past
// nocedit 0x005f1820
// bw1 0x005b11c0
// bw2 0x0058d670
// bw3 0x0057f440
int CWerewolf::renderTransparent(const SActorRenderOwners &owners) {
    if (!wasRenderedOpaque() || hasLeftBloodPool()) {
        return 0;
    }
    if (eye_glow_phase_ <= kEyesGlowUntil) {
        engine::CDemonRenderer &renderer = owners.renderer;
        setupRenderState(renderer);
        const common::CMatrix3x4f &head =
            getModel().getPose().bone_model_matrices.at(static_cast<std::size_t>(bones_.head));
        const common::CVector3f head_turn = matrixToEulerAngles(head);
        const common::CVector3f head_place = getTranslation(head);
        renderer.applyScaledTransform({}, &head_place);
        renderer.applyScaledTransform(head_turn, nullptr);
        renderEyeGlow(owners, kLeftEye);
        renderEyeGlow(owners, kRightEye);
        renderer.matrixPop();
        renderer.matrixPop();
        restoreRenderState(renderer);
    }
    return CCharacter::renderTransparent(owners);
}

// A red glow 0.4 across, a quarter opaque, at the eye on its head, as large as the werewolf,
// added to the screen.
// nocedit 0x005f1230
// bw1 0x005b0c00
// bw2 0x0058d0b0
// bw3 0x0057ee80
void CWerewolf::renderEyeGlow(const SActorRenderOwners &owners, const common::CVector3f &eye) {
    engine::CDemonRenderer &renderer = owners.renderer;
    const std::span<platform::SRenderVertex> buffer = renderer.getVertexBuffer();
    const float scale = getSizeScale();
    for (std::size_t i = 0; i < kGlowCorners.size(); ++i) {
        const SGlowCorner &corner = kGlowCorners.at(i);
        const common::CVector3f point{
            .x = (eye.x + corner.x) * scale, .y = (eye.y + corner.y) * scale, .z = eye.z * scale};
        platform::SRenderVertex &vertex = buffer[i];
        owners.special.transformAndProjectPoint(vertex.projected_vertex, point.toFixed8());
        vertex.r = kGlowRed;
        vertex.g = 0;
        vertex.b = 0;
        vertex.a = kGlowAlpha;
        vertex.u = corner.u;
        vertex.v = corner.v;
    }
    renderer.captureTexture(eye_glow_texture_);
    renderer.setBlendMode(engine::C3d::kAdditiveBlend);
    renderer.renderVertexAlphaDirect({.surface_normal = {}, .vertex_indices = {0, 1, 2, 3}});
    renderer.setBlendMode(engine::C3d::kMixedBlend);
}

} // namespace nocturne::core
