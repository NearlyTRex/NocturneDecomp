// =============================================================================
// LOGGING SETTING — implementation
// =============================================================================
//
// See logging_setting.h.

#include "core/logging_setting.h"

#include "core/debug_log.h"
#include "core/ini_setting.h"

namespace {

const char kIniSection[] = "Debug";
const char kIniKey[] = "logging";

} // namespace

extern "C" void nocturne_logging_load(void) {
    nocturne_set_logging_enabled(nocturne_ini_get_int(kIniSection, kIniKey, 1) != 0);
}

extern "C" int nocturne_logging_toggle(void) {
    const bool enabled = !nocturne_logging_enabled();
    nocturne_set_logging_enabled(enabled);
    nocturne_ini_set_int(kIniSection, kIniKey, enabled ? 1 : 0);
    return enabled ? 1 : 0;
}
