#include "core/ghoul/ghoul.h"

#include "common/math/fixed.h"
#include "common/math/matrix3x4f.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/demonactortype.h"
#include "core/enemy/bipedbones.h"
#include "core/ghoul/ghoulstates.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/xform/xform.h"

#include <array>
#include <cstddef>
#include <memory>
#include <span>
#include <string_view>

namespace nocturne::core {

namespace {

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
constexpr float kSoonestBurp = 20.0F;
constexpr float kLatestBurp = 35.0F;
constexpr int kFewestLives = 1;
constexpr int kMostLives = 3;
constexpr float kGhoulRadius = 1.5F;
constexpr float kGhoulGroundProbeRadius = 0.75F;

// Where its eyes are in its head.
constexpr common::CVector3f kEyes{.x = 0.0F, .y = 0.7F, .z = 0.3F};

} // namespace

// Chopped as the original's round and FISTP leave them.
int ghoul::drawFixedSeconds(CActor &classes, float soonest, float latest) {
    constexpr double kFixedOne = 65536.0;
    return common::truncateToInt(
        static_cast<double>(classes.getRandomFloatFromRange(soonest, latest)) * kFixedOne);
}

// nocedit 0x004e5f90
constinit const CDemonActorType CGhoul::kType =
    makeActorType("CGhoul", &CEnemy::kType, &CGhoul::create, kVersion);

// nocedit 0x004e6030
CGhoul::CGhoul(CActor &classes)
    : CEnemy(classes), classes_(classes),
      burp_timer_(ghoul::drawFixedSeconds(classes, kSoonestBurp, kLatestBurp)),
      spasm_timer_(ghoul::drawFixedSeconds(classes, ghoul::kSoonestSpasm, ghoul::kLatestSpasm)),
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
    stun_timer_ = 0.0F;
    heal_timer_ = 0.0F;
    stuck_timer_ = 0.0F;
    dark_waypoint_ = nullptr;
    berserk_ = false;
    alert_sound_ = 0;
    mad_sound_ = 0;
    death_sound_ = 0;
}

const SBipedBones &CGhoul::getBones() const {
    return bones_;
}

CWayPoint *CGhoul::getDarkWayPoint() const {
    return dark_waypoint_;
}

bool CGhoul::isBerserk() const {
    return berserk_;
}

bool CGhoul::isPartShown(std::size_t part) {
    return getModel().getPartVisibility(static_cast<std::size_t>(parts_.at(part))) !=
           EPartVisibility::kHidden;
}

int CGhoul::countForearms() {
    return (isPartShown(ghoul::kRightForearmPart) ? 1 : 0) +
           (isPartShown(ghoul::kLeftForearmPart) ? 1 : 0);
}

std::span<const int> CGhoul::getParts() const {
    return parts_;
}

CEnemy::SLimbs CGhoul::getLimbs() const {
    return {.left_arm = parts_[ghoul::kRightUpperArmPart],
            .left_forearm = parts_[ghoul::kRightForearmPart],
            .right_arm = parts_[ghoul::kLeftUpperArmPart],
            .right_forearm = parts_[ghoul::kLeftForearmPart],
            .waist = parts_[ghoul::kLowerTorsoPart],
            .torso = parts_[ghoul::kUpperTorsoPart],
            .head = parts_[ghoul::kHeadPart]};
}

// nocedit 0x004e8bc0
// nocturne 0x004ab830
// bw1 0x004e0c50
// bw2 0x004c44d0
// bw3 0x004c97e0
int CGhoul::getTargetPoints(common::CVector3f *out_points_array) {
    return takeTargetPoints(out_points_array, getLimbs(), bones_);
}

// nocedit 0x004e84a0
// nocturne 0x004ab110
// bw1 0x004e0520
// bw2 0x004c3da0
// bw3 0x004c90b0
common::CVector3f *CGhoul::getTargetPoint(common::CVector3f *out_point) {
    common::CMatrix3x4f head;
    getModel().getBoneModelMatrix(bones_.head, &head);
    *out_point = transformVector3x4(kEyes, head);
    return out_point;
}

// Midway between the middles of its forearms and hands.
// nocedit 0x004e82d0
// nocturne 0x004aaf40
// bw1 0x004e0240
// bw2 0x004c3ac0
// bw3 0x004c8dd0
int CGhoul::canBeAttracted(common::CVector3f *out_attract_position) {
    CDeformableModelInstance &model = getModel();
    if (model.getStateBlendWeight(ghoul::kGrabState) <= 0.0F) {
        return 0;
    }
    const auto find_arm = [&model](int hand_bone, int forearm_bone) {
        common::CVector3f hand;
        common::CVector3f forearm;
        model.getBoneCachedModelPosition(&hand, hand_bone);
        model.getBoneCachedModelPosition(&forearm, forearm_bone);
        return findMiddle(hand, forearm);
    };
    common::CVector3f middle = findMiddle(find_arm(bones_.left_hand, bones_.left_forearm),
                                          find_arm(bones_.right_hand, bones_.right_forearm));
    localToWorldPoint(out_attract_position, &middle);
    return 1;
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

} // namespace nocturne::core
