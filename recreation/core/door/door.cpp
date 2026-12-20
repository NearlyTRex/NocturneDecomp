#include "core/door/door.h"

#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/actorset.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/box/boundingbox3d.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/event/eventconditions.h"
#include "core/event/rulelist.h"
#include "core/location.h"
#include "core/oneshotstate.h"
#include "core/set/demonset.h"
#include "engine/drender/demonrenderer.h"

#include <cmath>
#include <format>
#include <memory>
#include <string>
#include <string_view>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 11;
// The versions that first held each field after the speeds.
constexpr int kGroundVersion = 2;
constexpr int kTriggerEventVersion = 3;
constexpr int kOneShotVersion = 4;
// From this version to the rules', one event the script ran to open the door.
constexpr int kScriptOpenEventVersion = 5;
constexpr int kBlockDirectorVersion = 6;
constexpr int kOpenRulesVersion = 7;
constexpr int kShadowBoxVersion = 8;
constexpr int kAllowedSidesVersion = 9;
constexpr int kBulletHolesVersion = 10;
constexpr int kLockedSoundVersion = 11;
// What an old door's one script event became: a rule that always holds.
constexpr std::string_view kAlwaysCondition = "true";
// A param of 1 swings or tilts a door a quarter turn, as the float the original multiplies by.
constexpr float kQuarterTurn = 1.57079632675F;
// How high up the door it is reached for, and how far in from a swinging door's far edge.
constexpr float kReachHeight = 3.5F;
constexpr float kReachInset = 0.3F;

// How far the time moves a door that moves the whole of its travel in the seconds, at the x87's
// precision.
common::CExtendedFloat travelStep(float delta_time, float travel, float seconds) {
    return (common::CExtendedFloat(delta_time) * common::CExtendedFloat(travel)) /
           common::CExtendedFloat(seconds);
}

} // namespace

// nocedit 0x0047fa60
constinit const CDemonActorType CDoor::kType =
    makeActorType("CDoor", &CDemonActor::kType, &CDoor::create, kVersion);

// nocedit 0x0047fad0
CDoor::CDoor(CActor &classes)
    : CDemonActor(classes), classes_(classes), model_(classes.getKeyFramedModels()) {
    model_.setModelName("churchd01.kfm");
}

// nocedit 0x0047fc70
void CDoor::setup() {
    model_.preCache();
    CDemonActor::setup();
    if (open_event_ == kDefaultOpenEvent) {
        open_event_ = std::format("{}Open", getActorName());
    }
    if (close_event_ == kDefaultCloseEvent) {
        close_event_ = std::format("{}Close", getActorName());
    }
}

// nocedit 0x00481670
CDoor::~CDoor() = default;

// A swinging door's angle is worked out at the x87's precision and stored.
// nocedit 0x0047fd20
void CDoor::reposition() {
    CBoundingBox3D box;
    getBoundingBox(&box);
    CLocation location = getLocation();
    common::CVector3f orientation = getOrientation();
    common::CVector3f reach;
    switch (door_type_) {
    case EDoorType::kSwing: {
        location.position = original_position_;
        setLocation(location);
        const common::CExtendedFloat turn =
            common::CExtendedFloat(param_) * common::CExtendedFloat(kQuarterTurn);
        const common::CExtendedFloat closed(original_orientation_.y);
        orientation = {
            .x = 0.0F,
            .y = (door_swing_ == EDoorSwing::kClockwise ? turn + closed : closed - turn).toFloat(),
            .z = 0.0F};
        setOrientation(orientation);
        updateOrientationMatrix();
        reach = {.x = std::abs(box.min.x) <= std::abs(box.max.x) ? box.max.x - kReachInset
                                                                 : box.min.x + kReachInset,
                 .y = kReachHeight};
    } break;
    case EDoorType::kVertical:
        location.position.y = original_position_.y + param_;
        setLocation(location);
        reach = {.y = kReachHeight};
        break;
    case EDoorType::kSlide: {
        common::CVector3f offset{.x = door_side_ == EDoorSide::kRight ? param_ : -param_};
        common::CVector3f moved;
        transformVector(&moved, &offset);
        location.position = {.x = original_position_.x + moved.x,
                             .y = original_position_.y + moved.y,
                             .z = original_position_.z + moved.z};
        setLocation(location);
        reach = {.y = kReachHeight};
    } break;
    case EDoorType::kTilt:
        orientation.x = param_ * kQuarterTurn;
        setOrientation(orientation);
        updateOrientationMatrix();
        reach = box.getCentre();
        break;
    default:
        common::displayErrorAndQuit("CDoor::reposition - Unknown type");
    }
    localToWorldPoint(&open_position_, &reach);
    if (swing_range_ > 0.0F) {
        common::CVector3f nudge{.x = classes_.getRandomFloatFromRange(-swing_range_, swing_range_),
                                .z = classes_.getRandomFloatFromRange(-swing_range_, swing_range_)};
        common::CVector3f moved;
        transformVector(&moved, &nudge);
        location = getLocation();
        location.position = {.x = moved.x + location.position.x,
                             .y = moved.y + location.position.y,
                             .z = moved.z + location.position.z};
        setLocation(location);
        swing_range_ = 0.0F;
    }
}

