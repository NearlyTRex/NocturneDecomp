#include "core/lever/lever.h"

#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "common/text/ascii.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/actorset.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/box/boundingbox3d.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/event/eventconditions.h"
#include "core/event/rulelist.h"

#include <cmath>
#include <cstddef>
#include <memory>
#include <string>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 8;
// The versions that first held each field after the lever's position.
constexpr int kMomentaryVersion = 2;
constexpr int kLinkedLeverVersion = 3;
constexpr int kEndVertexVersion = 4;
constexpr int kMovingVersion = 5;
constexpr int kRulesVersion = 6;
constexpr int kAllowedSidesVersion = 7;
constexpr int kCollisionVersion = 8;
// How far on a pulled lever moves in a second.
constexpr float kPullSpeed = 6.0F;
// Below the first a lever counts as off, and above the second as on.
constexpr float kOffBelow = 0.1F;
constexpr float kOnAbove = 0.9F;
// A lever thrown less than so far is pulled on, and any other off.
constexpr float kHalfThrown = 0.5F;
// The model's vertices are in 256ths of a unit.
constexpr float kVertexScale = 1.0F / 256.0F;

} // namespace

// nocedit 0x00504760
constinit const CDemonActorType CLever::kType =
    makeActorType("CLever", &CDemonActor::kType, &CLever::create, kVersion);

// nocedit 0x005047d0
// bw2 0x004e1c20
CLever::CLever(CActor &classes)
    : CDemonActor(classes), events_(classes.getEvents()), set_(classes.getSet()),
      model_(classes.getKeyFramedModels()) {
    model_.setModelName("glever.kfm");
}

// nocedit 0x00505430
CLever::~CLever() = default;

// nocedit 0x005047c0
const CDemonActorType &CLever::getActorType() const {
    return kType;
}

// nocedit 0x00504790
// bw1 0x004ff010
// bw2 0x004e1bf0
// bw3 0x004e00d0
std::unique_ptr<CDemonActor> CLever::create(CActor &classes) {
    return std::make_unique<CLever>(classes);
}

// A lever with no sound sounds of metal, unless it is the elevator button.
// nocedit 0x005048a0
void CLever::setup() {
    model_.preCache();
    CDemonActor::setup();
    if (sound_.empty() &&
        !common::equalsIgnoringAsciiCase(model_.getModelName(), "elevbutton.kfm")) {
        sound_ = "lever-metal.wav";
    }
}

// nocedit 0x00504e80
// bw2 0x004e22e0
void CLever::archive(CActorArchive &actor_archive) {
    CDemonActor::archive(actor_archive);
    actor_archive.archiveKeyframedModelInstance(model_, "modelName");
    actor_archive.archiveEnum(lever_type_, "leverType");
    actor_archive.archiveString(on_event_, "onEvent");
    actor_archive.archiveString(off_event_, "offEvent");
    actor_archive.archiveString(sound_, "sound");
    actor_archive.archiveFloat(param_, "param");
    const int version = actor_archive.getSavedVersion(kType);
    if (version >= kMomentaryVersion) {
        actor_archive.archiveFlag(momentary_, "momentaryFlag");
    }
    if (version >= kLinkedLeverVersion) {
        actor_archive.archiveActor(linked_lever_, "linkedLever");
    }
    if (version >= kEndVertexVersion) {
        actor_archive.archiveInteger(end_vertex_index_, "endVertexIndex");
    }
    if (version >= kMovingVersion) {
        actor_archive.archiveFlag(moving_, "moving");
        actor_archive.archiveFloat(move_to_pct_, "moveToPct");
    }
    if (version >= kRulesVersion) {
        actor_archive.archiveRules(rules_, "rules");
    }
    if (version >= kAllowedSidesVersion) {
        actor_archive.archiveEnum(allowed_sides_, "allowedSides");
    }
    if (version >= kCollisionVersion) {
        actor_archive.archiveFlag(collision_enabled_, "enableCollision");
    }
}

// A pulled lever moves until it reaches where it is pulled to, a momentary one running its on or
// off commands as it gets there; a lever that stays thrown runs them every frame it is on or off.
// deferred: BW1's and BW3's sound as a pulled lever leaves either end, with CDemonActor::playSound
//   and a manifest key for whether a pull or setLeverState sounds a lever
// nocedit 0x00504920
// bw2 0x004e1d70
void CLever::process(float delta_time) {
    if (moving_) {
        if (move_to_pct_ <= param_) {
            param_ -= delta_time * kPullSpeed;
            if (param_ < move_to_pct_) {
                moving_ = false;
                param_ = move_to_pct_;
                if (momentary_ && param_ < kOffBelow) {
                    events_.executeCommands(off_event_);
                }
            }
        } else {
            param_ += delta_time * kPullSpeed;
            if (param_ > move_to_pct_) {
                moving_ = false;
                param_ = move_to_pct_;
                if (momentary_ && param_ > kOnAbove) {
                    events_.executeCommands(on_event_);
                }
            }
        }
        throwLinkedLevers();
    }
    if (momentary_) {
        return;
    }
    if (param_ < kOffBelow && !off_event_.empty()) {
        events_.executeCommands(off_event_);
    }
    if (param_ > kOnAbove && !on_event_.empty()) {
        events_.executeCommands(on_event_);
    }
}

