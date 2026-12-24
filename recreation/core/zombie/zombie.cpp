#include "core/zombie/zombie.h"

#include "common/math/matrix3x4f.h"
#include "common/math/vector3f.h"
#include "common/text/ascii.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/demonactortype.h"
#include "core/actor/notported.h"
#include "core/box/boundingbox3d.h"
#include "core/dlight/dlight.h"
#include "core/enemy/bipedbones.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/tentacle/tentacle.h"
#include "core/vecdir/vecdir.h"
#include "core/xform/xform.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 11;
// The versions that first held each field after the model.
constexpr int kMotionVersion = 2;
constexpr int kPartStatusVersion = 3;
constexpr int kRiseVersion = 4;
constexpr int kGraveVersion = 5;
constexpr int kClothVersion = 6;
// From this version a zombie's carried actor is CCharacter's to save.
constexpr int kCharacterCarryVersion = 7;
constexpr int kMinerVersion = 8;
// From this version the cloth list is CCharacter's to save.
constexpr int kCharacterClothVersion = 9;
constexpr int kChaseFastVersion = 10;
// From this version the guard distance is CEnemy's alone to save.
constexpr int kEnemyGuardVersion = 11;
constexpr std::size_t kLeftHand = 0;
constexpr std::size_t kRightHand = 1;
// How far it reaches for things to pick up, as a fraction of the most.
constexpr float kNearestReach = 0.3F;
constexpr float kFarthestReach = 1.0F;
constexpr int kMostPickupSeed = 0xff;
constexpr std::array<std::string_view, 3> kFemaleModels = {"newzchik.dfm", "zombho1.dfm",
                                                           "zombho2.dfm"};
constexpr float kZombieRadius = 1.0F;
constexpr float kZombieGroundProbeRadius = 0.5F;
constexpr float kBelowModelTop = -0.75F;
// The state of a zombie still in its grave, waiting to rise.
constexpr int kInGraveState = 14;
// A miner's lamp, on his head, and the way it shines, along the head's z.
constexpr common::CVector3f kLampOnHead{.x = 0.0F, .y = 0.5F, .z = 0.5F};
constexpr common::CVector3f kAhead{.x = 0.0F, .y = 0.0F, .z = 1.0F};
constexpr float kLampFieldOfView = 56.0F;
constexpr float kLampFalloff = 6.0F;

} // namespace

// nocedit 0x005f8c90
constinit const CDemonActorType CZombie::kType =
    makeActorType("CZombie", &CEnemy::kType, &CZombie::create, kVersion);

// deferred: being a miner when the set's geometry is mine.geo, with CActor::createActorByName
//   given the set
// deferred: what it is picking up and how far it has come, the door it heads for, the
//   rising and burial timers, and the pain cooldown running down, with CZombie::process
// deferred: chasing the hero netplay gives it rather than the local one (the decomp's
//   nocturne_net_sim_target_for), with CZombie::process
// nocedit 0x005f8fe0
// bw1 0x005bab10
// bw2 0x00595a90
CZombie::CZombie(CActor &classes)
    : CEnemy(classes), classes_(classes),
      pickup_range_factor_(classes.getRandomFloatFromRange(kNearestReach, kFarthestReach)),
      pickup_seed_(classes.getRandomInt(0, kMostPickupSeed)) {
    getModel().init("zombie1.dfm");
    setCollisionRadius(kZombieRadius);
    setGroundProbeRadius(kZombieGroundProbeRadius);
    setDetectionRange(kEnemyDetectionRange);
    setPathsToNewTargets(false);
}

// nocedit 0x005fcc50
// bw1 0x005bedf0
// bw2 0x00599d70
// bw3 0x0058d230
CZombie::~CZombie() = default;

