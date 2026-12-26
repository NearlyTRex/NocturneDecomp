#include "core/svetlana/svetlana.h"

#include "common/math/vector3f.h"
#include "core/actor/actor.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/demonactortype.h"
#include "core/game/game.h"
#include "core/hero/herobones.h"
#include "core/hero/herocontroltype.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/skeleton.h"

#include <memory>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 1;
// Of her motions' states: hurt with her blades away and drawn, dying, and dead.
constexpr int kHurtState = 4;
constexpr int kHurtFightingState = 11;
constexpr int kDyingState = 8;
constexpr int kDeadState = 9;
// How long nothing harms her after a blow.
constexpr float kInvincibleSeconds = 3.0F;

} // namespace

// nocedit 0x005d87e0
constinit const CDemonActorType CSvetlana::kType =
    makeActorType("CSvetlana", &CHero::kType, &CSvetlana::create, kVersion);

// nocedit 0x005d8850
// bw1 0x00592e00
// bw2 0x005701c0
CSvetlana::CSvetlana(CActor &classes)
    : CHero(classes), classes_(classes), cape_(classes.getDosIo(), classes.getKeyFramedModels()),
      hair_(classes.getDosIo(), classes.getKeyFramedModels()) {
    getModel().init("svetlana.dfm");
}

// nocedit 0x005d9f50
// bw1 0x00594680
// bw2 0x00571a30
CSvetlana::~CSvetlana() = default;

// With nudity off she wears svetlanax.dfm. The original keeps the bones for every Svetlana in one
// global; here each keeps her own. Each bone and part is fatal when her model hasn't it.
// Her blades are put away.
// nocedit 0x005d88e0
void CSvetlana::setup() {
    CDeformableModelInstance &model = getModel();
    model.init(classes_.getGame().nudity_flag == 0 ? "svetlanax.dfm" : "svetlana.dfm");
    CHero::setup();
    const CSkeleton &skeleton = *model.getSkeletonPtr();
    bones_ = findHeroBones(skeleton);
    left_blade_bone_ = skeleton.findBone("Bipblade01", true);
    right_blade_bone_ = skeleton.findBone("BipR14", true);
    blades_drawn_ = false;
    const common::CVector3f &position = getLocation().position;
    const common::CVector3f &orientation = getOrientation();
    cape_.load("svetcape.cth");
    cape_.setup(position, orientation, &model);
    hair_.load("svethair.cth");
    hair_.setup(position, orientation, &model);
    const CDeformableModel &parts = *model.getModelPtr();
    left_blade_part_ = parts.findPartByName("lblade01", true);
    right_blade_part_ = parts.findPartByName("rblade02", true);
}

const SHeroBones &CSvetlana::getBones() const {
    return bones_;
}

int CSvetlana::getLeftBladeBone() const {
    return left_blade_bone_;
}

int CSvetlana::getRightBladeBone() const {
    return right_blade_bone_;
}

int CSvetlana::getLeftBladePart() const {
    return left_blade_part_;
}

int CSvetlana::getRightBladePart() const {
    return right_blade_part_;
}

const CCloth &CSvetlana::getCape() const {
    return cape_;
}

const CCloth &CSvetlana::getHair() const {
    return hair_;
}

float CSvetlana::getHeadTurn() const {
    return head_turn_;
}

// nocedit 0x005d9ee0
void CSvetlana::drawWeapon(int drawn) {
    blades_drawn_ = drawn != 0;
}

// nocedit 0x005d9ed0
int CSvetlana::isWeaponDrawn() {
    return blades_drawn_ ? 1 : 0;
}

// Only a player's is held as any hero is: the original refused every grab (the decomp's
// NOCTURNE_AUTHENTIC_HERO_ACTIONS).
// nocedit 0x005d9ec0
// nocturne 0x00543020
// bw1 0x00594650
// bw2 0x00571a00
int CSvetlana::getGrabbed(CDemonActor *grabber, int grab_type) {
    return getControlType() == EHeroControlType::kPlayer ? CHero::getGrabbed(grabber, grab_type)
                                                         : 0;
}

// nocedit 0x005d8840
const CDemonActorType &CSvetlana::getActorType() const {
    return kType;
}

// nocedit 0x005d9bb0
void CSvetlana::archive(CActorArchive &actor_archive) {
    CHero::archive(actor_archive);
}

// Svetlana's body is drawn as a character's is; drawn, her cape and her hair are drawn after it,
// at her place, joined to no body.
// deferred: her lighting without small normals' normalisation, and her blades drawn again,
//   env-mapped, at 48000 alpha over the body, alone of her parts, while the eye is near and
//   outside the shadow pass, with skip_normal_normalization, CGame's render_mode and the
//   env-mapped drawing; bw1 keeps 60 parts' visibility, nocedit 30
// nocedit 0x005d9bc0
// bw1 0x00594340
int CSvetlana::renderOpaque(const SActorRenderOwners &owners) {
    const int drawn = CCharacter::renderOpaque(owners);
    if (drawn == 0) {
        return 0;
    }
    engine::CDemonRenderer &renderer = owners.renderer;
    setupRenderState(renderer);
    cape_.render(false, owners);
    hair_.render(false, owners);
    restoreRenderState(renderer);
    return drawn;
}

// A blow hurts her, or she dies once, crying out. takeBlow spends a player's health items (the
// decomp's NOCTURNE_AUTHENTIC_HERO_ACTIONS).
// deferred: another hero's blow doing nothing in a network game (the decomp's
//   NOCTURNE_AUTHENTIC_FRIENDLY_FIRE, nocturne_net_friendly_fire_block), with CNetGame's sessions
// nocedit 0x005d9d30
// nocturne 0x00542e90
// bw1 0x005944c0
// bw2 0x00571870
void CSvetlana::processDamage(SDamageInfo *damage_info) {
    const EBlow blow = takeBlow(*damage_info, kInvincibleSeconds);
    if (blow == EBlow::kFatal && !isInEitherState(kDyingState, kDeadState)) {
        startDying(kDyingState);
        cryOutOver("svet-die.wav");
    } else if (blow == EBlow::kHurt) {
        getModel().setDesiredState(blades_drawn_ ? kHurtFightingState : kHurtState, true);
        cryOut("svet-hurt?.wav");
    }
    CCharacter::processDamage(damage_info);
}

// nocedit 0x005d8810
// bw1 0x00592dd0
// bw2 0x00570190
std::unique_ptr<CDemonActor> CSvetlana::create(CActor &classes) {
    return std::make_unique<CSvetlana>(classes);
}

} // namespace nocturne::core
