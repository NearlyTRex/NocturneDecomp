#include "core/actor/demonactor.h"

#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/text/ascii.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorsounds.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/actor/meleeattacktypes.h"
#include "core/actor/savetext.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/fire/fireeffects.h"
#include "core/flies/flies_functions.h"
#include "core/gore/goreeffects.h"
#include "core/path/pathmap.h"

#include <format>
#include <optional>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

constexpr int kVersion = 7;
// The version that dropped a field of view, and the one that first held the creation fields.
constexpr int kNoFovVersion = 7;
constexpr int kCreationVersion = 6;
// The box of an actor with no shape of its own.
constexpr float kDefaultHalfWidth = 4.0F;
constexpr float kDefaultHeight = 8.0F;
// In units along z: the lengths a slender actor held in the hand is swung or held out at.
constexpr float kShortestHeldOut = 1.0F;
constexpr float kShortestSwung = 2.0F;
constexpr float kLongestSwung = 6.0F;
// What a blow with an actor in the hand does: how likely it is to take a part off, and the drops
// of blood by its damage.
constexpr float kHeldActorDamage = 5.0F;
constexpr float kHeldActorDismembers = 0.2F;
constexpr float kHeldActorGore = 0.4F;

struct STag {
    std::string class_name;
    std::string actor_name;
};

// " { %s \"%[^\"]\"\n" and its end-tag twin: what is read before the first mismatch.
STag readTag(common::CTextScanner &scanner, char brace) {
    STag tag;
    scanner.skipWhitespace();
    if (!scanner.expect(brace)) {
        return tag;
    }
    tag.class_name = scanner.scanWord();
    scanner.skipWhitespace();
    if (!scanner.expect('"')) {
        return tag;
    }
    const std::optional<std::string_view> name = scanner.scanUntil('"');
    if (!name) {
        return tag;
    }
    tag.actor_name = *name;
    scanner.expect('"');
    scanner.skipWhitespace();
    return tag;
}

} // namespace

constinit const CDemonActorType CDemonActor::kType =
    makeActorType("CDemonActor", nullptr, nullptr, kVersion);

// deferred: the defaults the constructor gives the orientation's matrix, and the rendering (but
//   for the transparency) fields, with the steps that read them
// deferred: the bloody trail's timer and colour, with CGore::findBloodTypeAtPosition
// dropped: initTransformCache, SDrawnTransform's member initializers start drawn_transform_ at
//   the origin with every pass due
// nocedit 0x004088b0
// bw1 0x004085c0
// bw3 0x00408600
CDemonActor::CDemonActor(const CActor &classes)
    : sounds_(&classes.getSounds()), fire_effects_(&classes.getFireEffects()),
      gore_effects_(&classes.getGoreEffects()), set_(&classes.getSet()) {}

CDemonActor::CDemonActor() = default;

IActorSounds &CDemonActor::getSounds() const {
    if (sounds_ == nullptr) {
        common::displayErrorAndQuit(
            std::format("{} plays no sounds until its constructor is ported", actor_name_));
    }
    return *sounds_;
}

IActorSet &CDemonActor::getSet() const {
    if (set_ == nullptr) {
        common::displayErrorAndQuit(
            std::format("{} is in no set until its constructor is ported", actor_name_));
    }
    return *set_;
}

// nocedit 0x00408f60
// nocturne 0x0040a2e0
// bw1 0x00408c20
// bw2 0x00408e50
// bw3 0x00408c60
std::uint32_t CDemonActor::playSound(char *sound_name) {
    return getSounds().playActorSound(this, sound_name, location_.position);
}

// nocedit 0x00408f80
// nocturne 0x0040a300
// bw1 0x00408c40
// bw2 0x00408e70
// bw3 0x00408c80
std::uint32_t CDemonActor::playAmbientSound(char *sound_name) {
    return getSounds().playTrackedActorSound(this, sound_name, &location_.position);
}

// nocedit 0x00408fa0
// nocturne 0x0040a320
// bw1 0x00408c60
// bw2 0x00408e90
// bw3 0x00408ca0
std::uint32_t CDemonActor::playSoundWithDelay(char *sound_name, float delay) {
    return getSounds().playActorPositionalSoundWithDelay(this, sound_name, location_.position,
                                                         delay);
}

