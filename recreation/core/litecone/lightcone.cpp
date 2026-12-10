#include "core/litecone/lightcone.h"

#include "common/math/extendedfloat.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/box/boundingbox3d.h"
#include "core/dlight/dlight.h"
#include "core/event/eventconditions.h"
#include "core/location.h"
#include "engine/drender/demonrenderer.h"

#include <memory>
#include <string>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 2;
// The version that first held the cone's state and its events.
constexpr int kEventVersion = 2;
// Over the cone's angle, its box's half-width for each unit of its length.
constexpr double kSpreadDegrees = 18.0;

} // namespace

// nocedit 0x00506aa0
constinit const CDemonActorType CLightCone::kType =
    makeActorType("CLightCone", &CDemonActor::kType, &CLightCone::create, kVersion);

// deferred: drawing the cone transparent, with the set's renderable lists
// nocedit 0x00506b10
CLightCone::CLightCone(IEventConditions &events) : events_(events) {}

// nocedit 0x00506e30
CLightCone::~CLightCone() = default;

// nocedit 0x00506b00
const CDemonActorType &CLightCone::getActorType() const {
    return kType;
}

// nocedit 0x00506ad0
// bw1 0x00502d40
// bw2 0x004e4160
// bw3 0x004e3f90
std::unique_ptr<CDemonActor> CLightCone::create(CActor &classes) {
    return std::make_unique<CLightCone>(classes.getEvents());
}

// nocedit 0x00506bb0
void CLightCone::setup() {
    CDemonActor::setup();
}

// A cone that is off turns on when its on event holds; one that is on turns off when its off
// event holds. Only the event for the way it can turn is asked about.
// nocedit 0x00506bc0
void CLightCone::process(float /*delta_time*/) {
    if (state_ == 0) {
        if (events_.evaluateCondition(on_event_)) {
            state_ = 1;
        }
    } else if (events_.evaluateCondition(off_event_)) {
        state_ = 0;
    }
}

// The cone points along z from its apex, as long as its falloff and as wide across as the
// spread over its angle, at the x87's precision.
// nocedit 0x00506cb0
// bw1 0x00502f20
// bw2 0x004e4340
// bw3 0x004e4170
CBoundingBox3D *CLightCone::getBoundingBox(CBoundingBox3D *out_box) {
    const float half_width = (common::CExtendedFloat(kSpreadDegrees) /
                              common::CExtendedFloat(fov_) * common::CExtendedFloat(falloff_))
                                 .toFloat();
    *out_box = {.min = {.x = -half_width, .y = -half_width, .z = 0.0F},
                .max = {.x = half_width, .y = half_width, .z = falloff_}};
    return out_box;
}

// A cone that is on is drawn with the transparent actors while its box is visible, outside the
// shadow pass. Says whether it was.
// nocedit 0x00506c20
// bw1 0x00502e80
// bw2 0x004e42a0
// bw3 0x004e40d0
int CLightCone::renderTransparent(const SActorRenderOwners &owners) {
    if (state_ == 0 || owners.renderer.isShadowPass() != 0) {
        return 0;
    }
    if (!renderIfBoxVisible(owners, [] {})) {
        return 0;
    }
    renderConeLightGeometry(owners, getLocation().position, getOrientation(), fov_, falloff_);
    return 1;
}

// nocedit 0x00506d00
// bw2 0x004e43a0
void CLightCone::archive(CActorArchive &actor_archive) {
    CDemonActor::archive(actor_archive);
    actor_archive.archiveFloat(fov_, "fov");
    actor_archive.archiveFloat(falloff_, "falloff");
    if (actor_archive.getSavedVersion(kType) < kEventVersion) {
        return;
    }
    actor_archive.archiveInteger(state_, "state");
    actor_archive.archiveString(on_event_, "onEvent");
    actor_archive.archiveString(off_event_, "offEvent");
}

// nocedit 0x00506d90
// nocturne 0x004c8370
// bw1 0x00503010
// bw2 0x004e4430
// bw3 0x004e4260
ECollisionType CLightCone::getCollisionType(SCollisionInfo * /*collision_info*/) {
    return ECollisionType::kNone;
}

float CLightCone::getFov() const {
    return fov_;
}

float CLightCone::getFalloff() const {
    return falloff_;
}

int CLightCone::getState() const {
    return state_;
}

const std::string &CLightCone::getOnEvent() const {
    return on_event_;
}

const std::string &CLightCone::getOffEvent() const {
    return off_event_;
}

} // namespace nocturne::core
