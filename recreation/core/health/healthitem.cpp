#include "core/health/healthitem.h"

#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/box/boundingbox3d.h"
#include "core/boxactor/boxpickuptype.h"
#include "core/charactr/character.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodelinstance.h"

#include <algorithm>
#include <memory>
#include <string>
#include <utility>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 3;
// The version that held a shown name.
constexpr int kNamedVersion = 2;

} // namespace

// nocedit 0x004f1d60
constinit const CDemonActorType CHealthItem::kType =
    makeActorType("CHealthItem", &CDemonActor::kType, &CHealthItem::create, kVersion);

// nocedit 0x004f1dd0
CHealthItem::CHealthItem(CActor &classes)
    : CDemonActor(classes), model_(classes.getKeyFramedModels()) {
    model_.setModelName("bullet.kfm");
}

// nocedit 0x004f20d0
// bw2 0x004cdb00
CHealthItem::~CHealthItem() = default;

// nocedit 0x004f1dc0
const CDemonActorType &CHealthItem::getActorType() const {
    return kType;
}

// nocedit 0x004f1d90
// bw1 0x004ea300
// bw2 0x004cda40
// bw3 0x004d1d50
std::unique_ptr<CDemonActor> CHealthItem::create(CActor &classes) {
    return std::make_unique<CHealthItem>(classes);
}

// nocedit 0x004f1e30
// bw1 0x004ea390
// bw2 0x004cdae0
// bw3 0x004d1df0
void CHealthItem::setup() {
    model_.preCache();
    CDemonActor::setup();
}

// deferred: bw3's frame, turning as time passes, with BW3's anim_frame field and its
//   CHealthItem::process
// nocedit 0x004f1e60
// bw1 0x004ea3c0
// bw2 0x004cdda0
int CHealthItem::renderOpaque(const SActorRenderOwners &owners) {
    return static_cast<int>(renderModelIfBoxVisible(model_, 0.0F, owners));
}

// Version 2 held a shown name, which is read and dropped.
// nocedit 0x004f1f20
// bw2 0x004cdee0
void CHealthItem::archive(CActorArchive &actor_archive) {
    CDemonActor::archive(actor_archive);
    actor_archive.archiveKeyframedModelInstance(model_, "modelName");
    actor_archive.archiveInteger(use_count_, "useCount");
    actor_archive.archiveFloat(hp_restored_, "hpRestored");
    if (actor_archive.getSavedVersion(kType) == kNamedVersion) {
        std::string descriptive_name;
        actor_archive.archiveLocalizedString(descriptive_name, "descriptiveName");
    }
}

// nocedit 0x004f1e50
void CHealthItem::process(float /*delta_time*/) {}

// nocedit 0x004f1ed0
// bw1 0x004ea440
// bw2 0x004cdea0
// bw3 0x004d1fa0
CBoundingBox3D *CHealthItem::getBoundingBox(CBoundingBox3D *out_box) {
    *out_box = model_.getModelPtr().getFrameBounds().front();
    return out_box;
}

// deferred: bw3's 5, used as it is picked up, for an item used automatically, with BW3's
//   automatic_use field
// nocedit 0x004f1fb0
// bw1 0x004ea510
// bw2 0x004cdf70
int CHealthItem::canPickup(CDemonActor *picker) {
    return isOfClass(picker, "CHero") ? std::to_underlying(EBoxPickupType::kInventory) : 0;
}

// nocedit 0x004f1fa0
// nocturne 0x004b43c0
// bw1 0x004ea500
// bw2 0x004cdf60
// bw3 0x004d2080
ECollisionType CHealthItem::getCollisionType(SCollisionInfo * /*collision_info*/) {
    return ECollisionType::kNone;
}

// The original gave them as they are, up to 100, whatever the user's most (the decomp's
// NOCTURNE_AUTHENTIC_HERO_ACTIONS).
// deferred: BW3's, which also shows the health bar, with BW3's automatic_use field
// nocedit 0x004f1fd0
// nocturne 0x004b43f0
// bw1 0x004ea530
// bw2 0x004cdf90
// bw3 0x004d20c0
int CHealthItem::useItem(CCharacter &user) {
    constexpr float kWholeShare = 100.0F;
    if (0 < use_count_) {
        const float most = user.getMaxHitPoints();
        user.setHitPoints(
            std::min((hp_restored_ * most / kWholeShare) + user.getHitPoints(), most));
        --use_count_;
    }
    return use_count_;
}

const CKeyFramedModelInstance &CHealthItem::getModel() const {
    return model_;
}

CKeyFramedModelInstance &CHealthItem::getModel() {
    return model_;
}

int CHealthItem::getUseCount() const {
    return use_count_;
}

float CHealthItem::getHpRestored() const {
    return hp_restored_;
}

} // namespace nocturne::core
