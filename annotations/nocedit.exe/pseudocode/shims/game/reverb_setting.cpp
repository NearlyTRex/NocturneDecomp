// =============================================================================
// REVERB SETTING — implementation
// =============================================================================

#include "game/reverb_setting.h"

#include "core/debug_log.h"
#include "core/ini_setting.h"

namespace {

const char kIniSection[] = "Sound";
const char kIniKey[] = "Reverb";

const int kNotLoaded = -1;
int s_enabled = kNotLoaded;

} // namespace

extern "C" int nocturne_reverb_enabled(void) {
    if (s_enabled == kNotLoaded) {
        s_enabled = (int)(nocturne_ini_get_int(kIniSection, kIniKey, 1) != 0);
        DLOG("frontend", "loaded Reverb=%d", s_enabled);
    }
    return s_enabled;
}

extern "C" void nocturne_reverb_enable(int enabled) {
    s_enabled = (int)(enabled != 0);
    nocturne_ini_set_int(kIniSection, kIniKey, s_enabled);
    DLOG("frontend", "set Reverb=%d", s_enabled);
}
