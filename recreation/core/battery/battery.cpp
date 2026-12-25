#include "core/battery/battery.h"

#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/boxactor/boxpickuptype.h"
#include "core/dmodel/keyframedmodelinstance.h"

#include <memory>
#include <utility>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 1;

} // namespace

// nocedit 0x00417e20
constinit const CDemonActorType CBattery::kType =
    makeActorType("CBattery", &CDemonActor::kType, &CBattery::create, kVersion);

// nocedit 0x00417e90
// bw2 0x00414720
CBattery::CBattery(CActor &classes) : CDemonActor(classes), model_(classes.getKeyFramedModels()) {
    model_.setModelName("question.kfm");
}

// nocedit 0x00418160
CBattery::~CBattery() = default;

// nocedit 0x00417e80
const CDemonActorType &CBattery::getActorType() const {
    return kType;
}

// nocedit 0x00417e50
// bw1 0x004143e0
// bw2 0x004146f0
// bw3 0x0040f470
std::unique_ptr<CDemonActor> CBattery::create(CActor &classes) {
    return std::make_unique<CBattery>(classes);
}

// nocedit 0x00418000
// bw2 0x004148b0
void CBattery::archive(CActorArchive &actor_archive) {
    CDemonActor::archive(actor_archive);
    actor_archive.archiveKeyframedModelInstance(model_, "modelName");
    actor_archive.archiveFloat(recharge_time_, "rechargeTime");
    actor_archive.archiveFloat(discharge_time_, "dischargeTime");
}

// nocedit 0x00418050
// nocturne 0x00414f40
// bw1 0x004145f0
// bw2 0x00414900
// bw3 0x0040f680
ECollisionType CBattery::getCollisionType(SCollisionInfo * /*collision_info*/) {
    return ECollisionType::kNone;
}

// nocedit 0x00417f20
// nocturne 0x00414e10
// bw2 0x004147b0
int CBattery::canPickup(CDemonActor *picker) {
    return std::to_underlying(isOfClass(picker, "CHero") ? EBoxPickupType::kInventory
                                                         : EBoxPickupType::kCant);
}

// nocedit 0x00417f40
void CBattery::pickup(CDemonActor *carrier) {
    carrier_ = carrier;
}

// nocedit 0x00417f50
void CBattery::onDropped(common::CVector3f * /*drop_position*/) {
    carrier_ = nullptr;
}

// nocedit 0x00417f60
// nocturne 0x00414e50
// bw2 0x004147f0
CDemonActor *CBattery::getCarrier() {
    return carrier_;
}

const CKeyFramedModelInstance &CBattery::getModel() const {
    return model_;
}

float CBattery::getRechargeTime() const {
    return recharge_time_;
}

float CBattery::getDischargeTime() const {
    return discharge_time_;
}

} // namespace nocturne::core
