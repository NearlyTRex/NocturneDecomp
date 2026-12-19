#pragma once

// =============================================================================
// SCREENSHOT — the frame on screen saved as a PNG
// =============================================================================
//
// The shipped game saved demon<n>.pcx from the software back buffer, in
// developer mode only, and with the hardware renderer that buffer holds none of
// the 3D scene. This takes the finished frame as the window shows it, upscaled
// and all, just before it is shown, into screenshots\ in the user directory,
// named by the time it was taken (core/png_write.h).

#ifdef __cplusplus
#include <ctime>
#include <string>

extern "C" {
#endif

// The next frame shown is saved.
void nocturne_screenshot_request(void);

// Saves the frame about to be shown, when one was asked for. Called by the
// present just before the swap.
void nocturne_screenshot_on_present(void);

// What came of the last request since this was last asked: 1 saved, -1 not
// saved, 0 nothing yet.
int nocturne_screenshot_result(void);

#ifdef __cplusplus
}

// The file a screenshot taken at `when` is saved as, under screenshots\; the
// `n`th of the same second (from 1) is told apart by a suffix.
std::string nocturne_screenshot_name(const std::tm &when, int n);
#endif
