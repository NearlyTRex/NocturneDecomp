#include "core/stranger/stranger.h"

#include "common/math/matrix3x4f.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/deathstate.h"
#include "core/cloth/clothlist.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/event/eventconditions.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/skeleton/pose.h"
#include "core/skeleton/skeleton.h"
#include "core/stranger/strangerstates.h"
#include "core/weapon/weapon.h"
#include "core/xform/xform.h"
#include "engine/drender/demonrenderer.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <memory>
#include <numbers>
#include <string_view>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 9;
// Versions 2 to 4 held what the hero was on the way to, which CHero holds from its version 7, and
// version 2 alone what each hand carries.
constexpr int kInteractionVersion = 2;
constexpr int kNoInteractionVersion = 5;
constexpr int kCarryVersion = 2;
// The versions that first held the ladder to descend, whether the guns are drawn, the weapon, the
// pending action and the layer action.
constexpr int kLadderVersion = 4;
constexpr int kGunsVersion = 6;
constexpr int kWeaponVersion = 7;
constexpr int kActionVersion = 8;
constexpr int kLayerActionVersion = 9;
// The frame of his pickup motion at which his arm is at full reach.
constexpr float kPickupReachFrame = 22.0F;
constexpr std::size_t kLeftHand = 0;
constexpr std::size_t kRightHand = 1;
// The motion a reset stands him in.
constexpr std::string_view kStandMotion = "stand";
constexpr std::string_view kCoatCloth = "strcoat.cth";
// Where his hat sits on his head, turned half round to face forward.
constexpr common::CVector3f kHatPlace{.x = 0.0F, .y = 0.71933335F, .z = 0.185F};
constexpr common::CVector3f kHatTurn{.x = 0.0F, .y = std::numbers::pi_v<float>, .z = 0.0F};

// His layer actions: the pose each starts from and ends at, its motion, and the way it plays.
struct SStrangerLayerAction {
    int from_pose = 0;
    int to_pose = 0;
    std::string_view motion_name;
    int direction = CCharacter::kEitherWayLayerAction;
};
consteval SStrangerLayerAction layer(int from_pose, int to_pose, std::string_view motion_name,
                                     int direction = CCharacter::kEitherWayLayerAction) {
    return {.from_pose = from_pose,
            .to_pose = to_pose,
            .motion_name = motion_name,
            .direction = direction};
}
constexpr int kForward = CCharacter::kForwardLayerAction;
constexpr auto kLayerActions = std::to_array<SStrangerLayerAction>({
    layer(stranger::kStandPose, stranger::kHolstersPose, "draw_stand2holsters"),
    layer(stranger::kHolstersPose, stranger::kAimPistolsPose, "draw_holsters2aimPistols"),
    layer(stranger::kStandPose, stranger::kCoatPocketPose, "draw_stand2coatPocket"),
    layer(stranger::kCoatPocketPose, stranger::kAimShotgunPose, "draw_coatPocket2aimShotgun"),
    layer(stranger::kCoatPocketPose, stranger::kAimFlameThrowerPose,
          "draw_coatPocket2aimFlameThrower"),
    layer(stranger::kHolstersPose, stranger::kCoatPocketPose, "draw_holsters2CoatPocket"),
    layer(stranger::kStandPose, stranger::kTossAimPose, "draw_stand2TossAim", kForward),
    layer(stranger::kTossAimPose, stranger::kStandPose, "draw_tossAim2Stand", kForward),
    layer(stranger::kShotgunRecoilPose, stranger::kAimShotgunPose, "draw_shotGunRecoil", kForward),
    layer(stranger::kCoatPocketPose, stranger::kAimTommyPose, "draw_coatPocket2aimTommy"),
    layer(stranger::kAimTommyPose, stranger::kAimTommyPose, "draw_tommyRecoil"),
    layer(stranger::kStandPose, stranger::kSpearHoldPose, "draw_stand2spearhold"),
    layer(stranger::kSpearSwingPose, stranger::kSpearHoldPose, "draw_spearStab", kForward),
    layer(stranger::kSpearSwingPose, stranger::kSpearHoldPose, "draw_spearOverheadswing", kForward),
    layer(stranger::kHoldCratePose, stranger::kHoldCratePose, "draw_holdCrate"),
    layer(stranger::kCoatPocketPose, stranger::kGasMaskPose, "draw_coatPocket2GasMask"),
    layer(stranger::kGasMaskPose, stranger::kStandPose, "draw_gasMask2Stand"),
});

