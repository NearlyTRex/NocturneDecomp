#pragma once

#include "common/fwd.h"
#include "common/video/presentation.h"
#include "core/fwd.h"
#include "engine/fwd.h"
#include "support/fwd.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace nocturne::core {

// What the inventory's HUD is drawn with and laid out in: the scene's picture, the scene camera
// whose space the item panels are laid out in, and the local hero whose health shows.
struct SInventoryHud {
    CInventoryAssets &assets;
    const CDFont &fonts;
    const support::CNewMsg &messages;
    const engine::IScreenDevice &screen;
    engine::C2d &two_d;
    engine::CSpecial &special;
    const engine::SGameContent &content;
    const CDemonCamera &camera;
    const CCharacter &hero;
    common::SViewport frame;
    // The script's letterbox is up.
    bool letterbox_up = false;
};

// What the item panels' models are drawn with, into the scene: the scene's renderer, the set
// that lights them, the scene camera and its tables, the trig the light turns by, and the
// frame's time, in 1/65536 seconds, it turns with.
struct SInventoryPanelOwners {
    engine::CDemonRenderer &renderer;
    CDemonSet &set;
    CDemonCamera &camera;
    SCameraTables &camera_tables;
    const engine::CMatrix &matrix;
    int delta_time = 0;
};

// What a hero carries: the items, which it owns, the weapon it holds, the ammunition counter that
// names the weapon's rounds, and its flashlight's battery.
class CInventory {
public:
    // The most items it can hold.
    static constexpr std::size_t kMaxItems = 100;
    // How long the panel a switch or a pickup shows stays up, in seconds.
    static constexpr float kDisplaySeconds = 5.0F;
    // The weapon group every weapon is in: next and previous weapon's.
    static constexpr int kAnyWeaponGroup = 5;

    // The panels start in the description view when detail_view, as BW1's and BW3's do. The
    // owner, if any, carries what it takes.
    // deferred: the inventory's 14 bitmaps, with this constructor
    // deferred: BW1's compass and SPS pictures and its 16 SPS frames, BW2's compass picture and a
    //   bitmap nothing loads, and BW3's health, mana and SPS bar pictures and its 16 SPS frames in
    //   place of Nocturne's 14, with the compass and the SPS meter
    // nocedit 0x004fcc30
    explicit CInventory(bool detail_view = false, CDemonActor *owner = nullptr);
    ~CInventory();
    CInventory(const CInventory &) = delete;
    CInventory &operator=(const CInventory &) = delete;
    CInventory(CInventory &&) = delete;
    CInventory &operator=(CInventory &&) = delete;

    // Empties it, gives each place an item can be drawn at a new angle, and makes the ammunition
    // counter.
    void initialize(CActor &classes);
    // Takes the item, its owner picking it up; hands it back when there is no room.
    [[nodiscard]] std::unique_ptr<CDemonActor> addItem(std::unique_ptr<CDemonActor> item,
                                                       bool show_tutorial_message);
    CDemonActor *findItemByName(char *item_name);
    int hasItemOfClass(char *class_name);
    // Takes the item out and hands it back, no longer selected; null when it isn't one of them.
    std::unique_ptr<CDemonActor> removeItem(const CDemonActor &item);
    // The next weapon of the group, by direction from the one held, or that weapon if one is
    // given; the weapon's panel shown either way. The weapon keys' groups each game has are in
    // research/29-blair_witch_engine_changes/weapon-groups.md.
    void selectWeapon(CDemonActor *specific_weapon, int weapon_category, int direction);
    // The next item, by direction, that is neither a weapon nor ammunition, its panel shown; the
    // first such item when none is selected.
    void selectItem(int direction);
    void cycleWeaponOfSameClass(int direction);
    // Writes the inventory as load reads it, at version 2, its items' fields written in full.
    void save(CActorArchive &actor_archive) const;
    // Each item's class and name, a line each, as the mission's and the inventory's name lists
    // write them.
    void saveItems(CSaveText &save) const;
    // Reads the inventory as an actor's file holds it: headings, its version, the item count, the
    // weapon held, the battery from version 1, each item's class and name, the items' own fields,
    // and a closing line from version 2. Items the file lists as carried are taken from the
    // mission; otherwise they are made. A held weapon that isn't one of the items is fatal.
    void load(CActorArchive &actor_archive);
    // Sets each item up, as the mission does its actors.
    void setupItems();
    int select(CDemonActor *actor_ptr);
    CGasMask *getActiveGasMask();
    // A frame of the inventory: the weapon's panel shown when its rounds change, and the panels'
    // times counted down.
    void updateInventory(float delta_time);
    // The seconds a light gun takes to charge: its own charge_time, with each battery among the
    // items charging alongside it in its own recharge time.
    [[nodiscard]] float calculateTotalBatteryCharge(float charge_time) const;
    // The weapon's panel shown, the item's put away, and the ammunition's name shown with the
    // count while asked.
    void resetWeaponSwitchTimers(bool show_ammo_name);
    // The health bar shown.
    void resetInventoryDisplayTimer();
    // The weapon's and the item's panels while they show: each its background and its item's
    // model turning in it, fading with the panel, in the box the panels' text goes in.
    void renderSelectedItems(const SInventoryHud &hud, const SInventoryPanelOwners &owners);
    // The panels' text and the health bar, over the finished scene.
    void renderAllItems(const SInventoryHud &hud) const;
    // Whether it holds a key to a door taking those; a door taking none opens to anyone.
    [[nodiscard]] int checkHasMatchingKey(std::uint32_t key_mask) const;
    void removeMatchingKeys(std::uint32_t key_mask);
    // The panels between their counts alone and their name and description; a panel up is shown
    // afresh.
    void toggleDetailView();
    // The selected health item, or else the first, used on the user, the console saying so.
    void autoUseHealthItem(CCharacter &user, engine::CConsole &console);

