#pragma once

// =============================================================================
// LOADING SCREEN — the loading pictures at the game's resolution
// =============================================================================
//
// CLevelLoader::show and showPromoScreen under NOCTURNE_AUTHENTIC_MENU=0, whose
// keeps call these at their top and carry the shipped routines. Each does as
// that did with the front end's layout (core/front_end_layout.h): the picture
// where and as large as the layout shows it, the loading moon's window placed
// and sized on the picture with it, and the promo's text scaled and centred
// on it. At 640x480 the layout is the screen, and each draws as it shipped.

struct CLevelLoader;

#ifdef __cplusplus
extern "C" {
#endif

void nocturne_level_loader_show(struct CLevelLoader *loader, int total_frames,
                                int use_custom_viewport, int image_variant);
// The loading screen after a mode set has blanked it, called as a session sets
// the game's mode with a step still to draw. Its picture is drawn again, for the
// new mode, where the shipped game left the moon alone on black until the
// mission faded in. A moon in the corner of another screen's picture, which is
// gone, is not drawn again.
void nocturne_level_loader_resume(struct CLevelLoader *loader);
// Keeps a loading screen still showing up until three seconds after it was
// shown, so a quick load does not flash by. Called with everything loaded;
// closing the window ends it.
void nocturne_level_loader_hold(struct CLevelLoader *loader);

void nocturne_promo_screen(void);

#ifdef __cplusplus
}
#endif
