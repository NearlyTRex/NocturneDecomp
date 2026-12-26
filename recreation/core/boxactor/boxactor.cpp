#include "core/boxactor/boxactor.h"

#include "common/math/extendedfloat.h"
#include "common/math/fixed.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/actorset.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/box/actorphysicsbox.h"
#include "core/box/boundingbox3d.h"
#include "core/box/box.h"
#include "core/charactr/damageinfo.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/set/demonset.h"
#include "engine/drender/demonrenderer.h"
#include "sound/sndmain/sampleinfo.h"
#include "sound/sndmain/sfxplayer.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <numbers>
#include <span>
#include <string>
#include <utility>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 15;
// The versions that first held each field after the carrier.
constexpr int kPushVersion = 2;
constexpr int kGroundVersion = 3;
constexpr int kSimBoxVersion = 4;
constexpr int kShadowVersion = 5;
constexpr int kCollisionVersion = 6;
// Before this version a box could only be carried or not.
constexpr int kPickupTypeVersion = 7;
constexpr int kTransparentVersion = 8;
// The one version with a name for the editor, which nothing reads.
constexpr int kDescriptiveNameVersion = 9;
constexpr int kConstrainVersion = 11;
constexpr int kUseEventVersion = 12;
constexpr int kMeleeVersion = 13;
constexpr int kPushSoundVersion = 14;
constexpr int kBlockDirectorVersion = 15;
// BW1's and BW2's, which Nocturne never wrote.
constexpr int kPanelOrientationVersion = 16;
// The renderer's alpha for drawing fully opaque.
constexpr int kOpaqueAlpha = 0xffff;
// A box still to be set up from its model when the mission starts.
constexpr int kBoxToSetUp = -1;
// A revolution a minute in radians a second.
constexpr float kRadiansPerSecondPerRpm = static_cast<float>(std::numbers::pi / 30.0);

} // namespace

// The record CLightActor's file also registers is CLightActor's own.
// nocedit 0x00421650
constinit const CDemonActorType CBoxActor::kType =
    makeActorType("CBoxActor", &CDemonActor::kType, &CBoxActor::create, kVersion);

// nocedit 0x00421700
CBoxActor::CBoxActor(CActor &classes)
    : CDemonActor(classes), classes_(classes), model_(classes.getKeyFramedModels()) {
    model_.setModelName("question.kfm");
    physics_box_.setValidity(kBoxToSetUp);
}

// nocedit 0x00423670
// bw2 0x0041d830
CBoxActor::~CBoxActor() = default;

// nocedit 0x004216f0
const CDemonActorType &CBoxActor::getActorType() const {
    return kType;
}

// nocedit 0x004216c0
// bw1 0x00421c70
// bw2 0x0041bd00
// bw3 0x0041efb0
std::unique_ptr<CDemonActor> CBoxActor::create(CActor &classes) {
    return std::make_unique<CBoxActor>(classes);
}

// Nocturne's version 15 is written; BW1's and BW2's 16 is read too, with the box's turn in the item
// panels.
// deferred: BW3's fade time and fade event, versions 17 and 18, and a box once carried taken into
//   the inventory instead, with BW3's box fading
// nocedit 0x00422060
// bw1 0x00422760
// bw2 0x0041c7f0
void CBoxActor::archive(CActorArchive &actor_archive) {
    CDemonActor::archive(actor_archive);
    actor_archive.archiveKeyframedModelInstance(model_, "modelName");
    actor_archive.archiveFloat(weight_in_pounds_, "weightInPounds");
    actor_archive.archiveFloat(fps_, "fps");
    actor_archive.archiveVector(rpm_, "rpm");
    actor_archive.archiveString(loop_wav_name_, "loopWavName");
    actor_archive.archiveString(collision_wav_name_, "collisionWavName");
    const int version = actor_archive.getSavedVersion(kType);
    if (version < kPickupTypeVersion) {
        bool can_be_carried = false;
        actor_archive.archiveFlag(can_be_carried, "canBeCarried");
        pickup_type_ = can_be_carried ? EBoxPickupType::kCarry : EBoxPickupType::kCant;
    } else {
        actor_archive.archiveEnum(pickup_type_, "pickupType");
    }
    actor_archive.archiveActor(carrier_, "carriedByActor");
    if (version >= kPushVersion) {
        actor_archive.archiveFlag(can_be_pushed_, "canBePushed");
        actor_archive.archiveActor(pushed_by_, "pushedByActor");
    }
    if (version >= kGroundVersion) {
        actor_archive.archiveEnum(ground_type_, "groundType");
    }
    if (version >= kSimBoxVersion) {
        actor_archive.archiveBox(physics_box_, "simBox");
    } else {
        physics_box_.setValidity(kBoxToSetUp);
    }
    if (version >= kShadowVersion) {
        actor_archive.archiveFlag(plot_in_shadow_, "plotInShadowFlag");
    } else {
        plot_in_shadow_ = true;
    }
    if (version >= kCollisionVersion) {
        actor_archive.archiveFlag(collision_enabled_, "collisionFlag");
    } else {
        collision_enabled_ = true;
    }
    if (version >= kTransparentVersion) {
        bool transparent = isTransparent();
        actor_archive.archiveFlag(transparent, "isTransparent");
        setTransparent(transparent);
        actor_archive.archiveFlag(dont_use_normals_, "dontUseNormals");
    }
    if (version == kDescriptiveNameVersion) {
        std::string descriptive_name;
        actor_archive.archiveString(descriptive_name, "descriptiveName");
    }
    if (version >= kConstrainVersion) {
        actor_archive.archiveActor(constrain_extents_actor_, "constrainExtentsActor");
    }
    if (version >= kUseEventVersion) {
        actor_archive.archiveString(use_event_, "useEvent");
    }
    if (version >= kMeleeVersion) {
        actor_archive.archiveInteger(allowed_melee_attack_types_, "allowedMeleeAttackTypes");
    }
    if (version >= kPushSoundVersion) {
        actor_archive.archiveString(push_sound_, "pushSound");
    }
    if (version >= kBlockDirectorVersion) {
        actor_archive.archiveFlag(block_virtual_director_, "blockVirtualDirectorFlag");
    }
    if (version >= kPanelOrientationVersion) {
        actor_archive.archiveOrientation(panel_orientation_, "camOrient");
    }
}

