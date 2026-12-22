#include "core/actor/actor_functions.h"
#include "core/actor/demonactor.h"
#include "core/actor/notported.h"
#include "core/ammo/ammo.h"
#include "core/inv/inventory.h"
#include "core/lightgun/lightgun.h"
#include "core/weapon/weapon.h"
#include "core/weapon/weaponspecs.h"
#include "engine/package/gamecontent.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <iterator>
#include <memory>
#include <string_view>

namespace nocturne::core {
namespace {

// The frame the weapon put down gets as another is chosen.
constexpr float kPutDownFrameSeconds = 0.1F;

bool isSelectableItem(const CDemonActor &item) {
    return !isOfClassHash(&item, CWeapon::kType.name_hash) &&
           !isOfClassHash(&item, CAmmo::kType.name_hash);
}

// Counts a timer down to 0.
void countDown(float &timer, float delta_time) {
    timer = std::max(timer - delta_time, 0.0F);
}

} // namespace

// With no items, none is held. The search gives up after a hundred places, finding none, and
// leaves the weapon held. The one put down gets a tenth of a second's frame first.
// deferred: BW2's selection for each of its players, from the items that player owns, with BW2's
//   shared inventory
// nocedit 0x004feb10
// nocturne 0x004c0850
// bw1 0x004f8dc0
// bw3 0x004dbb40
void CInventory::selectWeapon(CDemonActor *specific_weapon, int weapon_category, int direction) {
    if (items_.empty()) {
        selected_weapon_ = nullptr;
        return;
    }
    resetWeaponSwitchTimers(true);
    const auto count = static_cast<int>(items_.size());
    auto index = static_cast<int>(
        std::distance(items_.begin(), std::ranges::find(items_, selected_weapon_,
                                                        &std::unique_ptr<CDemonActor>::get)));
    CDemonActor *weapon = nullptr;
    for (std::size_t tries = 0; weapon == nullptr; ++tries) {
        if (tries == kMaxItems) {
            return;
        }
        index += direction;
        if (index >= count) {
            index = 0;
        } else if (index < 0) {
            index = count - 1;
        }
        CDemonActor *item = items_[static_cast<std::size_t>(index)].get();
        if (isOfClassHash(item, CWeapon::kType.name_hash) &&
            isWeaponInCategory(*item, weapon_category) &&
            (specific_weapon == nullptr || item == specific_weapon)) {
            weapon = item;
        }
    }
    if (selected_weapon_ == weapon) {
        return;
    }
    if (selected_weapon_ != nullptr) {
        selected_weapon_->process(kPutDownFrameSeconds);
    }
    selected_weapon_ = weapon;
    updateSelectedWeaponAmmoDisplay();
}

// The weapon groups but next and previous weapon's differ between the games.
// deferred: the weapon keys' groups: Nocturne's pistols, assault weapons, flame weapons, melee
//   weapons and dynamite, with the manifest's weapon groups
// deferred: BW1's, BW2's and BW3's groups, with the manifest's weapon groups
// nocedit 0x004ffe70
// nocturne 0x004c1bf0
bool CInventory::isWeaponInCategory(const CDemonActor & /*weapon*/, int weapon_category) {
    if (weapon_category == kAnyWeaponGroup) {
        return true;
    }
    quitNotPorted("CInventory", "isWeaponInCategory's weapon keys");
}

// Only the local hero's inventory is drawn, so the original's check that this was the local
// hero's, here and in the other timers' resets, is dropped: another's times are never read.
// deferred: BW1's and BW3's item panel left alone while the goggles are on, and a first press
//   only showing the panel and the next choosing; with nothing chosen, the first item taken, BW3
//   showing its panel only when it wasn't up and BW1 not at all; with the Blair Witch goggles
// deferred: BW2's selection for each of its players, from the items that player owns, ammunition
//   included, with BW2's shared inventory
// nocedit 0x004fec10
void CInventory::selectItem(int direction) {
    resetItemSwitchTimers();
    const auto count = static_cast<int>(items_.size());
    if (selected_item_ == nullptr) {
        for (const std::unique_ptr<CDemonActor> &item : items_) {
            if (isSelectableItem(*item)) {
                selected_item_ = item.get();
                return;
            }
        }
        return;
    }
    auto index = static_cast<int>(
        std::distance(items_.begin(), std::ranges::find(items_, selected_item_,
                                                        &std::unique_ptr<CDemonActor>::get)));
    // The selected item is one of the items and can be chosen, so the search ends on it at the
    // latest.
    do {
        index += direction;
        if (index >= count) {
            index = 0;
        } else if (index < 0) {
            index = count - 1;
        }
    } while (!isSelectableItem(*items_[static_cast<std::size_t>(index)]));
    selected_item_ = items_[static_cast<std::size_t>(index)].get();
}

// nocedit 0x00501500
// bw1 0x004fc370
// bw2 0x004defa0
// bw3 0x004de740
void CInventory::toggleDetailView() {
    detail_view_ = !detail_view_;
    if (item_highlight_timer_ > 0.0F) {
        resetItemSwitchTimers();
    }
    if (weapon_highlight_timer_ > 0.0F) {
        resetWeaponSwitchTimers(false);
    }
}

// nocedit 0x004ffff0
// bw1 0x004fa710
// bw2 0x004dd2c0
// bw3 0x004dd390
void CInventory::resetItemSwitchTimers() {
    weapon_highlight_timer_ = 0.0F;
    item_highlight_timer_ = kDisplaySeconds;
}

// nocedit 0x004fffa0
// bw1 0x004fa6c0
// bw2 0x004dd270
// bw3 0x004dd340
void CInventory::resetWeaponSwitchTimers(bool show_ammo_name) {
    item_highlight_timer_ = 0.0F;
    weapon_highlight_timer_ = kDisplaySeconds;
    if (show_ammo_name) {
        ammo_detail_timer_ = kDisplaySeconds;
    }
}

// nocedit 0x00500020
// bw1 0x004fa740
// bw2 0x004dd2f0
// bw3 0x004dd3c0
void CInventory::resetInventoryDisplayTimer() {
    inventory_display_timer_ = kDisplaySeconds;
}

// deferred: the battery drained while the hero's own flashlight or goggles are on, by 100 over 30
//   seconds and each battery's discharge time, and charged otherwise, by 100 over 120 seconds and
//   each battery's recharge time, held to 0..100 and kept full by the cheat menu's infinite
//   battery (the decomp's hero_light.h, NOCTURNE_AUTHENTIC_NETPLAY;
//   NOCTURNE_AUTHENTIC_CHEAT_MENU), with the per-hero flashlight and
//   goggles switches and CBattery's times
// deferred: the message counted down and emptied when its time is up, with CInventory::addItem
// deferred: BW1's panels and message put away while the goggles, the field notes, a puzzle or the
//   letterbox are up, its light gun's rounds showing its panel too, its light pistols processed
//   with its light guns, no battery drained or charged, and the SPS sounds played by how near
//   each character is, with the SPS meter, CFieldNotes, CPuzzle and the Blair Witch light pistol
// deferred: BW2's held weapon per player, and its battery's drain over 500 seconds and charge
//   over 15, with BW2's shared inventory and the [features.battery] drain and charge
// deferred: BW3's panel shown when the hero's own mana or rounds change, its panels and message
//   put away as BW1's are, no battery or light guns, and the voodoo sounds played by how near
//   each enemy is, with BW3's hero ammunition, the SPS meter, CFieldNotes and CPuzzle
// nocedit 0x004ffad0
void CInventory::updateInventory(float delta_time) {
    if (const auto *weapon = castToClass<CWeapon>(selected_weapon_)) {
        if (cached_ammo_count_ != weapon->getAmmoCount() &&
            castToClass<CLightGun>(selected_weapon_) == nullptr) {
            resetWeaponSwitchTimers(false);
        }
        cached_ammo_count_ = weapon->getAmmoCount();
    }
    for (const std::unique_ptr<CDemonActor> &item : items_) {
        auto *const light_gun = castToClass<CLightGun>(item.get());
        if (light_gun != nullptr && light_gun->getWeaponState() != EWeaponState::kInHand) {
            light_gun->process(delta_time);
        }
    }
    countDown(weapon_highlight_timer_, delta_time);
    countDown(item_highlight_timer_, delta_time);
    countDown(inventory_display_timer_, delta_time);
    countDown(ammo_detail_timer_, delta_time);
}

// deferred: BW2's held weapon per player, with BW2's shared inventory
// deferred: BW3's counter keeping the rounds it named, its count and kind alone changed, with
//   BW3's hero ammunition
// nocedit 0x004ffe10
// bw1 0x004fa4e0
void CInventory::updateSelectedWeaponAmmoDisplay() {
    const CWeapon *weapon = castToClass<CWeapon>(selected_weapon_);
    if (weapon == nullptr) {
        return;
    }
    ammo_->setAmmoCount(weapon->getAmmoCount());
    ammo_->setAmmoType(weapon->getAmmoType());
    ammo_->setWeaponClass(weapon->getActorClassName());
}

} // namespace nocturne::core
