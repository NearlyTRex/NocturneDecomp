#include "core/ghoul/ghoul.h"

#include "common/math/extendedfloat.h"
#include "common/math/fixed.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/demonactortype.h"
#include "core/actor/notported.h"
#include "core/enemy/bipedbones.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"

#include <array>
#include <cstddef>
#include <memory>
#include <span>
#include <string_view>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;

// Of the class's fields, as save files write them.
constexpr int kVersion = 7;
// From this version the speed is CEnemy's alone to save.
constexpr int kEnemySpeedVersion = 4;
// From this version to the next the guard distance was saved again.
constexpr int kGuardVersion = 2;
constexpr int kEnemyGuardVersion = 7;
constexpr int kLivesVersion = 3;
constexpr int kMotionVersion = 5;
constexpr int kPartStatusVersion = 6;
constexpr double kFixedOne = 65536.0;
constexpr float kSoonestBurp = 20.0F;
constexpr float kLatestBurp = 35.0F;
constexpr float kSoonestSpasm = 4.0F;
constexpr float kLatestSpasm = 10.0F;
constexpr int kFewestLives = 1;
constexpr int kMostLives = 3;
constexpr float kGhoulRadius = 1.5F;
constexpr float kGhoulGroundProbeRadius = 0.75F;

// Of its parts, as getParts gives them.
constexpr std::size_t kRightUpperArmPart = 0;
constexpr std::size_t kLeftUpperArmPart = 2;
constexpr std::size_t kUpperTorsoPart = 9;
constexpr std::size_t kHeadPart = 10;

// A place a hero may aim at while its part shows; an arm's is drawn toward the spine.
struct STargetLimb {
    std::size_t part = 0;
    int SBipedBones::*bone = nullptr;
    bool toward_spine = false;
};

// The arms' parts each aim at the bone of the other side's name.
constexpr std::array<STargetLimb, 4> kTargetLimbs = {{
    {.part = kRightUpperArmPart, .bone = &SBipedBones::left_upper_arm, .toward_spine = true},
    {.part = kLeftUpperArmPart, .bone = &SBipedBones::right_upper_arm, .toward_spine = true},
    {.part = kHeadPart, .bone = &SBipedBones::head, .toward_spine = false},
    {.part = kUpperTorsoPart, .bone = &SBipedBones::spine2, .toward_spine = false},
}};
constexpr std::size_t kMostTargetPoints = kTargetLimbs.size() + 1;
// An arm's point is drawn halfway across to the spine, and three tenths of the way down.
constexpr double kArmAcross = 0.5;
constexpr double kArmHeight = 0.7;
constexpr double kSpineHeight = 0.3;

// Seconds as 16.16, chopped as the original's round and FISTP leave them.
int drawFixedSeconds(CActor &classes, float soonest, float latest) {
    return common::truncateToInt(
        static_cast<double>(classes.getRandomFloatFromRange(soonest, latest)) * kFixedOne);
}

} // namespace

// nocedit 0x004e5f90
constinit const CDemonActorType CGhoul::kType =
    makeActorType("CGhoul", &CEnemy::kType, &CGhoul::create, kVersion);

// deferred: the eating state, flinching, the stun, heal and stuck timers, the dark waypoint and
//   going berserk, with CGhoul::process
// deferred: chasing the hero netplay gives it rather than the local one (the decomp's
//   nocturne_net_sim_target_for), with CGhoul::process
// deferred: drawing the part a blow takes off from the simulation's random numbers rather than
//   rand, so netplay agrees on it (the decomp's nocturne_rng_sim), with
//   CGhoul::processDismemberment
// deferred: tracing each blow for netplay debugging (the decomp's nocturne_sim_trace_damage), with
//   CGhoul::processDamage
// nocedit 0x004e6030
CGhoul::CGhoul(CActor &classes)
    : CEnemy(classes), burp_timer_(drawFixedSeconds(classes, kSoonestBurp, kLatestBurp)),
      spasm_timer_(drawFixedSeconds(classes, kSoonestSpasm, kLatestSpasm)),
      lives_left_(classes.getRandomInt(kFewestLives, kMostLives)) {
    getModel().init("guul.dfm");
    setCollisionRadius(kGhoulRadius);
    setGroundProbeRadius(kGhoulGroundProbeRadius);
    setDetectionRange(kEnemyDetectionRange);
}

// nocedit 0x004e8f10
// bw1 0x004e0f20
// bw2 0x004c47a0
// bw3 0x004c9ab0
CGhoul::~CGhoul() = default;

// The original keeps the bones for every ghoul in one global; here each keeps its own.
// deferred: no stun, healing or being stuck, no dark waypoint, not berserk and no sounds
//   playing, with CGhoul::process
// nocedit 0x004e6160
void CGhoul::setup() {
    CDeformableModelInstance &model = getModel();
    model.preCache();
    bones_ = findBipedBones(*model.getSkeletonPtr(), false);
    const CDeformableModel &parts = *model.getModelPtr();
    constexpr std::array<std::string_view, kPartCount> kPartNames = {
        "r high arm01", "r lo arm01", "l high arm01", "l lo arm01",   "r thigh01", "r shin01",
        "l thigh01",    "l shin01",   "lo torso01",   "high torso01", "head01"};
    for (std::size_t i = 0; i < kPartCount; ++i) {
        parts_[i] = parts.findPartByName(kPartNames[i], true);
    }
    CEnemy::setup();
}