// nocedit 0x00408fd0
// nocturne 0x0040a350
// bw1 0x00408c90
// bw2 0x00408ec0
// bw3 0x00408cd0
std::uint32_t CDemonActor::playAmbientSoundWithDelay(char *sound_name, float delay) {
    return getSounds().playTrackedActorSoundWithDelay(this, sound_name, &location_.position, delay);
}

// Its sounds stay where it last was instead of following what is freed: the decomp's
// ACTOR_DELETE (actor_delete.h nocturne_actor_delete_unbind_sounds). The bullet holes in it go
// too, where the original's went on reading the freed actor's place. The original also marked
// the actor freed, for the editor build's check of actor pointers.
// nocedit 0x00408a30
// bw1 0x00408730
// bw2 0x00408930
// bw3 0x00408770
CDemonActor::~CDemonActor() {
    if (sounds_ != nullptr) {
        sounds_->unbindActorSounds(*this);
    }
    if (fire_effects_ != nullptr) {
        fire_effects_->forgetActor(*this);
    }
}

// nocedit 0x00408b90
std::string_view CDemonActor::getActorClassName() const {
    return getActorType().class_name;
}

const std::string &CDemonActor::getActorName() const {
    return actor_name_;
}

void CDemonActor::setActorName(std::string_view actor_name) {
    actor_name_ = actor_name;
}

const CLocation &CDemonActor::getLocation() const {
    return location_;
}

void CDemonActor::setLocation(const CLocation &location) {
    location_ = location;
}

const common::CVector3f &CDemonActor::getOrientation() const {
    return orientation_;
}

void CDemonActor::setOrientation(const common::CVector3f &orientation) {
    orientation_ = orientation;
}

// The original also checks the actor is one it made, which an object always is.
// deferred: clearing the blood effect timer, with CGore::findBloodTypeAtPosition, which the
//   footsteps' bloody trail starts from
// nocedit 0x00408bb0
void CDemonActor::setup() {
    updateOrientationMatrix();
    if (CPathMap *path_map = getPathMap()) {
        path_map->updateIfNeeded(location_.position, true);
    }
}

// An actor keeps no path map unless it is a hero or NPC. The original also checked the actor for
// corruption first.
// nocedit 0x004090a0
CPathMap *CDemonActor::getPathMap() {
    return nullptr;
}

// The editor build also checked the actor for corruption first; retail doesn't.
// nocedit 0x00409fb0
// bw1 0x00409cc0
// bw2 0x00409e70
// bw3 0x00409d00
void CDemonActor::setPositionAndOrientation(common::CVector3f *new_position,
                                            common::CVector3f *new_orientation) {
    location_.position = *new_position;
    orientation_ = *new_orientation;
    updateOrientationMatrix();
}

// nocedit 0x00408c10
void CDemonActor::updateOrientationMatrix() {
    orientation_ = {.x = normalizeAngleToPi(orientation_.x),
                    .y = normalizeAngleToPi(orientation_.y),
                    .z = normalizeAngleToPi(orientation_.z)};
    orientation_matrix_.buildRotationMatrix(orientation_);
}

// nocedit 0x00408e80
// bw1 0x00408ac0
// bw2 0x00408cf0
// bw3 0x00408b00
common::CVector3f *CDemonActor::transformVector(common::CVector3f *output,
                                                common::CVector3f *input) {
    *output = orientation_matrix_.transformVector(*input);
    return output;
}

// nocedit 0x00408ea0
// nocturne 0x0040a220
// bw1 0x00408b00
// bw2 0x00408d30
// bw3 0x00408b40
common::CVector3f *CDemonActor::inverseTransformVector(common::CVector3f *output_vector,
                                                       common::CVector3f *input_vector) {
    *output_vector = orientation_matrix_.transformVectorTranspose(*input_vector);
    return output_vector;
}

const common::CMatrix3x3f &CDemonActor::getOrientationMatrix() const {
    return orientation_matrix_;
}

// An actor with no shape of its own takes up a box eight across and eight high, standing on its
// feet.
// nocedit 0x00408c70
// bw1 0x00408910
// bw2 0x00408b40
// bw3 0x00408950
CBoundingBox3D *CDemonActor::getBoundingBox(CBoundingBox3D *out_box) {
    *out_box = {.min = {.x = -kDefaultHalfWidth, .y = 0.0F, .z = -kDefaultHalfWidth},
                .max = {.x = kDefaultHalfWidth, .y = kDefaultHeight, .z = kDefaultHalfWidth}};
    return out_box;
}

