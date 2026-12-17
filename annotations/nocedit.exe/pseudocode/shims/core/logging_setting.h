#pragma once

// =============================================================================
// LOGGING SETTING — whether the nocturne_*.log files are written
// =============================================================================
//
// One switch for every subsystem's log (core/debug_log.h), kept in
// nocturne.ini as [Debug] logging. On unless the player turned it off: a bug
// report wants the logs, and they cost little.

#ifdef __cplusplus
extern "C" {
#endif

// Takes the saved setting as the switch. Called once the ini is there, as the
// game reads its own settings.
void nocturne_logging_load(void);

// Turns logging the other way and saves it. Returns 1 when it is now on.
int nocturne_logging_toggle(void);

#ifdef __cplusplus
}
#endif
