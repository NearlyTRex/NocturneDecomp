// =============================================================================
// SET LIGHTS — implementation
// =============================================================================
//
// See set_lights.h, and NOCTURNE_AUTHENTIC_HOTKEYS in
// config/shim_config_authentic.h.

#include "game/set_lights.h"

#include "nocturne.h"

#include <unordered_map>

namespace {

// Each light put out, and whether it was lit before.
std::unordered_map<CDemonLight *, int> &put_out() {
    static std::unordered_map<CDemonLight *, int> lights;
    return lights;
}

} // namespace

extern "C" void nocturne_set_light_switch(CDemonLight *light, int lights_on, int cycling) {
    std::unordered_map<CDemonLight *, int> &lights = put_out();
    if (lights_on == 0) {
        lights.emplace(light, light->light_enabled_flag);
        light->light_enabled_flag = 0;
        return;
    }
    const auto found = lights.find(light);
    if (found == lights.end()) {
        return;
    }
    if (cycling == 0) {
        light->light_enabled_flag = found->second;
    }
    lights.erase(found);
}

extern "C" void nocturne_set_lights_forget(void) {
    put_out().clear();
}