// The original checked the actor's pointers here in its debug builds.
// nocedit 0x004098c0
// bw1 0x004096a0
// bw2 0x00409850
// bw3 0x004096e0
void CDemonActor::updateCollisionData(CDemonSet & /*set*/) {}

// An actor with nothing of its own to do in a frame does nothing. nocedit checked the actor's
// pointers here; retail's are empty.
// nocedit 0x00408a80
// bw1 0x00408760
// bw2 0x00408980
// bw3 0x004087a0
void CDemonActor::process(float /*delta_time*/) {}

// Most actors draw nothing opaque or tinted, and say so. Retail's are empty; nocedit's checked the
// actor's pointers.
// nocedit 0x00408aa0
int CDemonActor::renderOpaque(const SActorRenderOwners & /*owners*/) {
    return 0;
}

// nocedit 0x00408ac0
// bw1 0x00408790
// bw2 0x004089b0
// bw3 0x004087d0
int CDemonActor::renderTransparent(const SActorRenderOwners & /*owners*/) {
    return 0;
}

// Most actors have no background. Retail's is empty; nocedit's checked the actor's pointers.
// nocedit 0x00408ae0
// bw1 0x004087a0
// bw2 0x004089c0
// bw3 0x004087e0
void CDemonActor::renderBackground(int /*layer_flag*/, const SActorRenderOwners & /*owners*/) {}

// Most actors can't be picked up. Retail's is a bare 0; nocedit's checked the actor's pointers.
// nocedit 0x00409000
int CDemonActor::canPickup(CDemonActor * /*picker*/) {
    return 0;
}

// Only characters move. Retail's is a bare 0; nocedit's checked the actor's pointers.
// nocedit 0x00409f20
int CDemonActor::isInMotion() {
    return 0;
}

// None: an actor has points to aim at only as its class gives them. The editor build checked the
// actor for corruption first (doCheckForInvalidPointers); retail doesn't.
// nocedit 0x004098e0
int CDemonActor::getTargetPoints(common::CVector3f * /*out_points_array*/) {
    return 0;
}

// Only the classes a bullet marks, doors and platforms among them, say otherwise.
// nocedit 0x004098a0
int CDemonActor::allowBulletHoles() {
    return 0;
}

// nocedit 0x0040c720
// bw1 0x0040c5a0
// bw2 0x0040c890
// bw3 0x0040c7e0
int CDemonActor::shouldIgnoreForTargeting() {
    return 0;
}

// nocedit 0x00408ec0
// bw1 0x00408b40
// bw2 0x00408d70
// bw3 0x00408b80
common::CVector3f *CDemonActor::localToWorldPoint(common::CVector3f *output_world_point,
                                                  common::CVector3f *input_local_point) {
    const common::CVector3f turned = orientation_matrix_.transformVector(*input_local_point);
    *output_world_point = {.x = turned.x + location_.position.x,
                           .y = turned.y + location_.position.y,
                           .z = turned.z + location_.position.z};
    return output_world_point;
}

// nocedit 0x00408f10
// bw1 0x00408bb0
// bw2 0x00408de0
// bw3 0x00408bf0
common::CVector3f *CDemonActor::worldToLocalPoint(common::CVector3f *output_local_point,
                                                  common::CVector3f *input_world_point) {
    const common::CVector3f moved{.x = input_world_point->x - location_.position.x,
                                  .y = input_world_point->y - location_.position.y,
                                  .z = input_world_point->z - location_.position.z};
    *output_local_point = orientation_matrix_.transformVectorTranspose(moved);
    return output_local_point;
}

// Whether a point in the actor's space is within `tolerance` of the cylinder a body meets it as:
// between its bottom and top, and no further from its axis than its radius. An actor met any
// other way is never inside.
// nocedit 0x004090c0
// nocturne 0x0040a390
// bw1 0x00408cd0
// bw2 0x00408f00
// bw3 0x00408d10
int CDemonActor::testCylinderCollision(SCollisionReturnInfo *collision_info, float tolerance) {
    SCollisionInfo cylinder;
    if (getCollisionType(&cylinder) != ECollisionType::kCylinder) {
        return 0;
    }
    const common::CExtendedFloat reach(tolerance);
    const common::CVector3f &point = collision_info->position;
    const common::CExtendedFloat height(point.y);
    if (!(common::CExtendedFloat(cylinder.cylinder_bottom_y) - reach <= height &&
          height <= common::CExtendedFloat(cylinder.cylinder_top_y) + reach)) {
        return 0;
    }
    const common::CExtendedFloat radius = common::CExtendedFloat(cylinder.cylinder_radius) + reach;
    const common::CExtendedFloat across(point.x);
    const common::CExtendedFloat depth(point.z);
    return static_cast<int>((across * across) + (depth * depth) <= radius * radius);
}