// Each fatal when the skeleton hasn't it, looked for in the order his setup looks: as a hero's,
// with his neck before the spine and his pelvis after it.
SStrangerBones findStrangerBones(const CSkeleton &skeleton) {
    const auto bone = [&skeleton](std::string_view name) { return skeleton.findBone(name, true); };
    SStrangerBones found;
    SHeroBones &bones = found.bones;
    bones.head = bone("Bip01 head");
    bones.left_clavicle = bone("Bip01 L Clavicle");
    bones.right_clavicle = bone("Bip01 R Clavicle");
    bones.left_upper_arm = bone("Bip01 L UpperArm");
    bones.right_upper_arm = bone("Bip01 R UpperArm");
    bones.left_forearm = bone("Bip01 L ForeArm");
    bones.right_forearm = bone("Bip01 R ForeArm");
    bones.left_foot = bone("Bip01 L Foot");
    bones.right_foot = bone("Bip01 R Foot");
    bones.left_thigh = bone("Bip01 L Thigh");
    bones.right_thigh = bone("Bip01 R Thigh");
    bones.left_calf = bone("Bip01 L Calf");
    bones.right_calf = bone("Bip01 R Calf");
    bones.left_hand = bone("Bip01 L Hand");
    bones.right_hand = bone("Bip01 R Hand");
    found.neck = bone("Bip01 Neck");
    bones.spine2 = bone("Bip01 Spine2");
    found.spine1 = bone("Bip01 Spine1");
    bones.spine = bone("Bip01 Spine");
    found.pelvis = bone("Bip01 Pelvis");
    return found;
}

} // namespace

// nocedit 0x005bae80
constinit const CDemonActorType CStranger::kType =
    makeActorType("CStranger", &CHero::kType, &CStranger::create, kVersion);

// deferred: naming the gun's model gat.kfm, with the weapon classes
// He has the layer actions that draw each weapon, his gas mask, and a crate he holds, and wears
// his coat.
// deferred: the defaults the constructor gives the Stranger's aiming, recoil, melee, turning,
//   carried object and airborne fields, with the steps that read them
// nocedit 0x005bb120
// bw2 0x005627f0
CStranger::CStranger(CActor &classes)
    : CHero(classes), classes_(classes), events_(classes.getEvents()),
      hat_(classes.getKeyFramedModels()) {
    getModel().init("stranger.dfm");
    for (const SStrangerLayerAction &action : kLayerActions) {
        addLayerAction(action.from_pose, action.to_pose, action.motion_name, action.direction);
    }
    getClothList().add(kCoatCloth);
}

// nocedit 0x005c69c0
CStranger::~CStranger() = default;

// A mission keeps him alive through anything while strangerCannotDie holds.
// nocedit 0x005c67c0
EDeathState CStranger::getDeathState() {
    if (events_.evaluateCondition("strangerCannotDie")) {
        return EDeathState::DEATH_STATE_ALIVE;
    }
    return CCharacter::getDeathState();
}

// The original keeps the bones and motions for every Stranger in one global; here each keeps his
// own. Each bone, motion and part is fatal when his model hasn't it. His states are found by name,
// where the original's code numbered them as its own game's skeleton did; one his skeleton lacks
// is none. Measured in the pickup pose, he is then posed as his motion has him.
// deferred: clearing his grab timer, ladder blend, fall speed and goggle sounds, with the steps
//   that read them
// nocedit 0x005bb4b0
void CStranger::setup() {
    CHero::setup();
    CDeformableModelInstance &model = getModel();
    bones_ = findStrangerBones(*model.getSkeletonPtr());
    setCarryBone(kLeftHand, bones_.bones.left_hand);
    setCarryBone(kRightHand, bones_.bones.right_hand);
    const CMotionList &motions = *model.getMotionList();
    std::ranges::transform(
        stranger::kStateNames, state_indices_.begin(),
        [&motions](std::string_view name) { return motions.findStateIndex(name, false); });
    bones_.turn_left_start_motion = motions.findMotionIndex("turnlstart", true);
    bones_.turn_right_start_motion = motions.findMotionIndex("turnrstart", true);
    model.updateMotionAtFrame(motions.findMotionIndex("pickup", true), kPickupReachFrame);
    model.getBoneModelPosition(&pickup_right_hand_position_, bones_.bones.right_hand);
    model.getBoneModelPosition(&pickup_right_upper_arm_position_, bones_.bones.right_upper_arm);
    updateProceduralAnimation();
    hat_.setModelName("stranger-hat.kfm");
    hat_.preCache();
    head_part_ = model.getModelPtr()->findPartByName("head01", true);
}

// nocedit 0x005bb110
const CDemonActorType &CStranger::getActorType() const {
    return kType;
}

// His weapon is read as none when the actor named isn't one, which a file he saved never names.
// nocedit 0x005c2fe0
// bw1 0x0058e240
// bw2 0x0056b600
void CStranger::archive(CActorArchive &actor_archive) {
    CHero::archive(actor_archive);
    const int saved_version = actor_archive.getSavedVersion(kType);
    if (saved_version >= kInteractionVersion && saved_version < kNoInteractionVersion) {
        archiveInteractionTargets(actor_archive);
    }
    if (saved_version == kCarryVersion) {
        archiveCarryObjects(actor_archive);
    }
    if (saved_version >= kLadderVersion) {
        actor_archive.archiveActor(ladder_to_descend_, "ladderToDescend");
    }
    if (saved_version >= kGunsVersion) {
        actor_archive.archiveFlag(guns_drawn_, "gunsDrawn");
    }
    if (saved_version >= kWeaponVersion) {
        CDemonActor *weapon = weapon_;
        actor_archive.archiveActor(weapon, "weapon");
        weapon_ = castToClass<CWeapon>(weapon);
    }
    if (saved_version >= kActionVersion) {
        actor_archive.archiveInteger(action_pending_, "actionPending");
    }
    if (saved_version >= kLayerActionVersion) {
        archiveLayerAction(actor_archive);
    }
}

