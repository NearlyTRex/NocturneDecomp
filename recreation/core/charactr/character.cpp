#include "core/charactr/character.h"

#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/math/fixed.h"
#include "common/text/ascii.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actormission.h"
#include "core/actor/actorset.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/actor/notported.h"
#include "core/ammo/ammotype.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/charactr/deathstate.h"
#include "core/charactr/healthbarmode.h"
#include "core/cloth/clothlist.h"
#include "core/dcamera/fog.h"
#include "core/game/game.h"
#include "core/gore/bloodtype.h"
#include "core/gore/goreeffects.h"
#include "core/hero/hero.h"
#include "core/hero/hero_functions.h"
#include "core/location.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <format>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 6;
// The versions that first held what the character carries, the event talking to it raises, what
// grabs it and its cloth, its size, and its health bar, shown name and most hit points.
constexpr int kCarryingVersion = 2;
constexpr int kTalkingVersion = 3;
constexpr int kGrabbingVersion = 4;
constexpr int kSizedVersion = 5;
constexpr int kHealthBarVersion = 6;

// The level the body's size on the screen picks, and the renderer's own flags.
constexpr int kPickedLod = -1;
constexpr std::uint32_t kDefaultRenderFlags = 0xffffffffU;

} // namespace

// nocedit 0x00427d80
constinit const CDemonActorType CCharacter::kType =
    makeActorType("CCharacter", &CDemonActor::kType, nullptr, kVersion);

// deferred: the collision points, fires and flames, and the defaults the constructor gives the
//   movement, wandering, walk aside, looking, carrying bones, smoking fields and the layer action
//   fields other than the current action and its time, with the steps that read them
// nocedit 0x00427e20
CCharacter::CCharacter(CActor &classes)
    : CDemonActor(classes), classes_(classes), model_(classes.getModels()),
      cloth_list_(classes.getDosIo(), classes.getKeyFramedModels()) {}

// nocedit 0x0042f9f0
// bw1 0x00415a90
// bw3 0x00410290
CCharacter::~CCharacter() = default;

CDeformableModelInstance &CCharacter::getModel() {
    return model_;
}

// A file before version 6 gives no most hit points, which are then the hit points it gives. The
// original wrote a carried actor past its two hands; here that is fatal.
// nocedit 0x004283a0
void CCharacter::archive(CActorArchive &actor_archive) {
    CDemonActor::archive(actor_archive);
    archiveHitPoints(actor_archive);
    const int saved_version = actor_archive.getSavedVersion(kType);
    if (saved_version >= kCarryingVersion && actor_archive.isWriting()) {
        archiveCarriedActors(actor_archive);
    } else if (saved_version >= kCarryingVersion) {
        int hands_carrying = 0;
        actor_archive.archiveInteger(hands_carrying, "numCarryHands");
        for (int i = 0; i < hands_carrying; ++i) {
            int hand = 0;
            actor_archive.archiveInteger(hand, "carry hand");
            if (hand < 0 || std::cmp_greater_equal(hand, kCarryHands)) {
                common::displayErrorAndQuit(std::format(
                    "CCharacter::archive - {} has no carry hand {}", getActorName(), hand));
            }
            actor_archive.archiveActor(carried_actors_.at(static_cast<std::size_t>(hand)),
                                       "carry actor");
        }
    }
    if (saved_version >= kTalkingVersion) {
        actor_archive.archiveString(talk_to_me_event_, "talkToMeEvent");
    }
    if (saved_version >= kGrabbingVersion) {
        archiveGrabbedBy(actor_archive);
        actor_archive.archiveInteger(grabbed_type_, "grabbedType");
        actor_archive.archiveClothList(cloth_list_, "clothList");
    }
    if (saved_version >= kSizedVersion) {
        actor_archive.archiveFloat(size_scale_, "sizeScale");
    }
    if (saved_version < kHealthBarVersion) {
        max_hit_points_ = hit_points_;
        return;
    }
    actor_archive.archiveEnum(health_bar_mode_, "healthBarMode");
    actor_archive.archiveLocalizedString(descriptive_name_, "descriptiveName");
    actor_archive.archiveFloat(max_hit_points_, "maxHitPoints");
}

void CCharacter::archiveDemonActorFields(CActorArchive &actor_archive) {
    CDemonActor::archive(actor_archive);
}

void CCharacter::archiveGrabbedBy(CActorArchive &actor_archive) {
    actor_archive.archiveActor(grabbed_by_, "grabbedBy");
}