// newzomb1.dfm's arms are named the other way about. A miner is drawn as transparent. A zombie
// with a waist collides up to 0.75 below its model's top. The original set that only while its
// cylinder had no top, which setting it again from the same model leaves the same.
// deferred: each hand's bone as where it carries, with getCarryObjToBodyXForm
// deferred: no bleeding out, and no sound of its own playing, with CZombie::process
// nocedit 0x005f9140
// bw1 0x005bac80
void CZombie::setup() {
    CDeformableModelInstance &model = getModel();
    model.preCache();
    bones_ = findBipedBones(*model.getSkeletonPtr(), false);
    const CDeformableModel &parts = *model.getModelPtr();
    const auto part = [&parts](std::string_view name, bool required) {
        return parts.findPartByName(name, required);
    };
    parts_ = {part("larm01", true),   part("l4arm01", true),  part("rarm01", true),
              part("r4arm01", false), part("waist01", false), part("torso01", true),
              part("head01", true)};
    if (parts_[kRightForearm] < 0) {
        parts_[kRightForearm] = kSpareForearmPart;
    }
    model.setPartVisibility(static_cast<std::size_t>(kSpareForearmPart), EPartVisibility::kHidden);
    if (common::equalsIgnoringAsciiCase(model.getModelName(), "newzomb1.dfm")) {
        std::swap(parts_[kLeftArm], parts_[kRightArm]);
        std::swap(parts_[kLeftForearm], parts_[kRightForearm]);
    }
    setCarryPart(kLeftHand, parts_[kLeftForearm]);
    setCarryPart(kRightHand, parts_[kRightForearm]);
    CEnemy::setup();
    female_ = std::ranges::any_of(kFemaleModels, [&model](std::string_view name) {
        return common::equalsIgnoringAsciiCase(model.getModelName(), name);
    });
    setTransparent(miner_zombie_);
    rise_delay_ = classes_.getRandomFloatFromRange(0.0F, 1.0F);
    if (parts_[kWaist] >= 0) {
        setCollisionTop(model.getBoundingBox().max.y + kBelowModelTop);
    }
}

// A zombie with no hero near, standing on nothing, waits.
// deferred: being dragged, its motion's signals, chasing, grabbing, swinging and throwing what it
//   carries, bashing doors, bleeding out and its blood pool, with CCharacter::processMotion,
//   CCharacter::processWalking, CZombie::processPickup and CZombie::resetChaseState: its victim
//   (updateVictim), its damage decals (processDamageDecals), gore and blood at its bones
//   (spawnGoreAtBone, spawnBloodAtBone, CGore::spawnBloodBurst, createBloodPool), picking up what
//   it throws (pickupObjectNow, getPickupHandIndex), its patrol (updatePatrol), its grave rising
//   (CGrave::startAnimation) and its motion's markers (frameToMarkerPosition); it quits until then
// deferred: chasing the hero netplay gives it rather than the local one (the decomp's
//   nocturne_net_sim_target_for, NOCTURNE_AUTHENTIC_NETPLAY), with netplay's sim targets
// deferred: BW3's letting go of its victim when bound, with CCharacter::releaseVictim
// nocedit 0x005f9470
// nocturne 0x0055ef50
// bw1 0x005bafb0
// bw2 0x00595f30
// bw3 0x00588ee0
void CZombie::process(float delta_time) {
    if (!processCharacter(delta_time)) {
        return;
    }
    quitNotPorted("CZombie", "process");
}

// nocedit 0x005f8fd0
const CDemonActorType &CZombie::getActorType() const {
    return kType;
}

// nocedit 0x005f8fa0
// bw1 0x005baae0
// bw2 0x00595a60
// bw3 0x005888a0
std::unique_ptr<CDemonActor> CZombie::create(CActor &classes) {
    return std::make_unique<CZombie>(classes);
}

// The speed is saved again after CEnemy's.
// nocedit 0x005fbfd0
// bw1 0x005be1e0
// bw2 0x00599160
void CZombie::archive(CActorArchive &actor_archive) {
    CEnemy::archive(actor_archive);
    archiveSpeed(actor_archive);
    actor_archive.archiveDeformableModelInstance(getModel(), "modelName");
    const int version = actor_archive.getSavedVersion(kType);
    if (version >= kMotionVersion) {
        if (version < kEnemyGuardVersion) {
            archiveGuardDistance(actor_archive);
        }
        actor_archive.archiveMotionState(getModel(), "motion state");
    }
    if (version >= kPartStatusVersion) {
        actor_archive.archivePartStatus(getModel(), "partStatus");
        if (version < kCharacterCarryVersion) {
            archiveCarriedActor(actor_archive, kRightHand, "carriedActor");
        }
    }
    if (version >= kRiseVersion) {
        actor_archive.archiveString(rise_from_grave_condition_, "riseFromGraveCondition");
    }
    if (version >= kGraveVersion) {
        actor_archive.archiveActor(grave_actor_, "graveActor");
    }
    if (version >= kClothVersion && version < kCharacterClothVersion) {
        archiveClothList(actor_archive);
    }
    if (version >= kMinerVersion) {
        actor_archive.archiveFlag(miner_zombie_, "isMinerZombie");
    }
    if (version >= kChaseFastVersion) {
        actor_archive.archiveFlag(always_chase_fast_, "alwaysChaseFast");
    }
}