// Met only while it collides and nothing carries it, as its model's exact triangles when it has
// them.
// nocedit 0x00422340
// nocturne 0x0041ef40
// bw1 0x00422a60
// bw2 0x0041caf0
// bw3 0x0041fed0
ECollisionType CBoxActor::getCollisionType(SCollisionInfo *collision_info) {
    if (!collision_enabled_ || carrier_ != nullptr) {
        return ECollisionType::kNone;
    }
    if (!model_.getModelPtr().getCollisionTriangles().empty()) {
        collision_info->keyframed_model = &model_;
    }
    return ECollisionType::kMesh;
}

const common::CVector3f &CBoxActor::getPanelOrientation() const {
    return panel_orientation_;
}

// The frame is still the first here, so only a model with no frames moves it: to -1.
// nocedit 0x00421830
void CBoxActor::setup() {
    CDemonActor::setup();
    push_sfx_handle_ = 0;
    const int frame_count = model_.preCache().getFrameCount();
    anim_frame_ = std::min(anim_frame_, static_cast<float>(frame_count - 1));
    if (physics_box_.getValidity() < 0) {
        setupPhysicsBox();
    }
}

// The original also checked the actor hadn't been deleted, and left a box whose model wasn't
// found yet to set up later; finding its model is fatal here before that.
// nocedit 0x004218d0
// bw1 0x00421e80
// bw2 0x0041bf10
// bw3 0x0041f1e0
void CBoxActor::setupPhysicsBox() {
    physics_box_.setValidity(0);
    if (!(weight_in_pounds_ > 0.0F)) {
        return;
    }
    CBoundingBox3D bounds;
    getBoundingBox(&bounds);
    setupPhysicsBoxAround(physics_box_, *this, bounds, weight_in_pounds_);
}

// The frame moves on, the box turns and its loop plays on. A box nobody carries that has weight
// then moves with its physics. BW1-3 store z's turn as a float before scaling it, which is less
// exact; every game keeps nocedit's.
// deferred: BW3's fade, started once its fade event's condition holds and its timer run down
//   each frame, with BW3's box fading
// nocedit 0x004219e0
// bw1 0x00422000
// bw2 0x0041c090
void CBoxActor::process(float delta_time) {
    advanceFrame();
    spin(delta_time);
    keepLoopPlaying();
    if (carrier_ == nullptr && weight_in_pounds_ > 0.0F) {
        fall(delta_time);
    }
}

