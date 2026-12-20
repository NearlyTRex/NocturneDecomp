#include "core/actor/actor_functions.h"
#include "core/actor/notported.h"
#include "core/hero/gasmaskstate.h"
#include "core/inv/inventory.h"
#include "core/playerinput.h"
#include "core/stranger/stranger.h"
#include "core/stranger/strangerstates.h"
#include "core/weapon/weapon.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <string_view>

namespace nocturne::core {

namespace {

using stranger::kCoatPocketPose;
using stranger::kGasMaskPose;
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
// on his face and to his coat pocket while in hand.
// deferred: putting his weapons away beside an actor he can use, with
//   CHero::tryApproachNearbyActor, which finds it
// deferred: BW1 and BW2's, whose poses and gas mask differ, with a read of their bodies
// deferred: the gas mask selected in his inventory, which nothing selects yet, put on at its pose
//   and fetched from his coat pocket, with CInventory::select
// deferred: an item from his inventory he places, fetched from his coat pocket, with
//   CHero::tryUseSelectedItem, which chooses it
// nocedit 0x005c5270
// nocturne 0x0053f310
// bw1 0x005907a0
// bw2 0x0056db50
void CStranger::updateWeaponLayerActions(float delta_time) {
    if (getLayerActionIndex() == kTakeUpLayerAction && getCarriedActor(kRightHand) == nullptr) {
        resetLayerAction();
    }
    if (guns_drawn_) {
        quitNotPorted("CStranger", "choosing the weapon he draws");
    }
    float remaining = delta_time;
    for (int go = 0; go < kLayerActionGoes; ++go) {
        if (remaining <= 0.0F) {
            return;
        }
        const int pose = chooseWeaponPose();
        const int reached = advanceLayerAction(remaining, pose);
        if (std::ranges::contains(kWeaponLayerActions, getLayerActionIndex())) {
            quitNotPorted("CStranger", "a weapon's layer action");
        }
        if (reached < 0) {
            continue;
        }
        if (weapon_ != nullptr) {
            quitNotPorted("CStranger", "putting his weapon away");
        }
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

int CStranger::chooseWeaponPose() {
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
    if (weapon_ != nullptr) {
        quitNotPorted("CStranger", "holding his weapon");
    }
    return kStandPose;
}

// The original also checks no action is under way, which its frame already makes sure of.
// nocedit 0x005c5b90
// nocturne 0x0053fc60
// bw1 0x00591120
// bw2 0x0056e4d0
void CStranger::handleActionButton() {
    if (!getPlayerInput().action_state.fire) {
        return;
    }
    quitNotPorted("CStranger", "tryThrowDynamite");
}

} // namespace nocturne::core
