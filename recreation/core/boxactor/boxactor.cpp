#include "core/boxactor/boxactor.h"

#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/demonactortype.h"
#include "core/box/actorphysicsbox.h"
#include "core/box/boundingbox3d.h"
#include "core/box/box.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "engine/drender/demonrenderer.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <memory>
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

} // namespace

// The record CLightActor's file also registers is CLightActor's own.
// nocedit 0x00421650
constinit const CDemonActorType CBoxActor::kType =
    makeActorType("CBoxActor", &CDemonActor::kType, &CBoxActor::create, kVersion);

// deferred: the looping sound's handle, with CBoxActor::process
// nocedit 0x00421700
CBoxActor::CBoxActor(CActor &classes) : model_(classes.getKeyFramedModels()) {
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

const common::CVector3f &CBoxActor::getPanelOrientation() const {
    return panel_orientation_;
}

// The frame is still the first here, so only a model with no frames moves it: to -1.
// deferred: no looping sound playing yet, with CBoxActor::process
// nocedit 0x00421830
void CBoxActor::setup() {
    CDemonActor::setup();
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

// With the transparent actors, a box with a model is drawn at its frame, fully opaque.
// deferred: lighting without the directional light while dont_use_normals is set, with
//   CDemonSet's disable_directional_lighting and the lighting lightVerticies does under it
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
    return static_cast<int>(renderModelIfBoxVisible(model_, anim_frame_, owners));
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