void CCharacter::archiveHitPoints(CActorArchive &actor_archive) {
    actor_archive.archiveFloat(hit_points_, "hitPoints");
}

void CCharacter::archiveCarryObjects(CActorArchive &actor_archive) {
    actor_archive.archiveActor(carried_actors_[0], "lhCarryObject");
    actor_archive.archiveActor(carried_actors_[1], "rhCarryObject");
}

void CCharacter::archiveCarriedActor(CActorArchive &actor_archive, std::size_t hand,
                                     std::string_view description) {
    actor_archive.archiveActor(carried_actors_.at(hand), description);
}

void CCharacter::archiveCarriedActors(CActorArchive &actor_archive) {
    int hands_carrying = static_cast<int>(std::ranges::count_if(
        carried_actors_, [](const CDemonActor *actor) { return actor != nullptr; }));
    actor_archive.archiveInteger(hands_carrying, "numCarryHands");
    for (std::size_t hand = 0; hand < kCarryHands; ++hand) {
        if (carried_actors_[hand] == nullptr) {
            continue;
        }
        auto hand_number = static_cast<int>(hand);
        actor_archive.archiveInteger(hand_number, "carry hand");
        actor_archive.archiveActor(carried_actors_[hand], "carry actor");
    }
}

void CCharacter::archiveClothList(CActorArchive &actor_archive) {
    actor_archive.archiveClothList(cloth_list_, "clothList");
}

void CCharacter::archiveLayerAction(CActorArchive &actor_archive) {
    actor_archive.archiveInteger(layer_action_index_, "layerActionIndex");
    actor_archive.archiveFloat(layer_action_t_, "layerActionT");
}

void CCharacter::clearGrabbedType() {
    grabbed_type_ = kOrdinaryGrab;
}

void CCharacter::clearGrabbedBy() {
    grabbed_by_ = nullptr;
}

void CCharacter::leaveGround() {
    on_ground_ = false;
}

void CCharacter::touchGround() {
    on_ground_ = true;
}

void CCharacter::forgetGrabAndCarried() {
    grabbed_by_ = nullptr;
    carried_actors_.fill(nullptr);
}

void CCharacter::startLayerAction(int index) {
    layer_action_index_ = index;
    layer_action_t_ = 0.0F;
}

void CCharacter::setHealthBarMode(EHealthBarMode health_bar_mode) {
    health_bar_mode_ = health_bar_mode;
}

void CCharacter::setRenderActive(bool render_active) {
    render_active_ = render_active;
}

// nocedit 0x0042a390
// bw1 0x0042f320
// bw2 0x00425a00
// bw3 0x0042e300
void CCharacter::renderBackground(int /*layer_flag*/, const SActorRenderOwners &owners) {
    if (!render_active_) {
        return;
    }
    renderIfBoxVisible(owners, [this, &owners] { renderCharacter(owners); });
}

// A body drawn into the backdrop isn't drawn again. Says whether its box was visible.
// deferred: keeping whether it was drawn while a mirror's reflection is drawn (getAlphaMask), with
//   the alpha mask setupMirrorRendering sets
// deferred: the motion's debug drawing and the target points outside the shadow pass, with the
//   motion debug switch and CMotionController::render
// nocedit 0x0042a2c0
int CCharacter::renderOpaque(const SActorRenderOwners &owners) {
    was_rendered_opaque_ = false;
    if (render_active_) {
        return 0;
    }
    const bool visible = renderIfBoxVisible(owners, [this, &owners] {
        was_rendered_opaque_ = true;
        renderCharacter(owners);
    });
    return visible ? 1 : 0;
}

// Says whether the opaque pass drew it.
// deferred: the flames on a burning character the opaque pass drew, with renderFlames and the
//   fire's count
// nocedit 0x0042b0e0
int CCharacter::renderTransparent(const SActorRenderOwners & /*owners*/) {
    return was_rendered_opaque_ ? 1 : 0;
}

// The body, and its cloth over it in its colour where pinned, the cloth first come to rest if it
// was followed while the character went unseen.
// deferred: no body once the fire has burned it away, with the fire's burning
// deferred: the char of a burn and the shimmer of a stagger outside the shadow pass, with
//   renderBurn and renderEthereal
// deferred: the models held at its bones, with renderAttachedModels
// deferred: its collision while the game shows collisions, with renderCollision
// nocedit 0x00429aa0
void CCharacter::renderCharacter(const SActorRenderOwners &owners) {
    model_.renderWithOptions(kPickedLod, kDefaultRenderFlags, true, false, owners);
    cloth_list_.catchUp(&model_);
    cloth_list_.render(&model_, owners);
}

