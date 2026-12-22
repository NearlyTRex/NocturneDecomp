#include "core/inv/inventory.h"

#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "common/text/scanformat.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorlookup.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/actor/notported.h"
#include "core/actor/savetext.h"
#include "core/ammo/ammo.h"
#include "core/battery/battery.h"
#include "core/melee/melee.h"
#include "core/weapon/weapon.h"

#include <algorithm>
#include <bit>
#include <cstddef>
#include <format>
#include <iterator>
#include <memory>
#include <span>
#include <string>
#include <utility>

namespace nocturne::core {
namespace {

// The versions that first held the battery, and that ended with a closing line.
constexpr int kBatteryVersion = 1;
constexpr int kClosedVersion = 2;
// The weapon's place among the items when none is held.
constexpr std::ptrdiff_t kNoWeaponIndex = -1;
// 1/32767, pi and 2, as the original stores them, which turn a C library draw into an angle.
constexpr float kCrtRandomScale = std::bit_cast<float>(0x38000100U);
constexpr double kPi = 3.1415926535;
constexpr double kTwo = 2.0;

} // namespace

// deferred: BW1's goggles, light gun, compass and SPS fields and BW3's mana cache, compass and SPS
//   fields cleared, with the goggles, BW3's hero ammunition, the compass and the SPS meter
// deferred: BW2's player group and each item's group cleared, and five players' selections, with
//   BW2's shared inventory
// nocedit 0x004fd020
CInventory::CInventory(bool detail_view, CDemonActor *owner)
    : owner_(owner), detail_view_(detail_view) {}

// The items go with it, as clear destroyed them.
// nocedit 0x004fd0c0
CInventory::~CInventory() = default;

// The original took each item out through removeItem, destroying it unless the mission still held
// it.
// dropped: CInventory::removeItem, as the inventory owns its items, which the list's clearing
//   destroys, and a claimed item is off the mission's list already
// deferred: BW1's SPS and compass flags and its cached goggles and light gun cleared, with the
//   SPS meter, the compass and the goggles
// deferred: BW2's selections cleared for each of its five players, and its SPS and compass flags,
//   with BW2's shared inventory and the compass
// deferred: BW3's SPS flag cleared, with the SPS meter
// nocedit 0x004fd0e0
void CInventory::clear() {
    items_.clear();
    selected_item_ = nullptr;
    selected_weapon_ = nullptr;
    ammo_.reset();
}

// Each angle is a draw from the C library's generator, so a hundred are drawn: a cosmetic draw,
// the door the enhanced game's fx draw takes (the decomp's NOCTURNE_AUTHENTIC_RNG).
// deferred: BW3's caches of the hero's own two kinds of rounds cleared, and its angles from a
//   float pi, with BW3's hero ammunition
// nocedit 0x004fd190
// bw1 0x004f7050
// bw2 0x004da900
void CInventory::initialize(CActor &classes) {
    clear();
    for (float &angle : item_angles_) {
        const common::CExtendedFloat draw(static_cast<double>(classes.getCosmeticRand()));
        angle = (draw * common::CExtendedFloat(kCrtRandomScale) * common::CExtendedFloat(kPi) *
                 common::CExtendedFloat(kTwo))
                    .toFloat();
    }
    ammo_ = std::make_unique<CAmmo>(classes);
    ammo_->setup();
    cached_ammo_count_ = 0;
}

// The original passed onPickup the inventory itself, which no class reads. It also selected a
// weapon taken while none was held; here taking one never does (the decomp's
// NOCTURNE_AUTHENTIC_PICKUP_WIELDS).
// dropped: CDemonMission::markActorToDelete, the caller takes an item lying in the world off the
//   mission's list first, so the inventory owns it
// deferred: telling the local hero what was found and, for some items, how to use it, unless the
//   letterbox is up, with the item pickups that ask for it
// deferred: ammunition added to a weapon or ammunition held for it, made into a weapon of its
//   own, or dynamite made from it, with CAmmo pickups
// deferred: a weapon's rounds added to one of its class and kind held, the tommy gun holding 200
//   at most, or ammunition held for it made into the weapon, with weapon pickups
// deferred: a melee weapon kept apart from the others, a second of a model held destroyed (the
//   decomp's NOCTURNE_AUTHENTIC_MELEE_PICKUP), with CMelee
// deferred: BW1's goggles and gas mask noted as taken, with BW1's goggles
// deferred: BW2's items each in the group that took them, with BW2's shared inventory
// deferred: BW3's light actors and the hero's own rounds and health taken, and its weapons
//   checked for room at 100, with BW3's hero ammunition
// nocedit 0x004fd600
std::unique_ptr<CDemonActor> CInventory::addItem(std::unique_ptr<CDemonActor> item,
                                                 bool show_tutorial_message) {
    if (items_.size() >= kMaxItems) {
        return item;
    }
    if (item->getCarrier() != owner_) {
        item->onDropped(nullptr);
        if (owner_ != nullptr) {
            item->pickup(owner_);
        }
    }
    if (show_tutorial_message) {
        quitNotPorted("CInventory", "addItem's message");
    }
    if (isOfClassHash(item.get(), CAmmo::kType.name_hash)) {
        quitNotPorted("CInventory", "addItem's ammunition");
    }
    if (isOfClassHash(item.get(), CWeapon::kType.name_hash)) {
        if (isOfClassHash(item.get(), CMelee::kType.name_hash)) {
            quitNotPorted("CInventory", "addItem's melee weapons");
        }
        const bool held = std::ranges::any_of(items_, [&](const std::unique_ptr<CDemonActor> &it) {
            const auto *ammo = castToClass<CAmmo>(it.get());
            return (isOfClassHash(it.get(), CWeapon::kType.name_hash) &&
                    it->getActorClassName() == item->getActorClassName()) ||
                   (ammo != nullptr && ammo->getWeaponClassName() == item->getActorClassName());
        });
        if (held) {
            quitNotPorted("CInventory", "addItem's weapons held");
        }
    }
    CDemonActor &taken = *item;
    items_.push_back(std::move(item));
    taken.onPickup(owner_);
    return nullptr;
}

// The original read each heading with fgets, 254 characters at most. A version it couldn't read
// stayed the last one read, and a weapon whatever its stack held; here they are 0 and none. More
// than its items overran them. It took the carried items off the mission's list after, with
// loadItems; here each comes off as it is claimed.
// deferred: BW2's held weapon taken for the player group in play, with BW2's shared inventory
// nocedit 0x004ff400
// bw1 0x004f97a0
// bw3 0x004dc750
// nocedit 0x004ff740
void CInventory::load(CActorArchive &actor_archive) {
    common::CTextScanner &scanner = actor_archive.getScanner();
    const SActorArchiveOwners &owners = actor_archive.getOwners();
    initialize(owners.actor_classes);
    scanner.skipLine();
    scanner.skipLine();
    int version = 0;
    common::scanFormat(scanner, "%d\n", version);
    scanner.skipLine();
    int item_count = 0;
    common::scanFormat(scanner, "%d\n", item_count);
    scanner.skipLine();
    int weapon_index = -1;
    common::scanFormat(scanner, "%d\n", weapon_index);
    if (version >= kBatteryVersion) {
        scanner.skipLine();
        common::scanFormat(scanner, "%f\n", battery_charge_);
    }
    scanner.skipLine();
    if (std::cmp_greater(item_count, kMaxItems)) {
        common::displayErrorAndQuit(
            std::format("CInventory::load - {} items is more than it holds", item_count));
    }
    for (int i = 0; i < item_count; ++i) {
        std::string class_name;
        std::string actor_name;
        common::scanFormat(scanner, " %s \"%[^\"]\"\n", class_name, actor_name);
        std::unique_ptr<CDemonActor> item = owners.actors.getNextLoadedInventoryActor(actor_name);
        if (item == nullptr) {
            item = owners.actor_classes.createActorByName(class_name);
            item->setActorName(actor_name);
        }
        items_.push_back(std::move(item));
    }
    scanner.skipLine();
    for (const std::unique_ptr<CDemonActor> &item : items_) {
        item->load(scanner, owners);
    }
    if (version >= kClosedVersion) {
        scanner.skipLine();
    }
    if (weapon_index >= 0) {
        CDemonActor *held = std::cmp_less(weapon_index, items_.size())
                                ? items_[static_cast<std::size_t>(weapon_index)].get()
                                : nullptr;
        selected_weapon_ = castToClassHash(held, CWeapon::kType.name_hash);
        if (selected_weapon_ == nullptr) {
            common::displayErrorAndQuit("CInventory::load - Can't find your weapon");
        }
    }
    updateSelectedWeaponAmmoDisplay();
}

// The weapon held is its place among the items, or -1 with none, which load reads as none.
// nocedit 0x004ff210
// bw1 0x004f95b0
// bw2 0x004dc2c0
// bw3 0x004dc560
void CInventory::save(CActorArchive &actor_archive) const {
    CSaveText &save = actor_archive.getSave();
    save.write(std::format("{}{{ // Inventory\n", save.getPrefix()));
    save.indent(1);
    const auto held =
        std::ranges::find_if(items_, [this](const std::unique_ptr<CDemonActor> &item) {
            return item.get() == selected_weapon_;
        });
    const std::ptrdiff_t weapon_index =
        held == items_.end() ? kNoWeaponIndex : std::distance(items_.begin(), held);
    const std::string_view prefix = save.getPrefix();
    save.write(std::format("{}// fileVersion\n{}{}\n", prefix, prefix, kClosedVersion));
    save.write(std::format("{}// itemCount\n{}{}\n", prefix, prefix, items_.size()));
    save.write(std::format("{}// currentWeapon\n{}{}\n", prefix, prefix, weapon_index));
    save.write(std::format("{}// battery strength\n{}{:f}\n", prefix, prefix,
                           static_cast<double>(battery_charge_)));
    save.write(std::format("{}// actor name list\n", prefix));
    saveItems(save);
    save.write(std::format("{}// actor data list\n", prefix));
    for (const std::unique_ptr<CDemonActor> &item : items_) {
        item->save(save, actor_archive.getOwners());
    }
    save.indent(-1);
    save.write(std::format("{}}} // End inventory\n", save.getPrefix()));
}

// nocedit 0x004ff3b0
// bw1 0x004f9750
// bw2 0x004dc460
// bw3 0x004dc700
void CInventory::saveItems(CSaveText &save) const {
    for (const std::unique_ptr<CDemonActor> &item : items_) {
        save.write(std::format("{}{} \"{}\"\n", save.getPrefix(), item->getActorClassName(),
                               item->getActorName()));
    }
}

// The original also quits when it doesn't yet own its items, which here it does from load on, and
// checks each is an actor it made, which an object always is.
// nocedit 0x004ff780
void CInventory::setupItems() {
    for (const std::unique_ptr<CDemonActor> &item : items_) {
        item->setup();
    }
}

// nocedit 0x004ffda0
float CInventory::calculateTotalBatteryCharge(float charge_time) const {
    float rate = 1.0F / charge_time;
    for (const std::unique_ptr<CDemonActor> &item : items_) {
        if (const auto *battery = castToClass<CBattery>(item.get())) {
            rate += 1.0F / battery->getRechargeTime();
        }
    }
    return 1.0F / rate;
}

// A door with no key opens to anyone.
// deferred: a key among the items whose mask meets the door's opening it, with CKeyActor's
//   constructor and archive; any key quits until then
// deferred: "You used a key." and the owner's key-unlock.wav, or "You need the right key"
//   (bw2's "This door will not open"), when show_message is set, with CHero::tryOpenDoor
// nocedit 0x005013d0
// bw1 0x004fc240
// bw2 0x004dee70
// bw3 0x004de610
int CInventory::checkHasMatchingKey(std::uint32_t key_mask, int show_message) {
    if (key_mask == 0) {
        return 1;
    }
    for (const std::unique_ptr<CDemonActor> &item : items_) {
        if (isOfClass(item.get(), "CKeyActor")) {
            quitNotPorted("CInventory", "checkHasMatchingKey's keys");
        }
    }
    if (show_message != 0) {
        quitNotPorted("CInventory", "checkHasMatchingKey's messages");
    }
    return 0;
}

std::span<const std::unique_ptr<CDemonActor>> CInventory::getItems() const {
    return items_;
}

CDemonActor *CInventory::getSelectedWeapon() const {
    return selected_weapon_;
}

float CInventory::getBatteryCharge() const {
    return battery_charge_;
}

bool CInventory::isDetailView() const {
    return detail_view_;
}

std::span<const float, CInventory::kMaxItems> CInventory::getItemAngles() const {
    return item_angles_;
}

} // namespace nocturne::core