float CZombie::getPickupRangeFactor() const {
    return pickup_range_factor_;
}

int CZombie::getPickupSeed() const {
    return pickup_seed_;
}

const std::string &CZombie::getRiseFromGraveCondition() const {
    return rise_from_grave_condition_;
}

CDemonActor *CZombie::getGraveActor() const {
    return grave_actor_;
}

bool CZombie::isMinerZombie() const {
    return miner_zombie_;
}

bool CZombie::alwaysChasesFast() const {
    return always_chase_fast_;
}

const SBipedBones &CZombie::getBones() const {
    return bones_;
}

std::span<const int> CZombie::getParts() const {
    return parts_;
}

float CZombie::getRiseDelay() const {
    return rise_delay_;
}

// A zombie in its grave is not drawn. The game is never in the editor, where nocedit drew it with
// its box.
// deferred: bw3's grave state, 15, with BW3's zombie states
// nocedit 0x005fbe20
// bw1 0x005bdfe0
// bw2 0x00598f60
int CZombie::renderOpaque(const SActorRenderOwners &owners) {
    if (getModel().getCurrentMotion().state_index == kInGraveState) {
        return 0;
    }
    return CCharacter::renderOpaque(owners);
}

// A zombie in its grave is not there to aim at.
// deferred: bw3's grave state, 15, with BW3's zombie states
// nocedit 0x005fc9e0
// bw1 0x005bed50
// bw2 0x00599cd0
int CZombie::shouldIgnoreForTargeting() {
    if (getModel().getCurrentMotion().state_index == kInGraveState) {
        return 1;
    }
    return CCharacter::shouldIgnoreForTargeting();
}

// Only a tentacle hunts a zombie.
// deferred: BW3's bugs hunting any enemy, its CEnemy::isGrabbable, with BW3's bugs
// nocedit 0x005fc920
// nocturne 0x005623f0
// bw1 0x005bec90
// bw2 0x00599c10
// bw3 0x0058caf0
int CZombie::isGrabbable(CDemonActor *grabber) {
    return isOfClassHash(grabber, CTentacle::kType.name_hash) ? 1
                                                              : CCharacter::isGrabbable(grabber);
}

// A miner the opaque pass drew shines his lamp: a cone from half a unit up and forward of his
// head, along the way it faces.
// nocedit 0x005fbe70
// bw1 0x005be020
// bw2 0x00598fa0
// bw3 0x0058beb0
int CZombie::renderTransparent(const SActorRenderOwners &owners) {
    if (wasRenderedOpaque() && miner_zombie_) {
        common::CMatrix3x4f head;
        getModel().getBoneModelMatrix(bones_.head, &head);
        common::CVector3f lamp_on_head = transformVector3x4(kLampOnHead, head);
        common::CVector3f lamp;
        localToWorldPoint(&lamp, &lamp_on_head);
        common::CVector3f head_origin = transformVector3x4({}, head);
        common::CVector3f head_ahead = transformVector3x4(kAhead, head);
        common::CVector3f origin;
        transformVector(&origin, &head_origin);
        common::CVector3f ahead;
        transformVector(&ahead, &head_ahead);
        const common::CVector3f facing{
            .x = ahead.x - origin.x, .y = ahead.y - origin.y, .z = ahead.z - origin.z};
        renderConeLightGeometry(owners, lamp, convertDirectionVectorToEulerAngles(facing),
                                kLampFieldOfView, kLampFalloff);
    }
    if (!wasRenderedOpaque()) {
        return 0;
    }
    return CCharacter::renderTransparent(owners);
}

} // namespace nocturne::core