// The box moves with its physics, turned as the physics box is and placed so its frame's centre
// sits at the box's. Faster than three units a second, it harms whoever lies between where it was
// and where it is, by its speed times its weight times 0.2.
void CBoxActor::fall(float delta_time) {
    CLocation location = getLocation();
    const common::CVector3f was = location.position;
    physics_box_.process(delta_time, classes_.getSet().getGeometry());
    setOrientation(physics_box_.getOrientation());
    updateOrientationMatrix();
    CBoundingBox3D bounds;
    getBoundingBox(&bounds);
    constexpr float kHalf = 0.5F;
    common::CVector3f off_centre{.x = -((bounds.min.x + bounds.max.x) * kHalf),
                                 .y = -((bounds.min.y + bounds.max.y) * kHalf),
                                 .z = -((bounds.min.z + bounds.max.z) * kHalf)};
    common::CVector3f centre_offset;
    transformVector(&centre_offset, &off_centre);
    const common::CVector3f &centre = physics_box_.getPosition();
    location.position = {.x = centre.x + centre_offset.x,
                         .y = centre.y + centre_offset.y,
                         .z = centre.z + centre_offset.z};
    setLocation(location);
    const common::CVector3f &velocity = physics_box_.getLinearVelocity();
    const auto x = static_cast<double>(velocity.x);
    const auto y = static_cast<double>(velocity.y);
    const auto z = static_cast<double>(velocity.z);
    const double speed = std::sqrt((z * z) + (x * x) + (y * y));
    constexpr double kHarmfulSpeed = 3.0;
    if (!(speed > kHarmfulSpeed)) {
        return;
    }
    constexpr float kHarmShare = 0.2F;
    SDamageInfo blow;
    blow.damage_amount = static_cast<float>(speed * weight_in_pounds_ * kHarmShare);
    blow.attacker = this;
    blow.wielder = this;
    classes_.getSet().notifyDamageListeners(was, location.position, blow);
}

// A loop that has stopped starts again at a random point in its sample. Whether it still plays
// differs between machines, so the point is drawn off the CRT's stream, not the sim's.
void CBoxActor::keepLoopPlaying() {
    sound::ISfxPlayer &sfx = classes_.getSfx();
    if (loop_wav_name_.empty() || sfx.isSfxPlaying(loop_sfx_handle_)) {
        return;
    }
    sfx.pushSfxOptions();
    sfx.setNextSfxTriggerTime(static_cast<double>(classes_.getCosmeticFloatFromRange(0.0F, 1.0F)),
                              sound::EPlaybackPosType::Relative);
    loop_sfx_handle_ = playSound(loop_wav_name_.data());
    sfx.popSfxOptions();
}

// The frame moves on by the rate each frame, not each second, and wraps within the model's frames.
// The whole frame is taken from the sum before it is stored as a float. The original divided by
// the frame count, which faults for a model with none; that model's frame is left where it is.
void CBoxActor::advanceFrame() {
    using common::CExtendedFloat;
    const int frame_count = model_.getModelPtr().getFrameCount();
    const CExtendedFloat moved = CExtendedFloat(fps_) + CExtendedFloat(anim_frame_);
    anim_frame_ = moved.toFloat();
    if (frame_count <= 0) {
        return;
    }
    const std::int32_t whole = common::truncateToInt(std::floor(moved.toDouble()));
    const float fraction = (CExtendedFloat(anim_frame_) - CExtendedFloat(whole)).toFloat();
    const std::int32_t wrapped =
        whole >= 0 ? whole % frame_count
                   : frame_count - (common::wrappingSubtract(0, whole) % frame_count);
    anim_frame_ = (CExtendedFloat(wrapped) + CExtendedFloat(fraction)).toFloat();
    if (!(static_cast<double>(frame_count) > anim_frame_)) {
        anim_frame_ = 0.0F;
    }
}

// The x and y turns are stored as floats at each step; z's turn so far is kept at the x87's
// precision until it is scaled.
void CBoxActor::spin(float delta_time) {
    using common::CExtendedFloat;
    common::CVector3f orientation = getOrientation();
    orientation.x += (rpm_.x * delta_time) * kRadiansPerSecondPerRpm;
    orientation.y += (rpm_.y * delta_time) * kRadiansPerSecondPerRpm;
    orientation.z += (CExtendedFloat(static_cast<double>(rpm_.z) * delta_time) *
                      CExtendedFloat(kRadiansPerSecondPerRpm))
                         .toFloat();
    orientation.x = normalizeAngleToPi(orientation.x);
    orientation.y = normalizeAngleToPi(orientation.y);
    orientation.z = normalizeAngleToPi(orientation.z);
    setOrientation(orientation);
}

// The frame is rounded to the nearest and kept within the model's. The original read past the
// last frame when the frame rounded up to the count, and before the first for a model with none,
// which has no bounds here.
// nocedit 0x00421fe0
// bw1 0x00422700
// bw2 0x0041c790
// bw3 0x0041fb30
CBoundingBox3D *CBoxActor::getBoundingBox(CBoundingBox3D *out_box) {
    const std::span<const CBoundingBox3D> bounds = model_.getModelPtr().getFrameBounds();
    if (bounds.empty()) {
        *out_box = {};
        return out_box;
    }
    const auto last = static_cast<long>(bounds.size()) - 1;
    const long frame = std::clamp(std::lrint(anim_frame_), 0L, last);
    *out_box = bounds[static_cast<std::size_t>(frame)];
    return out_box;
}