EActorLifecycleState CDemonActor::getLifecycleState() const {
    return lifecycle_state_;
}

void CDemonActor::setLifecycleState(EActorLifecycleState lifecycle_state) {
    lifecycle_state_ = lifecycle_state;
}

float CDemonActor::getCreateProbability() const {
    return create_probability_;
}

const std::string &CDemonActor::getCreateEvent() const {
    return create_event_;
}

bool CDemonActor::isTransparent() const {
    return transparent_;
}

void CDemonActor::setTransparent(bool transparent) {
    transparent_ = transparent;
}

bool CDemonActor::isRenderable() const {
    return renderable_;
}

void CDemonActor::setRenderable(bool renderable) {
    renderable_ = renderable;
}

bool CDemonActor::isCollisionDisabled() const {
    return collision_disabled_;
}

void CDemonActor::setCollisionDisabled(bool collision_disabled) {
    collision_disabled_ = collision_disabled;
}

const SDrawnTransform &CDemonActor::getDrawnTransform() const {
    return drawn_transform_;
}

void CDemonActor::setDrawnTransform(const SDrawnTransform &drawn_transform) {
    drawn_transform_ = drawn_transform;
}

const common::CVector3i &CDemonActor::getScale() const {
    return scale_;
}

void CDemonActor::setScale(const common::CVector3i &scale) {
    scale_ = scale;
}

int CDemonActor::getProcessOrder() const {
    return process_order_;
}

void CDemonActor::setProcessOrder(int process_order) {
    process_order_ = process_order;
}

int CDemonActor::getListIndex() const {
    return list_index_;
}

void CDemonActor::setListIndex(int list_index) {
    list_index_ = list_index;
}

bool CDemonActor::isProcessDisabled() const {
    return process_disabled_;
}

void CDemonActor::setProcessDisabled(bool process_disabled) {
    process_disabled_ = process_disabled;
}

// Files before version 7 held a field of view, which is read and dropped.
// nocedit 0x0040c1c0
void CDemonActor::archive(CActorArchive &actor_archive) {
    actor_archive.archiveLocation(location_, "location");
    actor_archive.archiveOrientation(orientation_, "orient");
    const int saved_version = actor_archive.getSavedVersion(kType);
    if (saved_version < kNoFovVersion) {
        float field_of_view = 0.0F;
        actor_archive.archiveFloat(field_of_view, "fov");
    }
    if (saved_version < kCreationVersion) {
        return;
    }
    actor_archive.archiveEnum(lifecycle_state_, "wasCreated");
    actor_archive.archiveFloat(create_probability_, "createProb");
    actor_archive.archiveString(create_event_, "createEvent");
}

// The original also quit on an error writing its file, which writing text can't have.
// dropped: syncActorTypeIDs, CActorArchive::getSavedVersion answers each class's latest version
//   while writing
// nocedit 0x0040af30
// bw1 0x0040adb0
// bw2 0x0040b0a0
// bw3 0x0040aff0
void CDemonActor::save(CSaveText &save, const SActorArchiveOwners &owners) {
    const std::string_view class_name = getActorClassName();
    if (actor_name_.empty()) {
        common::displayErrorAndQuit(std::format(
            "CDemonActor::save - tried to save actor of class {} with no name", class_name));
    }
    save.write(std::format("{}{{ {} \"{}\"\n", save.getPrefix(), class_name, actor_name_));
    save.indent(1);
    CActorArchive actor_archive(save, *this, owners);
    archive(actor_archive);
    save.indent(-1);
    save.write(std::format("{}}} {} \"{}\"\n", save.getPrefix(), class_name, actor_name_));
}

