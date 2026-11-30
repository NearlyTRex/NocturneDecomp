#pragma once

// =============================================================================
// MESSAGE LISTS — the translations of text the shipped msglist.txt never had
// =============================================================================
//
// A localised release translates through its language POD's msglist.txt, which
// only knows the shipped game's strings. translations/nocturne/<region>/msglist.txt,
// compiled in, holds the rest in the same format and the release's codepage.
// shipped.txt beside it names the shipped files it was written for by
// XXH3-128, one a line, as recreation/data/releases/ names PODs; a line
// starting # says which. readMessageFile merges the list naming its own file,
// after the shipped entries and before they are sorted. A shipped entry always
// wins. A release with no msglist.txt (the English one), or one no list names,
// merges nothing.
//
// Gated by NOCTURNE_AUTHENTIC_MESSAGE_LISTS at the call site.

#include <stddef.h>

struct NocturneMessageList {
    const char *region;
    const unsigned char *text;
    size_t size;
    const unsigned char *shipped;
    size_t shipped_size;
};

#ifdef __cplusplus
extern "C" {
#endif

// The compiled-in lists, by region in name order. Generated from
// translations/nocturne/ by cmake/message_lists.cmake.
const struct NocturneMessageList *nocturne_message_lists(size_t *count);

// Appends the list naming `message_file`'s hash, its entries the table lacks, to
// g_MessageKeyStorage and g_MessageTextStorage, raising g_LocalizedStringCount.
// Returns the region merged, or NULL.
const char *nocturne_merge_message_lists(const char *message_file);

#ifdef __cplusplus
}
#endif
