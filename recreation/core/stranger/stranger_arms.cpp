#include "core/actor/actor_functions.h"
#include "core/actor/meleeattacktypes.h"
#include "core/actor/notported.h"
#include "core/hero/gasmaskstate.h"
#include "core/inv/inventory.h"
#include "core/melee/melee.h"
#include "core/playerinput.h"
#include "core/stranger/stranger.h"
#include "core/stranger/strangerstates.h"
#include "core/weapon/weapon.h"
#include "core/weapon/weaponstate.h"
#include "core/weapon/weapontype.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {

namespace {

using stranger::kCoatPocketPose;
using stranger::kGasMaskPose;
using stranger::kHolstersPose;
using stranger::kMeleeAction;
using stranger::kNoAction;
using stranger::kPlaceAction;
using stranger::kSpearHoldPose;
using stranger::kStandPose;
using stranger::kStashAction;
using stranger::kTakeUpLayerAction;
using stranger::kTossAction;

constexpr std::string_view kFlashlightSound = "flashlit.wav";
// His arms play on toward their pose in up to so many goes a frame.
constexpr int kLayerActionGoes = 2;
// The hand an object taken up is carried in.
constexpr std::size_t kRightHand = 1;
// The layer actions a weapon plays: tossing, a shotgun's recoil, and a spear's attacks.
constexpr auto kWeaponLayerActions =
    std::to_array({stranger::kStandToTossAimLayerAction, stranger::kTossAimToStandLayerAction,
                   stranger::kShotgunRecoilLayerAction, stranger::kSpearStabLayerAction,
                   stranger::kSpearSwingLayerAction});
// The poses an attack hand to hand ends at.
constexpr auto kMeleeEndPoses = std::to_array({kStandPose, kSpearHoldPose});

// Where a weapon is kept, the pose his arms reach to draw it or put it away: his pistol at his
// holsters, his other guns in his coat pocket, and a weapon hand to hand in his hands.
// By EWeaponType: gun, shotgun, light gun, dynamite, tommy gun, flashlight, unused, melee, baron.
constexpr auto kKeptPoses =
    std::to_array({kHolstersPose, kCoatPocketPose, kCoatPocketPose, kCoatPocketPose,
                   kCoatPocketPose, kCoatPocketPose, kCoatPocketPose, kStandPose, kStandPose});
int getKeptPose(const CWeapon &weapon) {
    const int pose = kKeptPoses.at(static_cast<std::size_t>(weapon.getWeaponType()));
    if (pose == kStandPose && isOfClassHash(&weapon, CMelee::kType.name_hash)) {
        quitNotPorted("CMelee", "whether it goes in the inventory");
    }
    return pose;
}

// The pose a weapon is held at: aimed as its kind is, a weapon hand to hand at the spear's hold.
// By EWeaponType, as kKeptPoses.
constexpr auto kHeldPoses =
    std::to_array({stranger::kAimPistolsPose, stranger::kAimShotgunPose,
                   stranger::kAimFlameThrowerPose, kStandPose, stranger::kAimTommyPose,
                   stranger::kAimPistolsPose, kStandPose, kSpearHoldPose, kStandPose});
int getHeldPose(const CWeapon &weapon) {
    return kHeldPoses.at(static_cast<std::size_t>(weapon.getWeaponType()));
}

// His swings hand to hand, taken in turn: each one's layer action and the attack it needs.
struct SSwing {
    int layer_action = 0;
    int attack = 0;
};
constexpr auto kSwings = std::to_array<SSwing>(
    {{.layer_action = stranger::kSpearStabLayerAction, .attack = kStabAttack},
     {.layer_action = stranger::kSpearSwingLayerAction, .attack = kSwingAttack}});
// Tries at the next swing an actor allows.
constexpr int kSwingTries = 20;
// His weapon fires held at least so far into its aim.
constexpr float kFullyAimed = 0.99F;

} // namespace

