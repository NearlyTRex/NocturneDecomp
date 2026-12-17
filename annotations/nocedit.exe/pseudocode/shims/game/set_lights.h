#pragma once

// =============================================================================
// SET LIGHTS — the developer's Ctrl+H, back on as well as off
// =============================================================================
//
// Gated by NOCTURNE_AUTHENTIC_HOTKEYS. Ctrl+H flips the set's lights switch
// (CDemonSet's set_lights_enabled), and while it is off C3DSLight::process
// puts out every light a set light drives. Turned back on, only a light that
// blinks on a cycle came back, as the cycle sets it again each frame; a steady
// one stayed out for the rest of the set. Here each light put out is
// remembered as it was, and given back when the switch is on again.

struct CDemonLight;

#ifdef __cplusplus
extern "C" {
#endif

// What C3DSLight::process does last for `light`: put it out while
// `lights_on` is 0, and once it is on again give it back as it was, unless
// `cycling`, when the cycle has just set it.
void nocturne_set_light_switch(struct CDemonLight *light, int lights_on, int cycling);

// Forgets every light put out, for a new set whose lights may sit where the
// last one's did. Called as a set is built.
void nocturne_set_lights_forget(void);

#ifdef __cplusplus
}
#endif
