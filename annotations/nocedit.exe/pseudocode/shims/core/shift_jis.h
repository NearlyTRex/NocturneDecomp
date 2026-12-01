#pragma once

// =============================================================================
// SHIFT-JIS TEXT — the strings of a release with double-byte support on
// =============================================================================
//
// The engine's double-byte support was made for the Japanese release: with it
// on, every string is Shift-JIS (code page 932), which GDI drew on a Japanese
// Windows from CreateFontA's DEFAULT_CHARSET. This is apart from wingdi.cpp
// because Windows converts through its own headers, which nothing from include/
// may meet.

#include <string>

// The UTF-8 of `length` bytes of Shift-JIS. A byte that begins no character is
// read as CP1252, which the menu's trademark sign (0x99, drawn alone) is in
// every release. False, with `out` untouched, when the host has no converter.
bool nocturne_shift_jis_to_utf8(const char *text, int length, std::string *out);