// The game is never in the editor, where the original ran none of the commands.
// It sounds as it leaves either end.
// deferred: BW1's and BW3's levers set silently by setLeverState, with the event command and a
//   manifest key for whether a pull or setLeverState sounds a lever
// nocedit 0x00504b20
void CLever::setState(float new_state) {
    if (param_ == new_state) {
        return;
    }
    if (new_state <= 0.0F && param_ > 0.0F) {
        events_.executeCommands(off_event_);
    }
    if (new_state >= 1.0F && param_ < 1.0F) {
        events_.executeCommands(on_event_);
    }
    if ((new_state > 0.0F && param_ <= 0.0F) || (new_state < 1.0F && param_ >= 1.0F)) {
        playSound(sound_.data());
    }
    param_ = new_state;
    throwLinkedLevers();
}

// An actor linked that isn't a lever is passed over, where the original took it for one.
void CLever::throwLinkedLevers() {
    if (auto *const linked = castToClass<CLever>(linked_lever_)) {
        linked->setState(param_);
    }
    for (CDemonActor *const actor : set_.getActors()) {
        auto *const lever = castToClass<CLever>(actor);
        if (lever != nullptr && lever->linked_lever_ == this) {
            lever->setState(param_);
        }
    }
}

// nocedit 0x00504c90
// nocturne 0x004c6500
// bw1 0x004ff570
// bw2 0x004e20e0
// bw3 0x004e0630
void CLever::activate() {
    moving_ = true;
    move_to_pct_ = param_ < kHalfThrown ? 1.0F : 0.0F;
}

// From level with it, a lever pulled from one side can't be reached.
// nocedit 0x00505080
// nocturne 0x004c68f0
// bw1 0x004ff970
// bw2 0x004e24e0
// bw3 0x004e0a30
int CLever::isAccessibleFrom(common::CVector3f *world_position) {
    if (allowed_sides_ == ELeverOpenSides::kBoth) {
        return 1;
    }
    common::CVector3f local;
    worldToLocalPoint(&local, world_position);
    const bool reachable =
        allowed_sides_ == ELeverOpenSides::kPositiveZ ? local.z > 0.0F : local.z < 0.0F;
    return reachable ? 1 : 0;
}

// The vertex of the frame nearest to how far it is thrown, halfway going to the even one.
// nocedit 0x00504dd0
// nocturne 0x004c6640
// bw1 0x004ff6b0
// bw2 0x004e2220
// bw3 0x004e0770
common::CVector3f *CLever::getHandlePosition(common::CVector3f *out_position) {
    const CKeyFramedModel &model = model_.getModelPtr();
    const double frame = std::nearbyint(static_cast<double>(model.getFrameCount() - 1) *
                                        static_cast<double>(param_));
    const common::CVector3i &vertex = model.getFrameVertices(
        static_cast<int>(frame))[static_cast<std::size_t>(end_vertex_index_)];
    common::CVector3f local{.x = static_cast<float>(vertex.x) * kVertexScale,
                            .y = static_cast<float>(vertex.y) * kVertexScale,
                            .z = static_cast<float>(vertex.z) * kVertexScale};
    localToWorldPoint(out_position, &local);
    return out_position;
}

// nocedit 0x00505060
ECollisionType CLever::getCollisionType(SCollisionInfo * /*collision_info*/) {
    return collision_enabled_ ? ECollisionType::kMesh : ECollisionType::kNone;
}

// Drawn at the frame as far through the model's frames as it is thrown.
// nocedit 0x00504cf0
// bw1 0x004ff5d0
// bw2 0x004e2140
// bw3 0x004e0690
int CLever::renderOpaque(const SActorRenderOwners &owners) {
    return static_cast<int>(renderIfBoxVisible(owners, [this, &owners] {
        const auto last_frame = static_cast<float>(model_.getModelPtr().getFrameCount() - 1);
        model_.prepareForRendering(last_frame * param_, CKeyFramedModelInstance::kModelsOwnFlags,
                                   owners.renderer, owners.set);
    }));
}

// nocedit 0x00504d80
// bw1 0x004ff670
// bw2 0x004e21e0
// bw3 0x004e0730
CBoundingBox3D *CLever::getBoundingBox(CBoundingBox3D *out_box) {
    *out_box = model_.getModelPtr().getFrameBounds().front();
    return out_box;
}

const CKeyFramedModelInstance &CLever::getModel() const {
    return model_;
}

ELeverType CLever::getLeverType() const {
    return lever_type_;
}

const std::string &CLever::getOnEvent() const {
    return on_event_;
}

const std::string &CLever::getOffEvent() const {
    return off_event_;
}

const std::string &CLever::getSound() const {
    return sound_;
}

float CLever::getParam() const {
    return param_;
}

bool CLever::isMomentary() const {
    return momentary_;
}

CDemonActor *CLever::getLinkedLever() const {
    return linked_lever_;
}

int CLever::getEndVertexIndex() const {
    return end_vertex_index_;
}

bool CLever::isMoving() const {
    return moving_;
}

float CLever::getMoveToPct() const {
    return move_to_pct_;
}

const CRuleList &CLever::getRules() const {
    return rules_;
}

ELeverOpenSides CLever::getAllowedSides() const {
    return allowed_sides_;
}

} // namespace nocturne::core