// nocedit 0x0042c580
EDeathState CCharacter::getDeathState() {
    if (getLifecycleState() == EActorLifecycleState::kDestroyed) {
        return EDeathState::DEATH_STATE_DEAD;
    }
    const std::string_view state = model_.getCurrentStateName();
    if (common::startsWithIgnoringAsciiCase(state, "DIE")) {
        return EDeathState::DEATH_STATE_DYING;
    }
    if (common::equalsIgnoringAsciiCase(state, "DEAD")) {
        return EDeathState::DEATH_STATE_DEAD;
    }
    return EDeathState::DEATH_STATE_ALIVE;
}

// nocedit 0x0042ca60
// nocturne 0x00428bf0
// bw1 0x00432230
// bw2 0x004287e0
// bw3 0x00431650
int CCharacter::isInvulnerable() {
    return 0;
}

// nocedit 0x0042bf80
CDemonActor *CCharacter::getGrabber() {
    return grabbed_by_;
}

// The grabber, a character, is let go of and told it lost its victim.
// nocedit 0x0042bf40
// nocturne 0x004280b0
// bw1 0x00431440
// bw2 0x00427a10
// bw3 0x004307c0
void CCharacter::releaseFromGrab() {
    CDemonActor *grabber = std::exchange(grabbed_by_, nullptr);
    if (grabber != nullptr) {
        static_cast<CCharacter *>(grabber)->onVictimLost(this);
    }
}

// A character holds no victim of its own. The original's one empty body also filled
// onVictimLost's slot.
// nocedit 0x0042bf70
void CCharacter::releaseVictim() {}

// It stops, and its ground is found again.
// deferred: BW2's cloth list settled at the new place, a step of 10 over a floor at the threshold,
//   with CClothList::process
// nocedit 0x004285d0
void CCharacter::setPositionAndOrientation(common::CVector3f *new_position,
                                           common::CVector3f *new_orientation) {
    releaseVictim();
    velocity_ = {};
    CDemonActor::setPositionAndOrientation(new_position, new_orientation);
    ground_height_ = kNoFloor;
}

// The original also checks each carried actor is one it made, which an object always is.
// Its ground is found when it first processes.
// deferred: no damage decals yet, with processDamageDecals
// deferred: the stake model the characters share, stake_b.kfm, set and loaded, with
//   renderAttachedModels
// deferred: the model's head bone looked at, "bip01 head", with applyLookAt
// deferred: an ethereal character's flames, one on every bone (spawnFireOnBone), the first twice
//   its size, with getPropertyList's Etheral, the only way a character becomes one
// deferred: no sound playing, with processFire
// nocedit 0x00428140
void CCharacter::setup() {
    CDemonActor::setup();
    ground_height_ = kNoFloor;
    for (CDemonActor *carried : carried_actors_) {
        if (carried == nullptr) {
            continue;
        }
        const CDemonActor *carrier = carried->getCarrier();
        if (carrier == nullptr) {
            carried->pickup(this);
        } else if (carrier != this) {
            common::displayErrorAndQuit(std::format(
                "{} is carrying {}, but {} thinks it is being carried by {}", getActorName(),
                carried->getActorName(), carried->getActorName(), carrier->getActorName()));
        }
    }
    if (!model_.getModelName().empty()) {
        model_.setScaleFactor(size_scale_);
        model_.preCache();
    }
    computeBoundingBox();
    cloth_list_.load();
    const common::CVector3f &position = getLocation().position;
    const common::CVector3f &orientation = getOrientation();
    cloth_list_.setup(position, orientation, &model_);
    cloth_list_.process(position, orientation, kClothSettleTime, kNoFloor, &model_,
                        classes_.getSet().getActiveFog().scroll);
    buildLayerActionTimes();
    if (descriptive_name_.empty()) {
        descriptive_name_ = getActorClassName().substr(1);
    }
}

// nocedit 0x0042b8a0
// bw1 0x00430c10
// bw2 0x004271e0
// bw3 0x0042ff40
CBoundingBox3D *CCharacter::getBoundingBox(CBoundingBox3D *out_box) {
    *out_box = bounding_box_;
    return out_box;
}

// nocedit 0x0042d530
// bw1 0x00432e80
// bw2 0x00429390
// bw3 0x004322a0
void CCharacter::computeBoundingBox() {
    if (!model_.getModelName().empty()) {
        bounding_box_ = model_.computeBoundingBoxFromBones();
    }
}

