#pragma once

// =============================================================================
// KEYS HELP — the quick help, listing every key there is
// =============================================================================
//
// Gated by NOCTURNE_AUTHENTIC_HOTKEYS, which carries the reasoning. F1's quick
// help, as CGame::showCustomizableKeys drew it, but listing everything: the
// function keys and their Ctrl shortcuts, every binding the key bindings page
// lists (the automap's among them), the main menu's keys, and in developer mode
// the developer's. Sized to fit three columns at the largest HUD scale that
// lets it.

struct CGame;

#ifdef __cplusplus
extern "C" {
#endif

// Draws the quick help over the frame, for `game`.
void nocturne_keys_help_render(struct CGame *game);

#ifdef __cplusplus
}
#endif