// A closed door opens once its open event's condition holds, and an open one closes once its
// close event's does, moving the whole of its travel in its speed's seconds. Each frame it is
// open or closed it runs its commands for being so. It clears its shadow as it starts to open and
// casts it again once shut. A one-shot door that has moved stays where it is. Each step is worked
// out at the x87's precision and stored.
// deferred: a door that would move into a character's collision cylinder staying where it was,
//   with CCharacter::getCollisionType and the characters' cylinders
// nocedit 0x004800c0
// bw1 0x00477ab0
// bw2 0x0045f5a0
// bw3 0x004642f0
void CDoor::process(float delta_time) {
    if (one_shot_ > EOneShotState::kYes) {
        return;
    }
    const auto arrive = [this](EDoorState state, float param) {
        door_state_ = state;
        param_ = param;
        if (one_shot_ != EOneShotState::kNo) {
            one_shot_ = EOneShotState::kDone;
        }
    };
    IEventConditions &events = classes_.getEvents();
    const common::CExtendedFloat start_param(param_);
    switch (door_state_) {
    case EDoorState::kClosed:
        if (events.evaluateCondition(open_event_)) {
            door_state_ = EDoorState::kOpening;
            playDoorSound(open_sound_);
            classes_.getSet().transferVoxelShadow(*this);
        }
        param_ = 0.0F;
        break;
    case EDoorState::kOpening:
        param_ = (travelStep(delta_time, max_param_, open_speed_) + start_param).toFloat();
        if (max_param_ <= 0.0F ? param_ < max_param_ : param_ > max_param_) {
            arrive(EDoorState::kOpen, max_param_);
        }
        break;
    case EDoorState::kOpen:
        if (events.evaluateCondition(close_event_)) {
            door_state_ = EDoorState::kClosing;
            playDoorSound(close_sound_);
        }
        param_ = max_param_;
        break;
    case EDoorState::kClosing:
        param_ = (start_param - travelStep(delta_time, max_param_, close_speed_)).toFloat();
        if (max_param_ <= 0.0F ? param_ > 0.0F : param_ < 0.0F) {
            arrive(EDoorState::kClosed, 0.0F);
            classes_.getSet().castVoxelShadow(*this);
        }
        break;
    }
    if (door_state_ == EDoorState::kClosed && !event_when_closed_.empty()) {
        events.executeCommands(event_when_closed_);
    } else if (door_state_ == EDoorState::kOpen && !event_when_open_.empty()) {
        events.executeCommands(event_when_open_);
    }
    reposition();
}

void CDoor::playDoorSound(std::string &sound_name) {
    if (!sound_name.empty()) {
        playSound(sound_name.data());
    }
}

// A one-shot door that has moved is drawn into the backdrop from then on.
// nocedit 0x004809e0
// bw1 0x00478300
// bw2 0x0045fdf0
// bw3 0x00464b40
void CDoor::renderBackground(int layer_flag, const SActorRenderOwners &owners) {
    if (layer_flag == 0 || one_shot_ < EOneShotState::kDone) {
        return;
    }
    one_shot_ = EOneShotState::kDoneInBackground;
    renderModelIfBoxVisible(model_, 0.0F, owners);
}

// nocedit 0x00480a50
// bw1 0x00478390
// bw2 0x0045fe80
// bw3 0x00464bd0
CBoundingBox3D *CDoor::getBoundingBox(CBoundingBox3D *out_box) {
    *out_box = model_.getModelPtr().getFrameBounds().front();
    return out_box;
}

