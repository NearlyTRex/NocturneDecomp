#include "core/actor/actor_functions.h"
#include "core/actor/demonactor.h"
#include "core/charactr/character.h"
#include "core/health/healthitem.h"
#include "core/inv/inventory.h"
#include "engine/console/console.h"

#include <algorithm>
#include <memory>
#include <utility>

namespace nocturne::core {

// The original also destroyed the item when asked; whoever is handed it does.
// deferred: BW1's goggles and gas mask forgotten as they go, with BW1's goggles
// deferred: BW2's selections of each of its players, with BW2's shared inventory
// nocedit 0x004fea70
// nocturne 0x004c07b0
// bw1 0x004f8d00
// bw2 0x004db8e0
// bw3 0x004dbaa0
std::unique_ptr<CDemonActor> CInventory::removeItem(const CDemonActor &item) {
    const auto found = std::ranges::find(items_, &item, &std::unique_ptr<CDemonActor>::get);
    if (found == items_.end()) {
        return nullptr;
    }
    if (selected_weapon_ == &item) {
        selected_weapon_ = nullptr;
    }
    if (selected_item_ == &item) {
        selected_item_ = nullptr;
    }
    std::unique_ptr<CDemonActor> removed = std::move(*found);
    items_.erase(found);
    return removed;
}

// Part of CInventory::select in the original.
void CInventory::useHealthItem(CHealthItem &item, CCharacter &user) {
    constexpr float kWellEnough = 0.98F;
    if (kWellEnough * user.getMaxHitPoints() < user.getHitPoints()) {
        return;
    }
    if (item.useItem(user) < 1) {
        static_cast<void>(removeItem(item));
    }
}

// dropped: CInventory::select, the part of it for a health item in its place, useHealthItem
// deferred: the message that the item was used, with CInventory::select
// deferred: BW2's items of the player's own, with BW2's shared inventory
// nocedit 0x00501570
// nocturne 0x004c3350
// bw1 0x004fc3e0
// bw2 0x004df010
void CInventory::autoUseHealthItem(CCharacter &user, engine::CConsole &console) {
    if (auto *const selected = castToClass<CHealthItem>(selected_item_)) {
        console.printf("Auto use selected health\n");
        useHealthItem(*selected, user);
        return;
    }
    for (const std::unique_ptr<CDemonActor> &item : items_) {
        if (auto *const health = castToClass<CHealthItem>(item.get())) {
            useHealthItem(*health, user);
            console.printf("Auto use health\n");
            return;
        }
    }
    console.printf("no more auto health left\n");
}

} // namespace nocturne::core