// Each change of his flashlight clicks.
void CStranger::drawAndLight() {
    const SPlayerActionState &action = getPlayerInput().action_state;
    if (action.draw) {
        if (!guns_drawn_) {
            guns_drawn_ = true;
        } else {
            guns_drawn_ = false;
            if (flashlight_on_) {
                flashlight_on_ = false;
                std::string sound(kFlashlightSound);
                static_cast<void>(playSound(sound.data()));
            }
        }
    }
    const CWeapon *selected = castToClass<CWeapon>(getInventory().getSelectedWeapon());
    if (action.light && selected != nullptr && selected->canAttachLight()) {
        flashlight_on_ = !flashlight_on_;
        if (flashlight_on_) {
            guns_drawn_ = true;
        }
        std::string sound(kFlashlightSound);
        static_cast<void>(playSound(sound.data()));
    }
}

// A crate's hold ends once nothing is in his right hand. Reaching his coat pocket puts his gas
// mask away, unless on his face; reaching its own pose takes it in hand. Back at his stand or
// holding his spear, an attack hand to hand is done. His arms go to his coat pocket to stash
// something, to stand to place something, and with no gas mask selected, to its pose while it is
// on his face and to his coat pocket while in hand. Otherwise they reach where a weapon is kept to
// change the one held for the one drawn, or hold the one drawn as its kind is held. He draws what
// his right hand carries unless he is stashing it, so a pickup is never drawn unasked (the
// decomp's NOCTURNE_AUTHENTIC_PICKUP_WIELDS), else the weapon selected.
// deferred: putting his weapons away beside an actor he can use, with
//   CHero::tryApproachNearbyActor, which finds it
// deferred: BW1 and BW2's, whose poses and gas mask differ, and BW1's two weapon kinds of its own
//   held at a pose of their own, with a read of their bodies
// deferred: the gas mask selected in his inventory (CInventory::getActiveGasMask), which nothing
//   selects yet, put on at its pose and fetched from his coat pocket, with CInventory::select
// deferred: an item from his inventory he places, fetched from his coat pocket, taken out of it
//   (CInventory::removeItem) into his right hand (pickupObjectNow), with
//   CHero::tryUseSelectedItem, which chooses it
// deferred: what he stashes put in his inventory at his coat pocket (addCarriedItemToInventory),
//   quitting until then, with CHero::addCarriedItemToInventory
// deferred: the weapons' layer actions, quitting until then: dynamite's fuse lit and thrown along
//   his throw (CDynamite's isFuseLit and lightFuse, getThrowDirection), the toss's aim waiting on
//   its layer action (getLayerActionBlendWeight), and a shell ejected working a shotgun or, as the
//   enhanced game has it, the elephant gun (the decomp's nocturne_hero_weapon_ejects_shell,
//   NOCTURNE_AUTHENTIC_ELEPHANT_GUN_SHELL), with the weapon classes
// nocedit 0x005c5270
// nocturne 0x0053f310
// bw1 0x005907a0
// bw2 0x0056db50
void CStranger::updateWeaponLayerActions(float delta_time) {
    if (getLayerActionIndex() == kTakeUpLayerAction && getCarriedActor(kRightHand) == nullptr) {
        startLayerAction(stranger::kStandToHolstersLayerAction);
    }
    const SDrawnWeapon drawn = chooseDrawnWeapon();
    float remaining = delta_time;
    for (int go = 0; go < kLayerActionGoes; ++go) {
        if (remaining <= 0.0F) {
            return;
        }
        const int pose = chooseWeaponPose(drawn);
        const int reached = advanceLayerAction(remaining, pose);
        if (std::ranges::contains(kWeaponLayerActions, getLayerActionIndex())) {
            quitNotPorted("CStranger", "a weapon's layer action");
        }
        if (reached < 0) {
            continue;
        }
        swapWeaponsAt(reached, drawn.weapon);
        if (action_pending_ == kStashAction && reached == kCoatPocketPose) {
            quitNotPorted("CHero", "addCarriedItemToInventory");
        }
        if (reached == kGasMaskPose) {
            setGasMaskState(EGasMaskState::kInHand);
        } else if (reached == kCoatPocketPose && getGasMaskState() != EGasMaskState::kOnFace) {
            setGasMaskState(EGasMaskState::kAway);
        }
        if (action_pending_ == kMeleeAction && std::ranges::contains(kMeleeEndPoses, reached)) {
            action_pending_ = kNoAction;
        }
        chooseNextLayerAction(pose);
    }
}

