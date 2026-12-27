#pragma once

// =============================================================================
// REVERB SETTING — whether rooms echo
// =============================================================================
//
// The "Reverb" line in Sound Options, persisted as [Sound] Reverb: 1, the
// default, or 0. The shipped game always sent its reverb to a card that had
// one. directx/dsound.cpp asks as each reverb arrives. The menus are heard
// without any, and the session's is sent again as they close, so a change made
// there is heard from then on.

#ifdef __cplusplus
extern "C" {
#endif

// 1 for on, loaded from the INI on the first call.
int nocturne_reverb_enabled(void);

// Set and persist.
void nocturne_reverb_enable(int enabled);

#ifdef __cplusplus
}
#endif