// nocedit 0x0042d360
// bw1 0x00432c40
// bw2 0x00429180
// bw3 0x00432060
bool CCharacter::isCarryingAnything() const {
    return std::ranges::any_of(carried_actors_,
                               [](const CDemonActor *actor) { return actor != nullptr; });
}

EBloodType CCharacter::getBloodType() const {
    return blood_type_;
}

void CCharacter::setBloodType(EBloodType blood_type) {
    blood_type_ = blood_type;
}

float CCharacter::getHitPoints() const {
    return hit_points_;
}

// Full is 100, not the most it may have.
void CCharacter::regainHitPoints(float amount) {
    if (hit_points_ < kFullHitPoints) {
        hit_points_ = std::min(hit_points_ + amount, kFullHitPoints);
    }
}

float CCharacter::getMaxHitPoints() const {
    return max_hit_points_;
}

void CCharacter::setHitPoints(float hit_points) {
    hit_points_ = hit_points;
}

CDemonActor *CCharacter::getCarriedActor(std::size_t hand) const {
    return carried_actors_.at(hand);
}

const std::string &CCharacter::getTalkToMeEvent() const {
    return talk_to_me_event_;
}

int CCharacter::getGrabbedType() const {
    return grabbed_type_;
}

const CClothList &CCharacter::getClothList() const {
    return cloth_list_;
}

CClothList &CCharacter::getClothList() {
    return cloth_list_;
}

float CCharacter::getSizeScale() const {
    return size_scale_;
}

EHealthBarMode CCharacter::getHealthBarMode() const {
    return health_bar_mode_;
}

const std::string &CCharacter::getDescriptiveName() const {
    return descriptive_name_;
}

int CCharacter::getLayerActionIndex() const {
    return layer_action_index_;
}

float CCharacter::getLayerActionT() const {
    return layer_action_t_;
}

const CCharacter::SLayerAction &CCharacter::getLayerAction(int index) const {
    return layer_actions_.at(static_cast<std::size_t>(index));
}

bool CCharacter::wasRenderedOpaque() const {
    return was_rendered_opaque_;
}

const CCharacter::SCollisionCylinder &CCharacter::getCollisionCylinder() const {
    return collision_cylinder_;
}

void CCharacter::setCollisionCylinder(const SCollisionCylinder &collision_cylinder) {
    collision_cylinder_ = collision_cylinder;
}

void CCharacter::setCollisionRadius(float radius) {
    collision_cylinder_.radius = radius;
}

void CCharacter::setCollisionTop(float top) {
    collision_cylinder_.top = top;
}

float CCharacter::getGroundHeight() const {
    return ground_height_;
}

bool CCharacter::isOnGround() const {
    return on_ground_;
}

const common::CVector3f &CCharacter::getVelocity() const {
    return velocity_;
}

void CCharacter::setVelocity(const common::CVector3f &velocity) {
    velocity_ = velocity;
}

const common::CVector3f &CCharacter::getPositionDelta() const {
    return position_delta_;
}

void CCharacter::setPositionDelta(const common::CVector3f &position_delta) {
    position_delta_ = position_delta;
}

float CCharacter::getTurnAngleAccumulator() const {
    return turn_angle_accumulator_;
}

void CCharacter::setTurnAngleAccumulator(float turn_angle) {
    turn_angle_accumulator_ = turn_angle;
}

CDemonActor *CCharacter::getLastCollisionActor() const {
    return last_collision_actor_;
}

float CCharacter::getGroundProbeRadius() const {
    return ground_probe_radius_;
}

const CCharacter::SDetectionRange &CCharacter::getDetectionRange() const {
    return detection_range_;
}

void CCharacter::setGroundProbeRadius(float radius) {
    ground_probe_radius_ = radius;
}

void CCharacter::setDetectionRange(const SDetectionRange &detection_range) {
    detection_range_ = detection_range;
}

void CCharacter::setSpeechTimer(float seconds) {
    speech_timer_ = seconds;
}

float CCharacter::getSpeechTimer() const {
    return speech_timer_;
}

void CCharacter::runDownSpeech(float delta_time) {
    if (speech_timer_ <= 0.0F) {
        return;
    }
    speech_timer_ -= delta_time;
    if (speech_timer_ < 0.0F) {
        speech_timer_ = 0.0F;
        classes_.getMission().releaseSpeaker(*this);
    }
}