// He stands, at once, with nothing in hand or waiting.
// nocedit 0x005c6750
// bw1 0x00591ce0
// bw2 0x0056f090
void CStranger::reset() {
    CHero::reset();
    ladder_to_descend_ = nullptr;
    weapon_ = nullptr;
    action_pending_ = 0;
    startLayerAction(stranger::kStandToHolstersLayerAction);
    getModel().jumpToMotionByName(kStandMotion, 0.0F);
    getModel().setDesiredState(0, true);
}

CDemonActor *CStranger::getLadderToDescend() const {
    return ladder_to_descend_;
}

bool CStranger::areGunsDrawn() const {
    return guns_drawn_;
}

bool CStranger::isFlashlightOn() const {
    return flashlight_on_;
}

// nocedit 0x005c6650
int CStranger::isWeaponDrawn() {
    return guns_drawn_ ? 1 : 0;
}

CDemonActor *CStranger::getWeapon() const {
    return weapon_;
}

// His body; drawn, his hat on his head while it is shown, and the weapon he has drawn unless a hand
// carries it or his head is hidden. The Blair Witch games draw no hat.
// deferred: his cloth put back at rest while his head is hidden, outside the shadow pass, with
//   CClothList::reset
// deferred: the laser along his throw once its layer action is past 0.99
//   (getLayerActionBlendWeight), from his weapon or what his left hand carries, cast as a ray of
//   type 1 to the first thing it hits, or 10 off (CDemonSet's setRayType and iterativeRaycast),
//   and laid by CFireEffect::createLaserPath, with CStranger::getThrowDirection
// deferred: the weapon's aim beam once its layer action is past 0.95, or a shotgun's while it is
//   pumped, the second of the pair of guns drawn in his left hand with its own beam, and the
//   weapon put back in his right hand, with CWeapon::renderAimBeam
// deferred: the gas mask on his face or in his right hand, with CInventory::select, which holds
//   it
// nocedit 0x005c3150
int CStranger::renderOpaque(const SActorRenderOwners &owners) {
    if (CCharacter::renderOpaque(owners) == 0) {
        return 0;
    }
    const CDeformableModelInstance &model = getModel();
    const bool head_shown =
        model.getPartVisibility(static_cast<std::size_t>(head_part_)) == EPartVisibility::kShown;
    engine::CDemonRenderer &renderer = owners.renderer;
    if (head_shown) {
        setupRenderState(renderer);
        const common::CMatrix3x4f hat = multiplyMatrix3x4(
            buildMatrixFromEulerAndPositionDirect(kHatPlace, kHatTurn),
            model.getPose().bone_model_matrices.at(static_cast<std::size_t>(bones_.bones.head)));
        const common::CVector3f hat_place = getTranslation(hat);
        renderer.applyScaledTransform(matrixToEulerAngles(hat), &hat_place);
        hat_.prepareForRendering(0.0F, CKeyFramedModelInstance::kModelsOwnFlags, renderer,
                                 owners.set);
        renderer.matrixPop();
        restoreRenderState(renderer);
    }
    if (weapon_ != nullptr && weapon_ != getCarriedActor(0) && weapon_ != getCarriedActor(1) &&
        head_shown) {
        static_cast<void>(weapon_->renderOpaque(owners));
    }
    return 1;
}

// The body's transparent parts, then the weapon in his hands.
// nocedit 0x005c3710
int CStranger::renderTransparent(const SActorRenderOwners &owners) {
    CCharacter::renderTransparent(owners);
    if (weapon_ != nullptr) {
        weapon_->renderTransparent(owners);
    }
    return 1;
}

int CStranger::getActionPending() const {
    return action_pending_;
}

const SStrangerBones &CStranger::getBones() const {
    return bones_;
}

const common::CVector3f &CStranger::getPickupRightHandPosition() const {
    return pickup_right_hand_position_;
}

const common::CVector3f &CStranger::getPickupRightUpperArmPosition() const {
    return pickup_right_upper_arm_position_;
}

const CKeyFramedModelInstance &CStranger::getHat() const {
    return hat_;
}

// Only the heading is kept; the hero stands upright.
// nocedit 0x005bfb10
// bw1 0x0058a320
// bw2 0x00567840
void CStranger::setPositionAndOrientation(common::CVector3f *new_position,
                                          common::CVector3f *new_orientation) {
    common::CVector3f heading{.x = 0.0F, .y = new_orientation->y, .z = 0.0F};
    CCharacter::setPositionAndOrientation(new_position, &heading);
}

int CStranger::getHeadPart() const {
    return head_part_;
}

// nocedit 0x005bb0e0
// bw1 0x00585240
// bw2 0x005627c0
std::unique_ptr<CDemonActor> CStranger::create(CActor &classes) {
    return std::make_unique<CStranger>(classes);
}

} // namespace nocturne::core
