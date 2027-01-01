#pragma once

// =============================================================================
// BINDINGS — the keys a player binds, in the order the game lists them
// =============================================================================
//
// The shipped bindings, as configureCustomKeyBindings and the quick help list
// them, then the automap's and the two that move the view (game/view_look.h).
// One table, so the key bindings page and the quick help cannot disagree about
// what there is to bind.

// The shipped bindings, without the additions.
#define NOCTURNE_SHIPPED_BINDING_COUNT 27
// And with them.
#define NOCTURNE_BINDING_COUNT (NOCTURNE_SHIPPED_BINDING_COUNT + 3)

#ifdef __cplusplus
extern "C" {
#endif

// Binding `index`'s name, translated: Run reads Walk under always-run, and an
// addition's is empty when its flag leaves it out.
char *nocturne_binding_label(int index);

// Where binding `index`'s code is kept.
int *nocturne_binding_key(int index);

#ifdef __cplusplus
}
#endif
