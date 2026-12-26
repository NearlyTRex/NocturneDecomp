#include "core/gabriela/gabriella.h"

#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/damageinfo.h"
#include "core/game/game.h"
#include "core/game/herotype.h"
#include "core/hero/herobones.h"
#include "core/inv/inventory.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/skeleton.h"

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>

namespace nocturne::core {

namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 3;
// Versions 2 and 3 held what the hero was on the way to, which CHero holds from its version 7,
// and version 2 alone what each hand carries.
constexpr int kInteractionVersion = 2;
constexpr int kCarryVersion = 2;
// Of her motions' states: hurt, her two ways of dying, dying and dead.
constexpr int kHurtState = 8;
constexpr int kFirstWayToDieState = 9;
constexpr int kSecondWayToDieState = 10;
constexpr int kDyingState = 11;
constexpr int kDeadState = 12;
constexpr std::size_t kLeftHand = 0;
// How long nothing harms her after a blow, and how soon after one she cries out.
constexpr float kInvincibleSeconds = 0.5F;
constexpr float kSoonestCry = 0.25F;
constexpr float kLatestCry = 0.4F;

} // namespace

// nocedit 0x004d2910
constinit const CDemonActorType CGabriella::kType =
    makeActorType("CGabriella", &CHero::kType, &CGabriella::create, kVersion);

// deferred: naming the gun's model gabgun.kfm, with the weapon classes
// deferred: the coat's cloth, and the defaults the constructor gives Gabriella's own fields, with
//   the steps that read them
// deferred: a player Gabriella picking up from the action button at the head of its chain,
//   within 5 units up or down rather than 2 (the decomp's hero_gabriella.h PICKUP IS ON THE WRONG
//   BUTTON), with CGabriella::process and findAndPickupNearbyObject
// deferred: strafe input asking for STRAFE_L or STRAFE_R, through STAND where no route reaches
//   it, played faster while a strafe plays untweened (STRAFES ARE NEVER SELECTED, STRAFES PLAY
//   TOO SLOWLY), with CGabriella::process
// deferred: turn input alone held 0.15 s asking for TURN_LEFT or TURN_RIGHT, chained step to step
//   with a 0.2 s crossfade at 0.8 of the authored rate (TURNS IN PLACE ARE NEVER SELECTED), with
//   CGabriella::process
// deferred: the climb starting only from STAND, a press held up to 0.5 s while she settles, the
//   ladder let go when LADDER has no weight, the Stranger's ladder test and eased placement, and
//   the climb played faster (THE LADDER), with CGabriella::process and tryClimbLadder
// deferred: an action press with the weapon away and nothing to interact with kicking an enemy in
//   reach in front, 10 to 15 damage from the left foot at a fixed frame and a shove back (AN
//   UNARMED KICK), with CGabriella::process and processMotionEvents
// deferred: a press a pickup, kick or draw used reading as released until let go (ONE PRESS, ONE
//   ACTION), with CGabriella::process
// deferred: dynamite's fuse lit on the first frame of the charge and burning 3.5 s, aimed and
//   charged to 70 by the Stranger's rules, thrown one-armed with a wind-up and swing, the next
//   stick fetched from her hip, a burnt-out stick dropped at her feet, and the throw's arc drawn
//   while charging (DYNAMITE IS THROWN UNLIT), with CGabriella::process, renderOpaque and
//   updateWeaponAndAimAnimation
// deferred: a new selection holstering the weapon in hand and drawing the new one at her hip,
//   with her own code seeing the weapon in hand and the rest the selection (A SWITCH SWAPS THE
//   WEAPON IN HER HAND), with CGabriella::process and renderOpaque
// deferred: a held fire repeating once the weapon is ready, a pump-action shot's recoil, pump and
//   shell, and a shot pending on the weapon's refire dropped (FIRE AS THE STRANGER FIRES), with
//   CGabriella::process and tryFireWeapon
// deferred: a carried throwable charged and thrown from the action button with her left arm's
//   swing and arc, anything else put down through PUTDOWN when the floor ahead takes it (A
//   CARRIED PART IS PUT DOWN OR THROWN), with CGabriella::process and dropCarriedObject
// deferred: a player's use_item going to CHero::tryUseSelectedItem (USE_ITEM USES THE SELECTED
//   ITEM), with CGabriella::process
// deferred: the gas mask raised to her face and lowered by a posed right arm stepping
//   is_wearing_gas_mask through 0, 1 and 2, and drawn in her hand or on her head (THE GAS MASK),
//   with CGabriella::process and renderOpaque
// nocedit 0x004d2b20
// bw1 0x004c6270
// bw2 0x004ad2c0
CGabriella::CGabriella(CActor &classes)
    : CHero(classes), classes_(classes), coat_(classes.getDosIo(), classes.getKeyFramedModels()) {
    getModel().init("gabriela.dfm");
}

const CCloth &CGabriella::getCoat() const {
    return coat_;
}

// nocedit 0x004d7660
// bw1 0x004cb760
// bw2 0x004b2840
CGabriella::~CGabriella() = default;

// Her model is named again and found a third time. The original keeps the bones and motions for
// every Gabriella in one global; here each keeps her own.
// nocedit 0x004d2c40
void CGabriella::setup() {
    CHero::setup();
    CDeformableModelInstance &model = getModel();
    model.init("gabriela.dfm");
    model.preCache();
    coat_.load("gabcoat.cth");
    coat_.setup(getLocation().position, getOrientation(), &model);
    parts_.bones = findHeroBones(*model.getSkeletonPtr());
    setCarryBone(kLeftHand, parts_.bones.left_hand);
    const CMotionList &motions = *model.getMotionList();
    parts_.draw_motion = motions.findMotionIndex("gab draw", true);
    parts_.shoot_motion = motions.findMotionIndex("gab shoot", true);
    parts_.crossbow_shoot_motion = motions.findMotionIndex("gab crossbow shoot", true);
    clearPushLeverAndLadder();
}