CStranger::SDrawnWeapon CStranger::chooseDrawnWeapon() {
    SDrawnWeapon drawn;
    if (!guns_drawn_) {
        return drawn;
    }
    CDemonActor *carried = action_pending_ == kStashAction ? nullptr : getCarriedActor(kRightHand);
    if (carried == nullptr) {
        drawn.weapon = castToClass<CWeapon>(getInventory().getSelectedWeapon());
    } else {
        drawn.weapon = castToClass<CWeapon>(carried);
        if (drawn.weapon == nullptr &&
            (carried->getAllowedMeleeAttackTypes() & kHandToHandAttacks) != 0) {
            drawn.hold_pose = kSpearHoldPose;
        }
    }
    if (drawn.weapon == nullptr && !drawn.hold_pose) {
        guns_drawn_ = false;
    }
    return drawn;
}

void CStranger::swapWeaponsAt(int reached, CWeapon *drawn) {
    if (weapon_ == drawn) {
        return;
    }
    if (weapon_ != nullptr && reached == getKeptPose(*weapon_)) {
        weapon_->setWeaponState(std::to_underlying(EWeaponState::kInInventory));
        weapon_ = nullptr;
    }
    if (guns_drawn_ && reached == (drawn == nullptr ? kStandPose : getKeptPose(*drawn))) {
        weapon_ = drawn;
        if (drawn != nullptr) {
            drawn->setWeaponState(std::to_underlying(EWeaponState::kInHand));
        }
    }
}

int CStranger::chooseWeaponPose(const SDrawnWeapon &drawn) {
    if (action_pending_ == kStashAction) {
        return kCoatPocketPose;
    }
    if (action_pending_ == kPlaceAction) {
        return kStandPose;
    }
    if (action_pending_ == kTossAction) {
        quitNotPorted("CStranger", "tossing");
    }
    if (getGasMaskState() == EGasMaskState::kOnFace) {
        return kGasMaskPose;
    }
    if (getGasMaskState() == EGasMaskState::kInHand) {
        return kCoatPocketPose;
    }
    if (drawn.hold_pose) {
        return *drawn.hold_pose;
    }
    if (weapon_ == drawn.weapon) {
        return weapon_ == nullptr ? kStandPose : getHeldPose(*weapon_);
    }
    return getKeptPose(weapon_ != nullptr ? *weapon_ : *drawn.weapon);
}

// With his weapon hand to hand, or without a weapon an actor his right hand carries, that he can
// swing, he swings it; otherwise any weapon but dynamite fires. His pistols' turn passes to the
// other arm when only that one's aim has reached its threat.
// dropped: each arm's recoil time (recoil_timer), which nothing sets, so it never holds a shot
// deferred: the manual and semi-automatic aim modes, whose pistols take turns by shots alone, with
//   the hero's aim mode, which CDemonMission::createHeros gives
// deferred: BW1's, whose two weapon kinds of its own are aimed at a pose of their own, with
//   BW1's weapons
// nocedit 0x005c5f10
// nocturne 0x0053ffe0
// bw1 0x005914a0
// bw2 0x0056e850
void CStranger::handleFireButton() {
    fired_ = false;
    if (!getPlayerInput().action_state.fire || getGrabber() != nullptr ||
        action_pending_ != kNoAction || !guns_drawn_) {
        return;
    }
    CDemonActor *swung = weapon_;
    if (weapon_ == nullptr) {
        swung = getCarriedActor(kRightHand);
    } else if (weapon_->getWeaponType() != EWeaponType::kMelee) {
        swung = nullptr;
    }
    if (swung != nullptr && swingHandToHand(*swung)) {
        return;
    }
    if (weapon_ != nullptr && weapon_->getWeaponType() != EWeaponType::kDynamite) {
        fireWeapon(*weapon_);
    }
}