    [[nodiscard]] std::span<const std::unique_ptr<CDemonActor>> getItems() const;
    // One of the items, of a weapon's class; null when none is held.
    [[nodiscard]] CDemonActor *getSelectedWeapon() const;
    [[nodiscard]] float getBatteryCharge() const;
    // The panels show their items' names and descriptions.
    [[nodiscard]] bool isDetailView() const;
    // In radians, one for each place an item can be drawn at.
    [[nodiscard]] std::span<const float, kMaxItems> getItemAngles() const;

private:
    static constexpr float kFullBattery = 100.0F;

    void clear();
    [[nodiscard]] static bool isWeaponInCategory(const CDemonActor &weapon, int weapon_category);
    // Nothing when the user has over 98 of each 100 hit points; used up, the item goes.
    void useHealthItem(CHealthItem &item, CCharacter &user);
    // The item's panel shown, the weapon's put away.
    void resetItemSwitchTimers();
    // The counter takes the held weapon's rounds.
    void updateSelectedWeaponAmmoDisplay();

    // A panel's picture in the camera's space, its bottom-right corner at right and bottom: the
    // model's size and its inset from that corner.
    struct SPanelModel {
        int size = 0;
        int inset = 0;
    };
    void renderPanel(const SInventoryHud &hud, const SInventoryPanelOwners &owners,
                     CDemonActor &item, const SPanelModel &model, float spin, float timer,
                     std::array<int, 2> corner);
    // The model in a square viewport at x and y, lit by a turning light, turned spin about y,
    // and drawn through texture capture while not opaque.
    void renderItemModel(const SInventoryHud &hud, const SInventoryPanelOwners &owners,
                         CDemonActor &item, int x, int y, int size, float spin, int alpha);
    // The panels' two backgrounds in the panel texture, from the first corner to the second
    // inclusive.
    static void drawWeaponIconBackground(const SInventoryHud &hud,
                                         const SInventoryPanelOwners &owners, const CRect &rect,
                                         int alpha);
    static void drawItemIconBackground(const SInventoryHud &hud,
                                       const SInventoryPanelOwners &owners, const CRect &rect,
                                       int alpha);
    void renderWeaponText(const SInventoryHud &hud, engine::CBitFont &font) const;
    void renderItemText(const SInventoryHud &hud, engine::CBitFont &font) const;
    void renderHealthBar(const SInventoryHud &hud) const;
    [[nodiscard]] bool hasSmallPanels(const SInventoryHud &hud) const;
    // The weapon's name, description and, where the game's weapons say, the rounds it loads, as
    // the original's pistols and long guns did.
    [[nodiscard]] std::string getWeaponDescription(const SInventoryHud &hud) const;

    CDemonActor *owner_ = nullptr;
    std::vector<std::unique_ptr<CDemonActor>> items_;
    CDemonActor *selected_weapon_ = nullptr;
    CDemonActor *selected_item_ = nullptr;
    std::unique_ptr<CAmmo> ammo_;
    int cached_ammo_count_ = 0;
    float battery_charge_ = kFullBattery;
    std::array<float, kMaxItems> item_angles_{};
    bool detail_view_ = false;
    float weapon_highlight_timer_ = 0.0F;
    float item_highlight_timer_ = 0.0F;
    float inventory_display_timer_ = 0.0F;
    float ammo_detail_timer_ = 0.0F;
    // The panels' light's angle, in the trig tables' units.
    int panel_light_angle_ = 0;
};

} // namespace nocturne::core
