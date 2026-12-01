// =============================================================================
// SHIFT-JIS TEXT — the Japanese release's strings as UTF-8
// =============================================================================

#include "core/shift_jis.h"
#include "nocturne_test.h"

#include <string>

#if defined(__GLIBC__)
#include <dlfcn.h>
#include <iconv.h>

namespace {
bool s_fail_open = false;
} // namespace

// The test binary's iconv_open comes before the C library's, so the converter
// can be made to be missing, as on a host built without its tables.
extern "C" iconv_t iconv_open(const char *to, const char *from) {
    using Fn = iconv_t (*)(const char *, const char *);
    static const Fn forward = reinterpret_cast<Fn>(dlsym(RTLD_NEXT, "iconv_open"));
    if (s_fail_open) {
        s_fail_open = false;
        return reinterpret_cast<iconv_t>(-1);
    }
    return forward(to, from);
}
#endif

namespace {

std::string convert(const std::string &text) {
    std::string out = "untouched";
    CHECK(nocturne_shift_jis_to_utf8(text.data(), (int)text.size(), &out));
    return out;
}

} // namespace

// msglist.txt's first line, "The door is locked from the other side." in Japanese.
NOCTURNE_TEST(shift_jis_reads_as_its_characters) {
    CHECK_EQ(convert("Door \x82\xb1\x82\xcc\x94\xe0"),
             std::string("Door \xE3\x81\x93\xE3\x81\xAE\xE6\x89\x89"));
    // Code page 932's own: the half-width katakana and NEC's circled numbers.
    CHECK_EQ(convert("\xb1\x87\x40"), std::string("\xEF\xBD\xB1\xE2\x91\xA0"));
    CHECK_EQ(convert(""), std::string());
}

// More than one pass of the converter's buffer comes out whole.
NOCTURNE_TEST(a_long_string_is_converted_whole) {
    std::string many;
    std::string expected;
    for (int i = 0; i < 200; ++i) {
        many += "\x82\xa0";
        expected += "\xE3\x81\x82";
    }
    CHECK_EQ(convert(many), expected);
}

// A byte that begins no character, or a lead byte the text ends on, reads as
// CP1252 and the rest still reads: the menu's trademark sign is 0x99 alone.
NOCTURNE_TEST(a_byte_that_begins_no_character_reads_as_cp1252) {
    CHECK_EQ(convert("\x99"), std::string("\xE2\x84\xA2"));
    CHECK_EQ(convert(std::string("a\xa0") + "b"), std::string("a\xC2\xA0") + "b");
    CHECK_EQ(convert("a\x82"), std::string("a\xE2\x80\x9A"));
}

#if defined(__GLIBC__)
// Without a converter there is no answer, and the caller keeps its own.
NOCTURNE_TEST(without_a_converter_there_is_no_answer) {
    s_fail_open = true;
    std::string out = "untouched";
    CHECK(!nocturne_shift_jis_to_utf8("\x82\xa0", 2, &out));
    CHECK_EQ(out, std::string("untouched"));
}
#endif

NOCTURNE_TEST_MAIN()