// Part of handleFireButton in the original. True too when none of its swings is a stab or a
// swing, which ends his fire button.
bool CStranger::swingHandToHand(CDemonActor &swung) {
    const int allowed = swung.getAllowedMeleeAttackTypes();
    if (allowed == 0) {
        return false;
    }
    for (int tries = 0; tries < kSwingTries; ++tries) {
        swing_index_ = (swing_index_ + 1) % kSwings.size();
        const SSwing &swing = kSwings.at(swing_index_);
        if ((swing.attack & allowed) != 0) {
            action_pending_ = kMeleeAction;
            startLayerAction(swing.layer_action);
            return true;
        }
    }
    return true;
}

// Part of handleFireButton in the original. A pistol goes to the firing arm's hand to fire, and
// back to his right hand after; a pump gun's recoil plays from its start.
void CStranger::fireWeapon(CWeapon &weapon) {
    const bool pistol = weapon.getWeaponType() == EWeaponType::kGun;
    const auto otherSide = [](EArmSide side) {
        return side == EArmSide::kLeft ? EArmSide::kRight : EArmSide::kLeft;
    };
    const auto aimOf = [this](EArmSide side) -> const SArmAim & {
        return side == EArmSide::kLeft ? left_arm_aim_ : right_arm_aim_;
    };
    if (pistol && aimOf(otherSide(firing_side_)).lock == EAimLock::kReached &&
        aimOf(firing_side_).lock != EAimLock::kReached) {
        firing_side_ = otherSide(firing_side_);
    }
    if (!(getLayerActionBlendWeight(getHeldPose(weapon)) >= kFullyAimed)) {
        return;
    }
    const SArmAim &aim = pistol ? aimOf(firing_side_) : right_arm_aim_;
    if (!(aim.kickback_factor >= 1.0F) || weapon.isReadyToFire() == 0) {
        return;
    }
    if (pistol) {
        updateWeaponPosition(firing_side_);
        firing_side_ = otherSide(firing_side_);
    }
    fired_ = weapon.fire() != 0;
    updateWeaponPosition(EArmSide::kRight);
    if (weapon.getFireMode() == EFireMode::kPump) {
        startLayerAction(stranger::kShotgunRecoilLayerAction);
    }
}

// Fire readies a throw, and with his guns drawn does no more. The original also checks no action
// is under way, which its frame already makes sure of.
// deferred: the rest of what his action button does with his guns away, quitting until then:
//   standing or walking (getStateBlendWeight), a nearby door opened by the way it moves
//   (tryOpenNearbyDoor, tryOpenDoor); then placing what he carries (tryPlaceObject), picking up
//   (tryPickupObject), using an actor (tryInteract), talking (tryTalkToNearbyCharacter) and
//   pushing a box (tryPushNearbyBox); then, empty-handed with his arms at rest
//   (getLayerActionBlendWeight), a lever (tryPullLever), a ladder up or down (tryClimbLadder,
//   tryDescendLadder), a usable actor (tryApproachNearbyActor) and a body part picked up, with
//   those CHero and CStranger functions
// nocedit 0x005c5b90
// nocturne 0x0053fc60
// bw1 0x00591120
// bw2 0x0056e4d0
void CStranger::handleActionButton() {
    if (!getPlayerInput().action_state.fire || tryThrowDynamite() || guns_drawn_) {
        return;
    }
    quitNotPorted("CStranger", "his action button with his guns away");
}

// deferred: his throw's speed, set to 10 (aim_speed_factor), with the tossing of
//   CStranger::updateWeaponLayerActions and CStranger::getThrowDirection, which read it
// nocedit 0x005c5e80
// nocturne 0x0053ff50
bool CStranger::tryThrowDynamite() {
    CDemonActor *carried = getCarriedActor(kRightHand);
    const bool held_out =
        carried != nullptr && (carried->getAllowedMeleeAttackTypes() & kHeldOutAttack) != 0;
    if (!held_out && (weapon_ == nullptr || weapon_->getWeaponType() != EWeaponType::kDynamite)) {
        return false;
    }
    action_pending_ = kTossAction;
    return true;
}

} // namespace nocturne::core