// A character is on the ground within a hundredth above it, the sum held at the x87's precision.
// The health bar is posted whatever the character is doing. BW1 and BW3 also go quiet only while
// the character's box is out of view, and BW3 shakes and sounds a bound character.
// deferred: the sound cooldown run down, with playSoundWithCooldown
// deferred: burning (processFire), the burn's loop sound killed when the character goes quiet,
//   with igniteBone
// deferred: the gesture played on (advanceGesture), with initGesture
// deferred: the stagger run down, with CCharacter::setStaggerAmount
// deferred: what it carries put in its hands when its ground is unknown (computePickup; it quits
//   here until then), with CCharacter::computePickup
// deferred: a hero's bar recorded at its most hit points (the decomp's status_bar.h,
//   NOCTURNE_AUTHENTIC_STATUS_BAR_WIDTH), with CGame::renderOverlay's bar widths and
//   CCharacter::processDamage
// deferred: a living character more than 32 units below the collision grid taking 9999 fall
//   damage, and the Stranger playing his splat (the decomp's hero_fall.h
//   nocturne_fall_out_of_world, NOCTURNE_AUTHENTIC_BOTTOMLESS_FALL), with
//   CCharacter::processDamage
// deferred: every character moving in a network game, drawn into the backdrop or not (the
//   decomp's NOCTURNE_AUTHENTIC_NETPLAY), with CNetGame's sessions
// nocedit 0x00429870
// nocturne 0x004259f0
// bw2 0x004244b0
bool CCharacter::processCharacter(float delta_time) {
    // How long a posted health bar shows.
    constexpr float kHealthBarTime = 2.0F;
    // How far above its ground a character still stands on it.
    constexpr float kOnGroundTolerance = 0.01F;
    runDownSpeech(delta_time);
    if (health_bar_mode_ == EHealthBarMode::kAlways) {
        classes_.getGame().setStatusDisplay(descriptive_name_, hit_points_ / max_hit_points_,
                                            kHealthBarTime);
    }
    if (render_active_) {
        return false;
    }
    if (ground_height_ == kNoFloor && isCarryingAnything()) {
        quitNotPorted("CCharacter", "computePickup");
    }
    CLocation location = getLocation();
    location.position.y = getPlatformPositionDelta().y + location.position.y;
    clearPlatformHeightDelta();
    setLocation(location);
    if (ground_height_ == kNoFloor || getStandingPlatform() != nullptr) {
        ground_height_ = cylinderGroundCheck(ground_probe_radius_, nullptr);
    }
    on_ground_ =
        common::CExtendedFloat(location.position.y) <
        common::CExtendedFloat(ground_height_) + common::CExtendedFloat(kOnGroundTolerance);
    position_delta_ = {};
    turn_angle_accumulator_ = 0.0F;
    return getStandingPlatform() != nullptr || walk_to_target_ != nullptr ||
           isAnyHeroWithinCylinder(classes_.getMission().getHeroes(), location.position,
                                   detection_range_.max, detection_range_.min);
}

// deferred: BW1-3's spectral characters, skipping the death check and met only by a laser, as
//   their body (and by BW1's and BW3's ray type 4, as their cylinder), with the spectralFlag
//   CCharacter::archive reads from BW1-3's files and setActorBool sets
// nocedit 0x0042bc20
// bw1 0x004310b0
// bw2 0x00427680
// bw3 0x00430430
ECollisionType CCharacter::getCollisionType(SCollisionInfo *collision_info) {
    if (collision_info->ray_type == ERayType::kSight ||
        getDeathState() > EDeathState::DEATH_STATE_DYING) {
        return ECollisionType::kNone;
    }
    if (collision_info->ray_type == ERayType::kShot ||
        collision_info->ray_type == ERayType::kLaser) {
        collision_info->deformable_model = &model_;
        return ECollisionType::kMesh;
    }
    collision_info->cylinder_top_y = collision_cylinder_.top * size_scale_;
    collision_info->cylinder_bottom_y = collision_cylinder_.bottom * size_scale_;
    if (collision_info->cylinder_top_y < collision_info->cylinder_bottom_y) {
        collision_info->cylinder_top_y = model_.getBoundingBox().max.y;
    }
    collision_info->cylinder_radius = collision_cylinder_.radius * size_scale_;
    return ECollisionType::kCylinder;
}

