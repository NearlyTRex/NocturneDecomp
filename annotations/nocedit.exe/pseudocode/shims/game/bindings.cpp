// =============================================================================
// BINDINGS — implementation
// =============================================================================
//
// See bindings.h. The labels are configureCustomKeyBindings' rows, with the
// weapon groups named the way the key bindings page names them.

#include "game/bindings.h"

#include "nocturne.h"

namespace {

struct Binding {
    const char *label;
    int CGame::*key;
};

// The shipped list, in its order; Run reads Walk under always-run.
const Binding kBindings[] = {
    {"Forward", &CGame::key_walk},
    {"Back", &CGame::key_backup},
    {"Run", &CGame::key_run},
    {"Strafe on", &CGame::key_strafe},
    {"Strafe left", &CGame::key_strafe_left},
    {"Strafe right", &CGame::key_strafe_right},
    {"Turn left", &CGame::key_left},
    {"Turn right", &CGame::key_right},
    {"Fire / Action", &CGame::key_fire},
    {"Use item", &CGame::key_use_item},
    {"Light", &CGame::key_light},
    {"Night Vision", &CGame::key_infrared},
    {"Draw", &CGame::key_draw},
    {"Point up", &CGame::key_point_up},
    {"Point down", &CGame::key_point_down},
    {"Jump", &CGame::key_jump},
    {"Select pistol weapons", &CGame::key_weapon_1},
    {"Select assault weapons", &CGame::key_weapon_2},
    {"Select flame weapons", &CGame::key_weapon_3},
    {"Select grenade weapons", &CGame::key_weapon_4},
    {"Select melee weapons", &CGame::key_weapon_5},
    {"Next weapon", &CGame::key_next_weapon},
    {"Previous weapon", &CGame::key_prev_weapon},
    {"Next item", &CGame::key_next_item},
    {"Previous item", &CGame::key_prev_item},
    {"Item description", &CGame::key_item_desc},
    {"Next ammo", &CGame::key_next_ammo},
};
static_assert(sizeof(kBindings) / sizeof(kBindings[0]) == NOCTURNE_SHIPPED_BINDING_COUNT,
              "the count bindings.h gives");

// The additions, after the shipped.
const int kMap = NOCTURNE_SHIPPED_BINDING_COUNT;
const int kViewFirst = kMap + 1;
static_assert(kViewFirst + NOCTURNE_VIEW_KEY_COUNT == NOCTURNE_BINDING_COUNT,
              "the count bindings.h gives");

} // namespace

extern "C" char *nocturne_binding_label(int index) {
    if (index == kMap) {
        return nocturne_automap_key_label();
    }
    if (index >= kViewFirst) {
        return nocturne_view_key_label(index - kViewFirst);
    }
    const char *label = kBindings[index].label;
    if (kBindings[index].key == &CGame::key_run && g_CGamePtr->always_run != 0) {
        label = "Walk";
    }
    return support_newmsg_cpp_getLocalizedString_FUN_005441f0((char *)label);
}

extern "C" int *nocturne_binding_key(int index) {
    if (index == kMap) {
        return nocturne_automap_key_binding();
    }
    if (index >= kViewFirst) {
        return nocturne_view_key_binding(index - kViewFirst);
    }
    return &(g_CGamePtr->*kBindings[index].key);
}