const SGabriellaParts &CGabriella::getParts() const {
    return parts_;
}

// nocedit 0x004d2b10
const CDemonActorType &CGabriella::getActorType() const {
    return kType;
}

// The original also stopped reading what Gabriella was on the way to from version 4, which is past
// the latest a mission can hold.
// nocedit 0x004d6090
// bw1 0x004c9ef0
// bw2 0x004b0fb0
void CGabriella::archive(CActorArchive &actor_archive) {
    CHero::archive(actor_archive);
    const int saved_version = actor_archive.getSavedVersion(kType);
    if (saved_version >= kInteractionVersion) {
        archiveInteractionTargets(actor_archive);
    }
    if (saved_version == kCarryVersion) {
        archiveCarryObjects(actor_archive);
    }
}

// Her body; drawn, her coat over it at her place, joined to no body, and the weapon she holds.
// deferred: the weapon's aim beam once it is drawn past 0.9, but for dynamite not yet tossed,
//   with CGabriella::process, which draws the weapon, CWeapon::renderAimBeam and CDynamite
// deferred: the gas mask in her hand or on her head, a carried part's and charging dynamite's
//   throw arcs, the weapon in her hand rather than the one selected, and no weapon drawn while
//   her dynamite hand holds no stick (THE GAS MASK, A CARRIED PART IS PUT DOWN OR THROWN, DYNAMITE
//   IS THROWN UNLIT, A SWITCH SWAPS THE WEAPON IN HER HAND; the decomp's hero_gabriella.h,
//   NOCTURNE_AUTHENTIC_HERO_ACTIONS), with CGabriella::process
// nocedit 0x004d6140
// bw1 0x004c9fa0
// bw2 0x004b1060
int CGabriella::renderOpaque(const SActorRenderOwners &owners) {
    const int drawn = CCharacter::renderOpaque(owners);
    if (drawn == 0) {
        return 0;
    }
    engine::CDemonRenderer &renderer = owners.renderer;
    setupRenderState(renderer);
    coat_.render(false, owners);
    restoreRenderState(renderer);
    if (CDemonActor *weapon = getInventory().getSelectedWeapon(); weapon != nullptr) {
        static_cast<void>(weapon->renderOpaque(owners));
    }
    return drawn;
}

// The weapon she holds, then her body's transparent parts. The original read through a missing
// weapon.
// deferred: the weapon in her hand rather than the one selected (A SWITCH SWAPS THE WEAPON IN HER
//   HAND; the decomp's NOCTURNE_AUTHENTIC_HERO_ACTIONS), with CGabriella::process
// nocedit 0x004d6230
// bw1 0x004ca090
// bw2 0x004b1160
int CGabriella::renderTransparent(const SActorRenderOwners &owners) {
    if (CDemonActor *weapon = getInventory().getSelectedWeapon(); weapon != nullptr) {
        static_cast<void>(weapon->renderTransparent(owners));
    }
    static_cast<void>(CCharacter::renderTransparent(owners));
    return 1;
}

// A blow hurts her, though not on a ladder, or she dies once, either way as likely. takeBlow spends
// a player's health items (the decomp's NOCTURNE_AUTHENTIC_HERO_ACTIONS) and shows her own health
// bar, not the local hero's (NOCTURNE_AUTHENTIC_NETPLAY).
// dropped: the game's resetInventoryDisplayTimer, the inventory's own shows it
// deferred: another hero's blow doing nothing in a network game (the decomp's
//   NOCTURNE_AUTHENTIC_FRIENDLY_FIRE, nocturne_net_friendly_fire_block), with CNetGame's sessions
// nocedit 0x004d6b30
// nocturne 0x004996b0
// bw1 0x004cab10
// bw2 0x004b1bf0
void CGabriella::processDamage(SDamageInfo *damage_info) {
    constexpr float kPercent = 100.0F;
    constexpr float kHalf = 50.0F;
    const EBlow blow = takeBlow(*damage_info, kInvincibleSeconds);
    if (blow == EBlow::kFatal && !isInEitherState(kDyingState, kDeadState)) {
        startDying(classes_.getRandomFloatFromRange(0.0F, kPercent) <= kHalf ? kSecondWayToDieState
                                                                             : kFirstWayToDieState);
        cryOutSoon("gb-die[1,6].wav");
    } else if (blow == EBlow::kHurt) {
        if (getLadderToClimb() == nullptr) {
            getModel().setDesiredState(kHurtState, true);
        }
        cryOutSoon("gb-hit[1,6].wav");
    }
    CCharacter::processDamage(damage_info);
}

void CGabriella::cryOutSoon(std::string_view sound_name) {
    if (classes_.getGame().hero_number != EHeroType::HERO_TYPE_STRANGER) {
        std::string sound(sound_name);
        static_cast<void>(playSoundWithDelay(
            sound.data(), classes_.getRandomFloatFromRange(kSoonestCry, kLatestCry)));
    }
}

// nocedit 0x004d2ae0
// bw1 0x004c6240
// bw2 0x004ad290
std::unique_ptr<CDemonActor> CGabriella::create(CActor &classes) {
    return std::make_unique<CGabriella>(classes);
}

} // namespace nocturne::core
