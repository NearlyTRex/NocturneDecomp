// Includes <windows.h> and nothing from include/, as crash_report.cpp does.
#include "core/shift_jis.h"

#include "core/cp1252.h"

#if defined(_WIN32)

#include <windows.h>

namespace {

constexpr UINT kShiftJisCodePage = 932;

// A byte that begins a two-byte Shift-JIS character.
bool is_lead_byte(unsigned char byte) {
    return (byte >= 0x81 && byte <= 0x9F) || (byte >= 0xE0 && byte <= 0xFC);
}

bool append_character(const char *character, int length, std::string *out) {
    wchar_t utf16[2];
    const int wide = MultiByteToWideChar(kShiftJisCodePage, MB_ERR_INVALID_CHARS, character, length,
                                         utf16, 2);
    if (wide == 0)
        return false;
    char utf8[8];
    const int bytes = WideCharToMultiByte(CP_UTF8, 0, utf16, wide, utf8, sizeof(utf8), nullptr, nullptr);
    out->append(utf8, static_cast<size_t>(bytes));
    return true;
}

} // namespace

bool nocturne_shift_jis_to_utf8(const char *text, int length, std::string *out) {
    std::string utf8;
    int at = 0;
    while (at < length) {
        const unsigned char byte = static_cast<unsigned char>(text[at]);
        const int width = is_lead_byte(byte) && at + 1 < length ? 2 : 1;
        if (append_character(text + at, width, &utf8)) {
            at += width;
            continue;
        }
        nocturne_append_cp1252(&utf8, byte);
        ++at;
    }
    *out = std::move(utf8);
    return true;
}

#else

#include <cerrno>
#include <cstddef>
#include <iconv.h>

namespace {
// What iconv calls code page 932, the Microsoft Shift-JIS Windows used.
constexpr const char *kShiftJis = "CP932";
} // namespace

bool nocturne_shift_jis_to_utf8(const char *text, int length, std::string *out) {
    iconv_t converter = iconv_open("UTF-8", kShiftJis);
    if (converter == reinterpret_cast<iconv_t>(-1))
        return false;
    std::string utf8;
    char *in = const_cast<char *>(text);
    size_t left = length > 0 ? static_cast<size_t>(length) : 0;
    while (left > 0) {
        char buffer[256];
        char *written = buffer;
        size_t room = sizeof(buffer);
        const size_t rc = iconv(converter, &in, &left, &written, &room);
        utf8.append(buffer, static_cast<size_t>(written - buffer));
        // A full buffer only means another pass; anything else is a byte that
        // begins no character, or a lead byte the text ends on.
        if (rc == static_cast<size_t>(-1) && errno != E2BIG) {
            nocturne_append_cp1252(&utf8, static_cast<unsigned char>(*in));
            ++in;
            --left;
        }
    }
    iconv_close(converter);
    *out = std::move(utf8);
    return true;
}

#endif
