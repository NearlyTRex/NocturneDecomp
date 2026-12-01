#pragma once

// =============================================================================
// CP1252 TEXT — the engine's strings as UTF-8
// =============================================================================
//
// The engine's text is CP1252, the ANSI codepage GDI rendered it with on a
// Western Windows. SDL_ttf's TTF_*Text_* entry points read their input as
// Latin-1, which agrees with CP1252 over 0x00..0x7F and 0xA0..0xFF and disagrees
// over 0x80..0x9F, where Latin-1 has unassigned C1 controls and CP1252 has the
// punctuation and symbols. The menu's trademark glyph is one of those: byte
// 0x99, which is U+2122 in CP1252 and a control in Latin-1. Converting to UTF-8
// puts every byte through the codepage the text was written in.
//
// Header-only and free of include/, so core/shift_jis.cpp can use it beside
// <windows.h>.

#include <string>

inline void nocturne_append_cp1252(std::string *out, unsigned char ch) {
    static const unsigned short kHigh[32] = {
        0x20AC, 0x0081, 0x201A, 0x0192, 0x201E, 0x2026, 0x2020, 0x2021, 0x02C6, 0x2030, 0x0160,
        0x2039, 0x0152, 0x008D, 0x017D, 0x008F, 0x0090, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022,
        0x2013, 0x2014, 0x02DC, 0x2122, 0x0161, 0x203A, 0x0153, 0x009D, 0x017E, 0x0178};
    const unsigned int cp = (ch >= 0x80 && ch <= 0x9F) ? kHigh[ch - 0x80] : ch;
    if (cp < 0x80) {
        *out += (char)cp;
    } else if (cp < 0x800) {
        *out += (char)(0xC0 | (cp >> 6));
        *out += (char)(0x80 | (cp & 0x3F));
    } else {
        *out += (char)(0xE0 | (cp >> 12));
        *out += (char)(0x80 | ((cp >> 6) & 0x3F));
        *out += (char)(0x80 | (cp & 0x3F));
    }
}

// The first `in_len` bytes of `in`, up to a NUL. A NUL ends the text here as it
// would have for GDI's renderer.
inline std::string nocturne_cp1252_to_utf8(const char *in, int in_len) {
    std::string out;
    for (int i = 0; i < in_len && in[i] != '\0'; i++)
        nocturne_append_cp1252(&out, (unsigned char)in[i]);
    return out;
}