const SBipedBones &CGhoul::getBones() const {
    return bones_;
}

std::span<const int> CGhoul::getParts() const {
    return parts_;
}

// Its spine, then whichever of its upper arms, head and upper torso still show, the first looked
// at turning with its place in the set's list, so ghouls side by side are aimed at differently.
// nocedit 0x004e8bc0
// nocturne 0x004ab830
// bw1 0x004e0c50
// bw2 0x004c44d0
// bw3 0x004c97e0
int CGhoul::getTargetPoints(common::CVector3f *out_points_array) {
    const std::span<common::CVector3f, kMostTargetPoints> points(out_points_array,
                                                                 kMostTargetPoints);
    CDeformableModelInstance &model = getModel();
    common::CVector3f spine;
    model.getBoneCachedModelPosition(&spine, bones_.spine);
    points[0] = spine;
    std::size_t count = 1;
    constexpr int kLimbs = static_cast<int>(kTargetLimbs.size());
    for (int i = 0; i < kLimbs; ++i) {
        const STargetLimb &limb =
            kTargetLimbs.at(static_cast<std::size_t>((i + getListIndex()) % kLimbs));
        if (model.getPartVisibility(static_cast<std::size_t>(parts_.at(limb.part))) ==
            EPartVisibility::kHidden) {
            continue;
        }
        common::CVector3f point;
        model.getBoneCachedModelPosition(&point, bones_.*limb.bone);
        if (limb.toward_spine) {
            point.y = ((CExtendedFloat(spine.y) * CExtendedFloat(kSpineHeight)) +
                       (CExtendedFloat(point.y) * CExtendedFloat(kArmHeight)))
                          .toFloat();
            point.x = ((CExtendedFloat(spine.x) * CExtendedFloat(kArmAcross)) +
                       (CExtendedFloat(point.x) * CExtendedFloat(kArmAcross)))
                          .toFloat();
        }
        points[count++] = point;
    }
    return static_cast<int>(count);
}

// nocedit 0x004e6020
const CDemonActorType &CGhoul::getActorType() const {
    return kType;
}

// nocedit 0x004e5ff0
// bw1 0x004ddd30
// bw2 0x004c15b0
// bw3 0x004c68b0
std::unique_ptr<CDemonActor> CGhoul::create(CActor &classes) {
    return std::make_unique<CGhoul>(classes);
}

// From version 6 the lives are saved twice, the later read winning.
// Only a ghoul down for good, with no lives or spasms left, lies in the backdrop.
// nocedit 0x004e8190
void CGhoul::renderBackground(int layer_flag, const SActorRenderOwners &owners) {
    if (spasm_count_ == 0 && lives_left_ < 1) {
        CEnemy::renderBackground(layer_flag, owners);
    }
}

// nocedit 0x004e81c0
// bw1 0x004e0130
// bw2 0x004c39b0
// bw3 0x004c8cc0
void CGhoul::archive(CActorArchive &actor_archive) {
    CEnemy::archive(actor_archive);
    const int version = actor_archive.getSavedVersion(kType);
    if (version < kEnemySpeedVersion) {
        archiveSpeed(actor_archive);
    }
    actor_archive.archiveDeformableModelInstance(getModel(), "modelName");
    if (version >= kGuardVersion && version < kEnemyGuardVersion) {
        archiveGuardDistance(actor_archive);
    }
    if (version >= kLivesVersion) {
        actor_archive.archiveInteger(lives_left_, "livesLeft");
    }
    if (version >= kMotionVersion) {
        actor_archive.archiveMotionState(getModel(), "motion state");
    }
    if (version >= kPartStatusVersion) {
        actor_archive.archivePartStatus(getModel(), "partStatus");
        actor_archive.archiveInteger(spasm_count_, "spasmCount");
        actor_archive.archiveInteger(lives_left_, "livesLeft");
        actor_archive.archiveInteger(arise_timer_, "ariseTimer");
    }
}

int CGhoul::getBurpTimer() const {
    return burp_timer_;
}

int CGhoul::getSpasmTimer() const {
    return spasm_timer_;
}

int CGhoul::getLivesLeft() const {
    return lives_left_;
}

int CGhoul::getSpasmCount() const {
    return spasm_count_;
}

int CGhoul::getAriseTimer() const {
    return arise_timer_;
}

// A ghoul with no hero near, standing on nothing, waits.
// deferred: its motion, footsteps, states, attacks and gore, with CCharacter::moveAndCollide,
//   CCharacter::processMotion and the ghoul's states: its damage decals (processDamageDecals),
//   gore and blood at its bones (spawnGoreAtBone, spawnBloodAtBone, CGore::spawnBloodBurst,
//   createBloodPool), its attack reach (testAttackRadius), its patrol (updatePatrol), a dark
//   waypoint to hide at (findDarkWayPoint), and its motion's markers (frameToMarkerPosition);
//   it quits until then
// deferred: chasing the hero netplay gives it rather than the local one (the decomp's
//   nocturne_net_sim_target_for, NOCTURNE_AUTHENTIC_NETPLAY), with netplay's sim targets
// nocedit 0x004e6600
// nocturne 0x004a9270
// bw1 0x004de330
// bw2 0x004c1bb0
// bw3 0x004c6eb0
void CGhoul::process(float delta_time) {
    if (!processCharacter(delta_time)) {
        return;
    }
    quitNotPorted("CGhoul", "process");
}

} // namespace nocturne::core