// A door drawn into the backdrop isn't drawn again. In the shadow pass one plotted as a box is
// drawn as its box. The original also drew the editor's selected door's swing, open and shut,
// while the mission is in the editor, which the game never is.
// deferred: the editor's selected door's swing, its open and shut boxes and lines to its open
//   position (draw3DProjectedLine), with the editor's mission mode
// nocedit 0x004807d0
// bw1 0x00478220
// bw2 0x0045fd10
// bw3 0x00464a60
int CDoor::renderOpaque(const SActorRenderOwners &owners) {
    if (one_shot_ == EOneShotState::kDoneInBackground) {
        return 0;
    }
    return renderIfBoxVisible(
               owners,
               [this, &owners] {
                   if (plot_as_box_in_shadow_ && owners.renderer.isShadowPass() != 0) {
                       CBoundingBox3D box;
                       getBoundingBox(&box)->render(owners);
                       return;
                   }
                   model_.prepareForRendering(0.0F, CKeyFramedModelInstance::kModelsOwnFlags,
                                              owners.renderer, owners.set);
               })
               ? 1
               : 0;
}

// The original leaves the doors where they are while the mission is in the editor, which the
// game never is.
// nocedit 0x00481020
void CDoor::updateCollisionData(CDemonSet &set) {
    if (door_state_ == EDoorState::kClosed) {
        reposition();
        set.castVoxelShadow(*this);
    }
}

const common::CVector3f &CDoor::getOpenPosition() const {
    return open_position_;
}

// What opens the door holds once whoever walked to it has turned to it.
// nocedit 0x0047fcf0
// bw2 0x0045efc0
void CDoor::onOpened() {
    classes_.getEvents().executeCommands(open_event_);
}

// Where to stand to open the door, at its height: off where it is reached for by the direction,
// turned with the door, on the actor's side of a swinging, vertical or sliding door. The direction
// is taken pointing along +z. A tilting door is opened from where it is reached for itself. An
// unknown type is fatal.
// nocedit 0x00480e20
// bw1 0x00478860
// bw2 0x00460350
// bw3 0x004650a0
common::CVector3f *CDoor::getOpenStandPos(common::CVector3f *out_pos, common::CVector3f *direction,
                                          common::CVector3f *actor_pos) {
    common::CVector3f offset = *direction;
    if (offset.z < 0.0F) {
        offset = {.x = -offset.x, .y = -offset.y, .z = -offset.z};
    }
    switch (door_type_) {
    case EDoorType::kSwing:
    case EDoorType::kVertical:
    case EDoorType::kSlide: {
        common::CVector3f local;
        worldToLocalPoint(&local, actor_pos);
        common::CVector3f turned;
        transformVector(&turned, &offset);
        if (local.z <= 0.0F) {
            *out_pos = {.x = open_position_.x - turned.x,
                        .y = open_position_.y - turned.y,
                        .z = open_position_.z - turned.z};
        } else {
            *out_pos = {.x = open_position_.x + turned.x,
                        .y = open_position_.y + turned.y,
                        .z = open_position_.z + turned.z};
        }
        break;
    }
    case EDoorType::kTilt:
        *out_pos = open_position_;
        break;
    default:
        common::displayErrorAndQuit("CDoor::getOpenStandPos - invalid doorType");
    }
    out_pos->y = getLocation().position.y;
    return out_pos;
}

// nocedit 0x0047fac0
const CDemonActorType &CDoor::getActorType() const {
    return kType;
}

// nocedit 0x0047fa90
// bw1 0x00477240
// bw2 0x0045ed30
// bw3 0x00463a80
std::unique_ptr<CDemonActor> CDoor::create(CActor &classes) {
    return std::make_unique<CDoor>(classes);
}