// A box with a model is drawn at its frame: with the opaque actors unless it is transparent, and
// into the shadow pass unless it is kept out of it. Says whether its box was visible.
// nocedit 0x00421e00
// bw1 0x004224f0
// bw2 0x0041c580
// bw3 0x0041f8e0
int CBoxActor::renderOpaque(const SActorRenderOwners &owners) {
    const bool shadow_pass = owners.renderer.isShadowPass() != 0;
    if (model_.getModelPtr().getPolygons().empty() || (!shadow_pass && isTransparent()) ||
        (shadow_pass && !plot_in_shadow_)) {
        return 0;
    }
    return static_cast<int>(renderModelIfBoxVisible(model_, anim_frame_, owners));
}

// With the transparent actors, a box with a model is drawn at its frame, fully opaque, lit
// without its normals while it is set not to use them.
// deferred: bw3's fade, its alpha as far through the fade as its timer is, with BW3's fade_timer,
//   fade_time and fade_alpha fields
// nocedit 0x00421ef0
// bw1 0x00422600
// bw2 0x0041c690
int CBoxActor::renderTransparent(const SActorRenderOwners &owners) {
    if (model_.getModelPtr().getPolygons().empty()) {
        return 0;
    }
    static_cast<void>(owners.renderer.setRenderAlpha(kOpaqueAlpha));
    if (dont_use_normals_) {
        owners.set.setDisableDirectionalLighting(true);
    }
    const bool drawn = renderModelIfBoxVisible(model_, anim_frame_, owners);
    if (dont_use_normals_) {
        owners.set.setDisableDirectionalLighting(false);
    }
    return static_cast<int>(drawn);
}

// nocedit 0x00422330
int CBoxActor::getBlockVirtualDirectorFlag() {
    return block_virtual_director_ ? 1 : 0;
}

// nocedit 0x00422560
EGroundType CBoxActor::getGroundType() {
    return ground_type_;
}

// nocedit 0x004226d0
int CBoxActor::getAllowedMeleeAttackTypes() {
    return allowed_melee_attack_types_;
}

// nocedit 0x004224b0
int CBoxActor::canPickup(CDemonActor *picker) {
    if (pickup_type_ != EBoxPickupType::kCarry && !isOfClass(picker, "CHero")) {
        return 0;
    }
    return std::to_underlying(pickup_type_);
}

// nocedit 0x004224e0
void CBoxActor::pickup(CDemonActor *carrier) {
    carrier_ = carrier;
}

// nocedit 0x00422550
CDemonActor *CBoxActor::getCarrier() {
    return carrier_;
}

const CKeyFramedModelInstance &CBoxActor::getModel() const {
    return model_;
}

CKeyFramedModelInstance &CBoxActor::getModel() {
    return model_;
}

float CBoxActor::getWeightInPounds() const {
    return weight_in_pounds_;
}

float CBoxActor::getFps() const {
    return fps_;
}

float CBoxActor::getAnimFrame() const {
    return anim_frame_;
}

const common::CVector3f &CBoxActor::getRpm() const {
    return rpm_;
}

const std::string &CBoxActor::getLoopWavName() const {
    return loop_wav_name_;
}

const std::string &CBoxActor::getCollisionWavName() const {
    return collision_wav_name_;
}

EBoxPickupType CBoxActor::getPickupType() const {
    return pickup_type_;
}

bool CBoxActor::canBePushed() const {
    return can_be_pushed_;
}

CDemonActor *CBoxActor::getPushedBy() const {
    return pushed_by_;
}

// Part of CHero::tryPushNearbyBox in the original.
void CBoxActor::startPush(CDemonActor &pusher) {
    pushed_by_ = &pusher;
    push_sfx_handle_ = playAmbientSound(push_sound_.data());
}

const CBox &CBoxActor::getPhysicsBox() const {
    return physics_box_;
}

bool CBoxActor::isPlottedInShadow() const {
    return plot_in_shadow_;
}

bool CBoxActor::isCollisionEnabled() const {
    return collision_enabled_;
}

bool CBoxActor::isDrawnWithoutNormals() const {
    return dont_use_normals_;
}

CDemonActor *CBoxActor::getConstrainExtentsActor() const {
    return constrain_extents_actor_;
}

const std::string &CBoxActor::getUseEvent() const {
    return use_event_;
}

const std::string &CBoxActor::getPushSound() const {
    return push_sound_;
}

} // namespace nocturne::core
