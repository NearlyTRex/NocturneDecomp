#include "core/backgnd/backgroundactor.h"

#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/box/boundingbox3d.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodelinstance.h"

#include <memory>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 2;
// The version that first held what the actor's surface is made of.
constexpr int kGroundVersion = 2;

} // namespace

// nocedit 0x00412740
constinit const CDemonActorType CBackgroundActor::kType =
    makeActorType("CBackgroundActor", &CDemonActor::kType, &CBackgroundActor::create, kVersion);

// nocedit 0x004127b0
CBackgroundActor::CBackgroundActor(CActor &classes)
    : CDemonActor(classes), model_(classes.getKeyFramedModels()) {
    model_.setModelName("candle.kfm");
}

// nocedit 0x00412ad0
CBackgroundActor::~CBackgroundActor() = default;

// nocedit 0x004127a0
const CDemonActorType &CBackgroundActor::getActorType() const {
    return kType;
}

// nocedit 0x00412770
// bw1 0x0040ee80
// bw2 0x0040f300
std::unique_ptr<CDemonActor> CBackgroundActor::create(CActor &classes) {
    return std::make_unique<CBackgroundActor>(classes);
}

// nocedit 0x00412810
void CBackgroundActor::setup() {
    model_.preCache();
    CDemonActor::setup();
    setCollisionDisabled(!collide_with_me_);
}

// The game is never in the editor, where the original drew none of these.
// nocedit 0x00412860
void CBackgroundActor::renderBackground(int layer_flag, const SActorRenderOwners &owners) {
    if (layer_flag == 0) {
        return;
    }
    renderModelIfBoxVisible(model_, 0.0F, owners);
}

// The game is never in the editor, where the original drew these in the opaque pass.
// nocedit 0x004128d0
// bw1 0x0040f000
// bw2 0x0040f480
int CBackgroundActor::renderOpaque(const SActorRenderOwners & /*owners*/) {
    return 0;
}

// nocedit 0x00412990
void CBackgroundActor::archive(CActorArchive &actor_archive) {
    CDemonActor::archive(actor_archive);
    actor_archive.archiveKeyframedModelInstance(model_, "modelName");
    actor_archive.archiveFlag(collide_with_me_, "collideWithMe");
    if (actor_archive.getSavedVersion(kType) < kGroundVersion) {
        return;
    }
    actor_archive.archiveEnum(ground_type_, "groundType");
}

// nocedit 0x00412850
void CBackgroundActor::process(float /*delta_time*/) {}

// nocedit 0x00412a30
EGroundType CBackgroundActor::getGroundType() {
    return ground_type_;
}

// nocedit 0x00412940
// bw1 0x0040f010
// bw2 0x0040f490
CBoundingBox3D *CBackgroundActor::getBoundingBox(CBoundingBox3D *out_box) {
    *out_box = model_.getModelPtr().getFrameBounds().front();
    return out_box;
}

// Met only when collided with, as its model's exact triangles when it has them.
// nocedit 0x004129f0
// nocturne 0x004100a0
// bw1 0x0040f0e0
// bw2 0x0040f560
ECollisionType CBackgroundActor::getCollisionType(SCollisionInfo *collision_info) {
    if (!collide_with_me_) {
        return ECollisionType::kNone;
    }
    if (!model_.getModelPtr().getCollisionTriangles().empty()) {
        collision_info->keyframed_model = &model_;
    }
    return ECollisionType::kMesh;
}

const CKeyFramedModelInstance &CBackgroundActor::getModel() const {
    return model_;
}

bool CBackgroundActor::isCollidedWith() const {
    return collide_with_me_;
}

} // namespace nocturne::core
