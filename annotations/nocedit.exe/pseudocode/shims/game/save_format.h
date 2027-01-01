#pragma once

// =============================================================================
// SAVE FORMAT — saves in the recreation's format, and out of it again
// =============================================================================
//
// Gated by NOCTURNE_AUTHENTIC_SAVE_FORMAT. At 0 the game saves .nsav files, the
// format both this build and the recreation read and write:
// research/30-save_games/spec-recreation.md. The conversions are the shared
// library's, shared/savegame/, which neither game keeps a copy of.
//
// CGame::saveGame and loadGame keep writing and reading the shipped text. The
// one is converted once its temporary file is closed, before it would have been
// compressed; the other before its magic is looked at. A .noc still loads, and
// is never written over: the save goes beside it under the same name.
//
// The shipped game can't read a .nsav. --export-save writes one out as a file
// that it can.

// The engine's stream type, not libc's.
struct _FILE;

// What the file dialog lists save\ by: .noc, and .nsav with the flag at 0.
#if NOCTURNE_AUTHENTIC_SAVE_FORMAT
#define NOCTURNE_SAVE_FILE_PATTERN "*.noc"
#else
#define NOCTURNE_SAVE_FILE_PATTERN "*.n*"
#endif

#ifdef __cplusplus
extern "C" {
#endif

// save\$$SAVE$$.TMP, the shipped text, as save\<filename> with its extension
// made .nsav, which `filename` then names. Returns 0, leaving the name as it
// was, when the text can't be converted or the file won't write: the caller
// goes on to write the shipped format.
int nocturne_save_format_write(char *filename, int filename_size);

// `file`, or for a .nsav, the shipped text of save\<filename> opened in its
// place. Null, once the player has been told why, for a file that isn't there, is
// damaged, or is another game's or a later version's.
struct _FILE *nocturne_save_format_open(struct _FILE *file, const char *filename);

// Makes an extension of .nsav read as .noc, which is what the shipped code asks
// of the save in play before it offers its name.
void nocturne_save_format_known_extension(char *extension);

// Of save\<filename>, a .noc, and the .nsav of the same name, the one written
// last, or the .nsav of two written at once; `filename` itself with neither.
char *nocturne_save_format_newest(char *filename);

// Whether the name is a .nsav's.
int nocturne_save_format_is_own(const char *filename);

// The .nsav at `path` written beside itself as its original game's own file,
// dated as it is, so the save lists go on showing the .nsav. Returns 0 when it
// wasn't, as when a file is there already. What came of it is put in `message`.
int nocturne_save_format_export(const char *path, char *message, int message_size);

// --export-save <path> (or =<path>) run. Returns the process's exit code, or -1
// without the option.
int nocturne_save_format_export_option(int argc, char **argv);

#ifdef __cplusplus
}
#endif
