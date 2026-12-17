#pragma once

// =============================================================================
// SCENE OVERLAY — 2D drawn during the 3D pass, drawn after it
// =============================================================================
//
// Gated by NOCTURNE_AUTHENTIC_HOTKEYS. Alt+M's motion debug writes each
// character's name and motion state beside it as the character is drawn, and
// Ctrl+V's director view draws the candidate cameras' depth thumbnails and
// names as the scene ends. Both write straight into the CPU frame while the
// hardware renderer is still drawing the scene, and CGame::processFrame's
// lockFrame then reads the finished scene back over the CPU frame, so neither
// ever showed.
//
// drawText and CZThumb::render ask here first: while a scene is being drawn
// they are kept, and drawn once the frame is locked, in the order they came.

struct CZThumb;

#ifdef __cplusplus
extern "C" {
#endif

// CDemonSet::renderScene has started drawing a scene: what an earlier one
// kept and never showed is dropped.
void nocturne_scene_overlay_open(void);

// It has finished; 2D drawn from here on draws as it always did. What the
// scene kept waits for the frame to be locked.
void nocturne_scene_overlay_close(void);

// Whether drawText(text, x, y) was kept for after the scene; the text is
// copied. 0 outside a scene, when it draws as it always did.
int nocturne_scene_overlay_keep_text(char *text, int x, int y);

// The same for CZThumb::render(thumb, x, y); the thumbnail must last until
// then, as the set's pool does.
int nocturne_scene_overlay_keep_thumb(struct CZThumb *thumb, int x, int y);

// CGame::processFrame has locked the frame: what the scene kept is drawn,
// opaque, and dropped.
void nocturne_scene_overlay_draw(void);

#ifdef __cplusplus
}
#endif
