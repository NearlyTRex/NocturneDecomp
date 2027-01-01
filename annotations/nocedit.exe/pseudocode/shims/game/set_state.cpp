// =============================================================================
// SET STATE — implementation
// =============================================================================
//
// See set_state.h.

#include "game/set_state.h"

#include "game/save_block_lines.h"
#include "nocturne.h"
#include "shim_config.h"

#include <cstdio>

#if !NOCTURNE_AUTHENTIC_SET_STATE

namespace {

const int kAmbientVersion = 2;
const int kGroupVersion = 3;

} // namespace

extern "C" int nocturne_set_state_reads(int version) {
    return (version >= 1 && version <= kGroupVersion) ? 1 : 0;
}

// Each list has a comment line before it.
extern "C" void nocturne_set_state_cameras(CDemonSet *set, _FILE *file, int version, int count) {
    if (count < 1)
        return;
    if (version >= kAmbientVersion) {
        _fscanf(file, "%*[^\n]\n");
        for (int i = 0; i < count; i++) {
            float ambient = 0.0f;
            if (_fscanf(file, "%f\n", &ambient) == 1 && i < set->camera_count)
                set->cameras[i].ambient_value = ambient;
        }
    }
    if (version >= kGroupVersion) {
        _fscanf(file, "%*[^\n]\n");
        for (int i = 0; i < count; i++) {
            int group = 0;
            if (_fscanf(file, "%d\n", &group) == 1 && i < set->camera_count)
                set->cameras[i].camera_group = group;
        }
    }
}

NocturneBlockLines nocturne_cameras_save_lines(const CDemonSet *set) {
    NocturneBlockLines lines;
    for (int i = 0; i < set->camera_count; i++) {
        char line[64];
        std::snprintf(line, sizeof(line), "%.9g,%d", (double)set->cameras[i].ambient_value,
                      set->cameras[i].camera_group);
        lines.push_back(line);
    }
    return lines;
}

void nocturne_cameras_load_lines(const NocturneBlockLines &lines, CDemonSet *set) {
    for (int i = 0; i < set->camera_count && i < (int)lines.size(); i++) {
        float ambient = 0.0f;
        int group = 0;
        if (std::sscanf(lines[(size_t)i].c_str(), "%f,%d", &ambient, &group) == 2) {
            set->cameras[i].ambient_value = ambient;
            set->cameras[i].camera_group = group;
        }
    }
}

#else

extern "C" int nocturne_set_state_reads(int version) {
    return version == 1 ? 1 : 0;
}
extern "C" void nocturne_set_state_cameras(CDemonSet *, _FILE *, int, int) {}
NocturneBlockLines nocturne_cameras_save_lines(const CDemonSet *) {
    return NocturneBlockLines();
}
void nocturne_cameras_load_lines(const NocturneBlockLines &, CDemonSet *) {}

#endif // !NOCTURNE_AUTHENTIC_SET_STATE
