#pragma once

// =============================================================================
// SHADOW GLOBALS SUPPORT — the display's buffers, and the game under the filter
// =============================================================================

#include "nocturne.h"

namespace shadow_support {

// What the renderer's alpha mask is: set, the scene is a mirror's.
extern int alpha_mask;

// The pixel the beam's shape is drawn over, and the depth it has there.
extern int beam_row;
extern int beam_left;
extern int beam_right;
extern int beam_depth;

// The lights whose shape was drawn.
extern int beams_drawn;

// Everything back to nothing drawn.
void reset();

} // namespace shadow_support