// A blow at a point in the world within `tolerance` of the character's cylinder hurts it; one
// that misses is left doing no damage.
// deferred: BW1-3's invulnerable character, never hit, with the invulnerableFlag
//   CCharacter::archive reads from BW1-3's files
// nocedit 0x0042c110
// nocturne 0x00428260
// bw1 0x00431620
// bw2 0x00427bf0
// bw3 0x004309a0
int CCharacter::checkCylinderCollisionWorld(common::CVector3f *world_point, float tolerance,
                                            SDamageInfo *damage_info) {
    SCollisionReturnInfo local;
    worldToLocalPoint(&local.position, world_point);
    if (testCylinderCollision(&local, tolerance) == 0) {
        damage_info->damage_amount = 0.0F;
        return 0;
    }
    processDamage(damage_info);
    return 1;
}

// What a blow does to a character, beyond the hit points its class takes off: its kind's harm,
// and a character whose bar shows when hurt, but for the hero this machine plays, shows it for
// five seconds. A blow that deals nothing does nothing.
// deferred: the kind's harm: an explosion blowing it apart (explode), falling apart or chopped
//   dismembering it (dismember), shattering (shatter), and a stake leaving a damage decal
//   (addDamageDecal), from the impact point when there is one, the quits naming them until then,
//   with CCharacter::explode, dismember, shatter and addDamageDecal
// deferred: electrocution staggering it 2 (3 in BW1), and BW1's and BW3's stagger ammo 0.5, with
//   what reads the stagger
// deferred: flaming ammo igniting the part hit, the quit naming it until then, with
//   CCharacter::igniteBone
// deferred: a character at no hit points dropping all it carries (dropAllCarriedObjects), the
//   quit naming it until then, with CCharacter::dropAllCarriedObjects
// deferred: BW1-3's invulnerable character running the ShotInvulnerable event instead, with the
//   invulnerableFlag CCharacter::archive reads from BW1-3's files and the events the actor classes
//   reach
// deferred: a hero's bar recorded at its most hit points (the decomp's status_bar.h,
//   NOCTURNE_AUTHENTIC_STATUS_BAR_WIDTH), with CGame::renderOverlay's bar widths
// deferred: a hero's blow on another hero in a network game zeroed (the decomp's
//   NOCTURNE_AUTHENTIC_FRIENDLY_FIRE, nocturne_net_friendly_fire_block), and the blow traced for
//   desync hunts (the decomp's NOCTURNE_AUTHENTIC_NETPLAY, nocturne_sim_trace_damage), with
//   CNetGame's sessions
// nocedit 0x0042c3c0
// nocturne 0x00428510
// bw1 0x004319e0
// bw2 0x00427fb0
// bw3 0x00430d60
void CCharacter::processDamage(SDamageInfo *damage_info) {
    // How long a hurt character's bar shows.
    constexpr float kHurtBarTime = 5.0F;
    if (damage_info->damage_amount <= 0.0F) {
        return;
    }
    switch (damage_info->damage_type) {
    case EDamageType::kExplode:
        quitNotPorted("CCharacter", "explode");
    case EDamageType::kFallApart:
    case EDamageType::kChopped:
        quitNotPorted("CCharacter", "dismember");
    case EDamageType::kShatter:
        quitNotPorted("CCharacter", "shatter");
    case EDamageType::kAttackStake:
        quitNotPorted("CCharacter", "addDamageDecal");
    default:
        break;
    }
    if (damage_info->ammo_type == EAmmoType::kFlaming) {
        quitNotPorted("CCharacter", "igniteBone");
    }
    if (0.0F < damage_info->gore_multiplier) {
        // The blow's direction is the place it lands, in the character's space, and its point the
        // way it goes.
        common::CVector3f at;
        localToWorldPoint(&at, &damage_info->impact_direction);
        const int drops = common::truncateToInt(static_cast<double>(damage_info->damage_amount) *
                                                static_cast<double>(damage_info->gore_multiplier)) +
                          1;
        classes_.getGoreEffects().spawnBloodBurst(at, damage_info->impact_point, drops,
                                                  blood_type_);
    }
    if (health_bar_mode_ == EHealthBarMode::kWhenHurt &&
        static_cast<CCharacter *>(classes_.getMission().getLocalHero()) != this) {
        classes_.getGame().setStatusDisplay(descriptive_name_, hit_points_ / max_hit_points_,
                                            kHurtBarTime);
    }
    if (!(0.0F < hit_points_)) {
        quitNotPorted("CCharacter", "dropAllCarriedObjects");
    }
}

} // namespace nocturne::core