// The original also quit on a read error after the end tag, which text in memory can't have.
// nocedit 0x0040b050
void CDemonActor::load(common::CTextScanner &scanner, const SActorArchiveOwners &owners) {
    const std::string_view class_name = getActorClassName();
    const STag start = readTag(scanner, '{');
    if (!common::equalsIgnoringAsciiCase(class_name, start.class_name)) {
        common::displayErrorAndQuit(
            std::format("Start of actor file tag mismatch for class {}", class_name));
    }
    actor_name_ = start.actor_name;
    CActorArchive actor_archive(scanner, *this, owners);
    archive(actor_archive);
    const STag end = readTag(scanner, '}');
    if (!common::equalsIgnoringAsciiCase(class_name, end.class_name) ||
        !common::equalsIgnoringAsciiCase(actor_name_, end.actor_name)) {
        common::displayErrorAndQuit(std::format(
            "End of actor file tag mismatch for class {} name \"{}\"", class_name, actor_name_));
    }
}

// By its bounds: under a unit across both ways and longer along z than either, it is swung when
// 2 to 6 units long and held out when 1 to 2. The editor build also checked the actor for
// corruption first; retail doesn't.
// deferred: BW1 and BW3's, which also hold out an actor 0.7 to 2 units along each axis, with
//   BW1 and BW3's hand-held actors
// nocedit 0x0040a0f0
// nocturne 0x0040b200
// bw2 0x00409f20
int CDemonActor::getAllowedMeleeAttackTypes() {
    CBoundingBox3D box;
    const CBoundingBox3D &bounds = *getBoundingBox(&box);
    const float width = bounds.max.x - bounds.min.x;
    const float height = bounds.max.y - bounds.min.y;
    const float length = bounds.max.z - bounds.min.z;
    const bool slender = width < 1.0F && height < 1.0F && length > width && length > height;
    if (!slender) {
        return 0;
    }
    int types = 0;
    if (length > kShortestSwung && length < kLongestSwung) {
        types |= kSwingAttack;
    }
    if (length > kShortestHeldOut && length < kShortestSwung) {
        types |= kHeldOutAttack;
    }
    return types;
}

// The editor build also checked the actor for corruption; retail doesn't.
// nocedit 0x0040abc0
// nocturne 0x0040bca0
// bw1 0x0040aa60
// bw2 0x0040ad50
// bw3 0x0040aca0
void CDemonActor::fillAttackDamageInfo(int /*attack_flags*/, SDamageInfo *out_damage_info,
                                       CDemonActor * /*victim*/) {
    out_damage_info->damage_amount = kHeldActorDamage;
    out_damage_info->damage_type = EDamageType::kAttackBlade;
    out_damage_info->dismember_prob = kHeldActorDismembers;
    out_damage_info->gore_multiplier = kHeldActorGore;
    out_damage_info->attacker = this;
    out_damage_info->wielder = getCarrier();
}

// The editor build also checked the actor for corruption; retail doesn't.
// nocedit 0x0040a010
// nocturne 0x0040b1a0
// bw1 0x00409d10
// bw2 0x00409ec0
// bw3 0x00409d50
void CDemonActor::onPickup(CDemonActor * /*owner*/) {}

// The editor build also checked the actor for corruption; retail doesn't.
// nocedit 0x00409020
void CDemonActor::pickup(CDemonActor * /*carrier*/) {}

// The editor build also checked the actor for corruption; retail doesn't.
// nocedit 0x00409040
void CDemonActor::onDropped(common::CVector3f * /*drop_position*/) {}

// The editor build also checked the actor for corruption; retail doesn't.
// nocedit 0x00409060
CDemonActor *CDemonActor::getCarrier() {
    return nullptr;
}

// Most actors don't answer the action button.
// nocedit 0x00409f40
// nocturne 0x0040b110
// bw2 0x00409e30
float CDemonActor::evaluateTriggerCondition(CDemonActor * /*querying_actor*/,
                                            common::CVector3f * /*query_position*/) {
    return -1.0F;
}

// nocedit 0x00409f60
// nocturne 0x0040b120
// bw2 0x00409e40
int CDemonActor::processActionButton() {
    common::displayErrorAndQuit(
        "CDemonActor::processActionButton - should never be called for this base class!");
}

// The editor build also checked the actor for corruption; retail doesn't.
// dropped: doCheckForInvalidPointers, that check
// nocedit 0x00409e70
// nocturne 0x0040b090
// bw1 0x00409c00
// bw2 0x00409db0
// bw3 0x00409c40
void CDemonActor::spawnFlies(int fly_count, float flies_per_minute) {
    if (findFliesByFollowActor(getSet(), *this) == nullptr) {
        gore_effects_->spawnFliesOnActor(*this, fly_count, flies_per_minute);
    }
}

} // namespace nocturne::core
