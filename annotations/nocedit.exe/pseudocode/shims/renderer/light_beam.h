#pragma once

// =============================================================================
// LIGHT BEAM — the flashlight's beam, seen from in front of it
// =============================================================================
//
// Support for NOCTURNE_AUTHENTIC_LIGHT_BEAM (see shim_config_authentic.h), which
// has why the shipped beam shows its layers. This draws the same beam in more of
// them, each marked for the renderer to spread its rounding by and to fade out
// before the scenery it meets (nocturne_trigl_device_set_layer).

struct CDemonLight;

#ifdef __cplusplus
extern "C" {
#endif

// The hook, at the top of CDemonLight::renderVolumetricLightShaft. 1 when it has
// stood in for the rest of it, 0 when the software renderer is to draw it as
// shipped: that one has no shader to spread the rounding.
int nocturne_light_beam_render(const struct CDemonLight *light);

#ifdef __cplusplus
}
#endif
