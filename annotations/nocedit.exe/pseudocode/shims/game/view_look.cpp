// =============================================================================
// VIEW LOOK — implementation
// =============================================================================
//
// See view_look.h, and NOCTURNE_AUTHENTIC_MENU in config/shim_config_authentic.h.

#include "game/view_look.h"

#include "core/ini_setting.h"
#include "nocturne.h"

#if !NOCTURNE_AUTHENTIC_MENU

namespace {

const char kIniSection[] = "Control";

// Not picked, so the movement scheme decides.
const int kUnset = -1;

// One of `count` choices kept in the ini, or `fallback` when it names none.
struct Setting {
    const char *key;
    int count;
    int fallback;
    int value;
    bool loaded;

    int get() {
        if (!loaded) {
            value = nocturne_ini_get_int(kIniSection, key, fallback);
            if (value < 0 || value >= count)
                value = fallback;
            loaded = true;
        }
        return value;
    }

    // From `from`, which is not always the value kept.
    int cycle(int from, int step) {
        value = nocturne_ini_cycle(from, step, count);
        loaded = true;
        nocturne_ini_set_int(kIniSection, key, value);
        return value;
    }
};

Setting s_stick = {"stickUpDown", NOCTURNE_STICK_COUNT, kUnset, kUnset, false};
Setting s_moved = {"movedView", NOCTURNE_VIEW_COUNT, NOCTURNE_VIEW_RETURNS, NOCTURNE_VIEW_RETURNS,
                   false};

const char *const kKeyNames[NOCTURNE_VIEW_KEY_COUNT] = {"keyViewUp", "keyViewDown"};
const int kDefaultKeys[NOCTURNE_VIEW_KEY_COUNT] = {DIK_PRIOR, DIK_NEXT};

int s_keys[NOCTURNE_VIEW_KEY_COUNT];
bool s_keys_loaded = false;

bool held(int which) {
    const int code = *nocturne_view_key_binding(which);
    return code >= 0 && code < (int)sizeof(g_KeyboardState) && g_KeyboardState[code] != '\0';
}

} // namespace

extern "C" int nocturne_view_stick_get(void) {
    const int picked = s_stick.get();
    if (picked != kUnset)
        return picked;
    return nocturne_movement_get() == NOCTURNE_MOVEMENT_CAMERA ? NOCTURNE_STICK_MOVES_VIEW
                                                               : NOCTURNE_STICK_AIMS;
}

extern "C" int nocturne_view_stick_cycle(int step) {
    return s_stick.cycle(nocturne_view_stick_get(), step);
}

extern "C" int nocturne_view_moved_get(void) {
    return s_moved.get();
}

extern "C" int nocturne_view_moved_cycle(int step) {
    return s_moved.cycle(s_moved.get(), step);
}

extern "C" int *nocturne_view_key_binding(int which) {
    if (!s_keys_loaded) {
        for (int i = 0; i < NOCTURNE_VIEW_KEY_COUNT; i++)
            s_keys[i] = nocturne_ini_get_int(kIniSection, kKeyNames[i], kDefaultKeys[i]);
        s_keys_loaded = true;
    }
    return &s_keys[which];
}

extern "C" char *nocturne_view_key_label(int which) {
    return which == NOCTURNE_VIEW_KEY_UP
               ? support_newmsg_cpp_getLocalizedString_FUN_005441f0("View up")
               : support_newmsg_cpp_getLocalizedString_FUN_005441f0("View down");
}

extern "C" void nocturne_view_keys_save(void) {
    for (int i = 0; i < NOCTURNE_VIEW_KEY_COUNT; i++)
        nocturne_ini_set_int(kIniSection, kKeyNames[i], *nocturne_view_key_binding(i));
}

extern "C" void nocturne_view_keys_restore(void) {
    for (int i = 0; i < NOCTURNE_VIEW_KEY_COUNT; i++)
        *nocturne_view_key_binding(i) = kDefaultKeys[i];
    nocturne_view_keys_save();
}

extern "C" int nocturne_view_stick_has_view(const CGame *game) {
    return game->game_control == CONTROL_MODE_GAMEPAD && game->goggles_active == 0 &&
                   nocturne_view_stick_get() == NOCTURNE_STICK_MOVES_VIEW
               ? 1
               : 0;
}

extern "C" float nocturne_view_look(const CGame *game) {
    if (nocturne_automap_owns_controls())
        return 0.0f;
    const float keys = (float)held(NOCTURNE_VIEW_KEY_UP) - (float)held(NOCTURNE_VIEW_KEY_DOWN);
    if (keys != 0.0f || !nocturne_view_stick_has_view(game))
        return keys;
    float look_y = 0.0f;
    nocturne_gamepad_axes(nullptr, nullptr, nullptr, &look_y, nullptr, nullptr);
    return -look_y;
}

#else

extern "C" int nocturne_view_stick_get(void) {
    return NOCTURNE_STICK_AIMS;
}
extern "C" int nocturne_view_stick_cycle(int) {
    return NOCTURNE_STICK_AIMS;
}
extern "C" int nocturne_view_moved_get(void) {
    return NOCTURNE_VIEW_RETURNS;
}
extern "C" int nocturne_view_moved_cycle(int) {
    return NOCTURNE_VIEW_RETURNS;
}
extern "C" int *nocturne_view_key_binding(int) {
    static int none = 0;
    return &none;
}
extern "C" char *nocturne_view_key_label(int) {
    static char none[1] = "";
    return none;
}
extern "C" void nocturne_view_keys_save(void) {}
extern "C" void nocturne_view_keys_restore(void) {}
extern "C" int nocturne_view_stick_has_view(const CGame *) {
    return 0;
}
extern "C" float nocturne_view_look(const CGame *) {
    return 0.0f;
}

#endif // !NOCTURNE_AUTHENTIC_MENU