// nocedit 0x00480aa0
void CDoor::archive(CActorArchive &actor_archive) {
    CDemonActor::archive(actor_archive);
    actor_archive.archiveKeyframedModelInstance(model_, "modelName");
    actor_archive.archiveEnum(door_type_, "doorType");
    actor_archive.archiveEnum(door_side_, "doorSide");
    actor_archive.archiveEnum(door_state_, "doorState");
    actor_archive.archiveEnum(door_swing_, "doorSwing");
    actor_archive.archiveString(open_event_, "openEvent");
    actor_archive.archiveString(close_event_, "closeEvent");
    actor_archive.archiveString(open_sound_, "openSound");
    actor_archive.archiveString(close_sound_, "closeSound");
    actor_archive.archiveInteger(key_mask_, "keyMask");
    actor_archive.archiveVector(original_position_, "origPos");
    actor_archive.archiveVector(original_orientation_, "origOrient");
    actor_archive.archiveFloat(param_, "param");
    actor_archive.archiveFloat(max_param_, "maxParam");
    actor_archive.archiveFloat(open_speed_, "openSpeed");
    actor_archive.archiveFloat(close_speed_, "closeSpeed");
    const int version = actor_archive.getSavedVersion(kType);
    if (version >= kGroundVersion) {
        actor_archive.archiveEnum(ground_type_, "groundType");
    }
    if (version >= kTriggerEventVersion) {
        actor_archive.archiveString(event_when_open_, "eventToTriggerWhenOpen");
        actor_archive.archiveString(event_when_closed_, "eventToTriggerWhenClosed");
    }
    if (version >= kOneShotVersion) {
        actor_archive.archiveEnum(one_shot_, "oneShot");
    }
    if (version >= kOpenRulesVersion) {
        actor_archive.archiveRules(open_rules_, "openRules");
    } else if (version >= kScriptOpenEventVersion) {
        std::string event;
        actor_archive.archiveString(event, "scriptOpenEvent");
        if (event.empty()) {
            open_rules_.clear();
        } else {
            open_rules_.setRules({{.condition = std::string(kAlwaysCondition), .event = event}});
        }
    }
    if (version >= kBlockDirectorVersion) {
        actor_archive.archiveFlag(block_virtual_director_, "blockVirtualDirectorFlag");
    }
    if (version >= kShadowBoxVersion) {
        actor_archive.archiveFlag(plot_as_box_in_shadow_, "plotAsBoxInShadow");
    }
    if (version >= kAllowedSidesVersion) {
        actor_archive.archiveEnum(allowed_sides_, "allowedSides");
    }
    if (version >= kBulletHolesVersion) {
        actor_archive.archiveFlag(allow_bullet_holes_, "allowBulletHoles");
    }
    if (version >= kLockedSoundVersion) {
        actor_archive.archiveString(locked_sound_, "lockedSound");
    }
}

// nocedit 0x00480dd0
EGroundType CDoor::getGroundType() {
    return ground_type_;
}

// nocedit 0x00480df0
int CDoor::getBlockVirtualDirectorFlag() {
    return block_virtual_director_ ? 1 : 0;
}

// nocedit 0x00480e00
int CDoor::allowBulletHoles() {
    return allow_bullet_holes_ ? 1 : 0;
}

// nocedit 0x00480de0
void CDoor::setSwingRange(float swing_range) {
    swing_range_ = swing_range;
}

const CKeyFramedModelInstance &CDoor::getModel() const {
    return model_;
}

EDoorType CDoor::getDoorType() const {
    return door_type_;
}

EDoorSide CDoor::getDoorSide() const {
    return door_side_;
}

EDoorState CDoor::getDoorState() const {
    return door_state_;
}

EDoorSwing CDoor::getDoorSwing() const {
    return door_swing_;
}

const std::string &CDoor::getOpenEvent() const {
    return open_event_;
}

const std::string &CDoor::getCloseEvent() const {
    return close_event_;
}

const std::string &CDoor::getOpenSound() const {
    return open_sound_;
}

const std::string &CDoor::getCloseSound() const {
    return close_sound_;
}

const std::string &CDoor::getLockedSound() const {
    return locked_sound_;
}

int CDoor::getKeyMask() const {
    return key_mask_;
}

const common::CVector3f &CDoor::getOriginalPosition() const {
    return original_position_;
}

const common::CVector3f &CDoor::getOriginalOrientation() const {
    return original_orientation_;
}

float CDoor::getParam() const {
    return param_;
}

float CDoor::getMaxParam() const {
    return max_param_;
}

float CDoor::getOpenSpeed() const {
    return open_speed_;
}

float CDoor::getCloseSpeed() const {
    return close_speed_;
}

const std::string &CDoor::getEventWhenOpen() const {
    return event_when_open_;
}

const std::string &CDoor::getEventWhenClosed() const {
    return event_when_closed_;
}

EOneShotState CDoor::getOneShotState() const {
    return one_shot_;
}

const CRuleList &CDoor::getOpenRules() const {
    return open_rules_;
}

bool CDoor::isPlottedAsBoxInShadow() const {
    return plot_as_box_in_shadow_;
}

EDoorOpenSides CDoor::getAllowedSides() const {
    return allowed_sides_;
}

// Met as its model's exact triangles when it has them.
// nocedit 0x00480d90
// nocturne 0x004561d0
// bw1 0x004787d0
// bw2 0x004602c0
// bw3 0x00465010
ECollisionType CDoor::getCollisionType(SCollisionInfo *collision_info) {
    if (!model_.getModelPtr().getCollisionTriangles().empty()) {
        collision_info->keyframed_model = &model_;
    }
    return ECollisionType::kMesh;
}

float CDoor::getSwingRange() const {
    return swing_range_;
}

} // namespace nocturne::core
