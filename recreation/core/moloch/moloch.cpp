#include "core/moloch/moloch.h"

#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/demonactortype.h"
#include "core/actor/notported.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/game/game.h"
#include "core/hero/herocontroltype.h"
#include "core/inv/inventory.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <algorithm>
#include <memory>
#include <string>
#include <string_view>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 1;
constexpr std::string_view kHumanModel = "moloch_h.dfm";
constexpr std::string_view kDemonModel = "moloch_d.dfm";
// How long nothing harms a player's Moloch after a blow, and what the worst leaves him.
constexpr float kInvincibleSeconds = 0.5F;
constexpr float kLeastHitPoints = 1.0F;

} // namespace

// nocedit 0x00528ac0
constinit const CDemonActorType CMoloch::kType =
    makeActorType("CMoloch", &CHero::kType, &CMoloch::create, kVersion);

// deferred: the morph (CMorph's ctor), with the steps that read it, CMoloch::renderOpaque's morph
// deferred: another hero's blow on a player's Moloch doing nothing in a network game (the decomp's
//   NOCTURNE_AUTHENTIC_FRIENDLY_FIRE, nocturne_net_friendly_fire_block), with CNetGame's sessions
// deferred: regenerating a player's Moloch 5 hit points a second up to its most, with the heroes'
//   per-frame update (the decomp's nocturne_moloch_regenerate, NOCTURNE_AUTHENTIC_HERO_ACTIONS)
// nocedit 0x00528b30
// bw1 0x005202f0
// bw2 0x00501340
CMoloch::CMoloch(CActor &classes)
    : CHero(classes), classes_(classes), other_form_model_(classes.getModels()) {
    getModel().init(kHumanModel);
}

// Each form's model is found: the one he is in as his own, the other to morph into.
// deferred: the morph between the two, ready to draw (CMorph's setupModelFromDeformable for each
//   form, then getReady), with CMoloch::renderOpaque
// nocedit 0x00528c70
void CMoloch::setup() {
    initFormModels();
    CHero::setup();
}

void CMoloch::initFormModels() {
    getModel().init(in_human_form_ ? kHumanModel : kDemonModel);
    other_form_model_.init(in_human_form_ ? kDemonModel : kHumanModel);
    getModel().preCache();
    other_form_model_.preCache();
}

CDeformableModelInstance &CMoloch::getOtherFormModel() {
    return other_form_model_;
}

// deferred: the morph's dtor, with the morph CMoloch's ctor deferred
// nocedit 0x00528bf0
// bw1 0x005203b0
// bw2 0x00501400
CMoloch::~CMoloch() = default;

// nocedit 0x00528b20
const CDemonActorType &CMoloch::getActorType() const {
    return kType;
}

// nocedit 0x00529880
// bw1 0x005211b0
// bw2 0x00502200
void CMoloch::archive(CActorArchive &actor_archive) {
    CHero::archive(actor_archive);
    actor_archive.archiveString(human_to_demon_condition_, "humanToDemonCond");
    actor_archive.archiveString(demon_to_human_condition_, "demonToHumanCond");
    actor_archive.archiveFlag(in_human_form_, "inHumanForm");
    actor_archive.archiveFlag(morphing_, "morphing");
    actor_archive.archiveFloat(morph_timer_, "morphTimer");
}

// The original's Moloch takes any blow as any character does, so nothing hurts him; a player's is
// hurt, but never to death, and what would destroy a body only hurts his (the decomp's
// NOCTURNE_AUTHENTIC_HERO_ACTIONS, moloch_process_damage).
void CMoloch::processDamage(SDamageInfo *damage_info) {
    if (getControlType() == EHeroControlType::kPlayer) {
        switch (damage_info->damage_type) {
        case EDamageType::kExplode:
        case EDamageType::kFallApart:
        case EDamageType::kShatter:
        case EDamageType::kChopped:
            damage_info->damage_type = EDamageType::kGeneric;
            break;
        default:
            break;
        }
        if (isInvincible() || !classes_.getGame().allow_damage) {
            damage_info->damage_amount = 0.0F;
        }
        if (0.0F < damage_info->damage_amount) {
            setInvincible(kInvincibleSeconds);
            setHitPoints(std::max(getHitPoints() - damage_info->damage_amount, kLeastHitPoints));
            getInventory().resetInventoryDisplayTimer();
        }
    }
    CCharacter::processDamage(damage_info);
}

const std::string &CMoloch::getHumanToDemonCondition() const {
    return human_to_demon_condition_;
}

const std::string &CMoloch::getDemonToHumanCondition() const {
    return demon_to_human_condition_;
}

bool CMoloch::isInHumanForm() const {
    return in_human_form_;
}

bool CMoloch::isMorphing() const {
    return morphing_;
}

float CMoloch::getMorphTimer() const {
    return morph_timer_;
}

// He holds no weapon.
// nocedit 0x005299d0
// nocturne 0x004de750
// bw1 0x00521280
// bw2 0x005022d0
void CMoloch::drawWeapon(int /*drawn*/) {}

// nocedit 0x005299e0
// nocturne 0x004de760
// bw1 0x00521290
// bw2 0x005022e0
int CMoloch::isWeaponDrawn() {
    return 0;
}

// Moloch in one form is drawn as a character is. Morphing quits, not ported yet.
// deferred: the morph between his forms, halfway through by his timer, drawn in place of his
//   body, with CMorph::updateModelFromDeformable and CMorph::render
// deferred: the motion's debug drawing and the target points outside the shadow pass, with the
//   motion debug switch and CMotionController::render
// deferred: keeping whether it was drawn while a mirror's reflection is drawn (getAlphaMask), with
//   the alpha mask setupMirrorRendering sets
// nocedit 0x00529750
// bw1 0x00521070
// bw2 0x005020c0
int CMoloch::renderOpaque(const SActorRenderOwners &owners) {
    if (morphing_) {
        quitNotPorted("CMoloch", "renderOpaque's morph");
    }
    return CCharacter::renderOpaque(owners);
}

// nocedit 0x00528af0
// bw1 0x005202c0
// bw2 0x00501310
std::unique_ptr<CDemonActor> CMoloch::create(CActor &classes) {
    return std::make_unique<CMoloch>(classes);
}

} // namespace nocturne::core
