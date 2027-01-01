// =============================================================================
// SAVE FORMAT, AUTHENTIC — the shipped format alone
// =============================================================================
//
// Built with NOCTURNE_AUTHENTIC_SAVE_FORMAT: each hook leaves the shipped code
// to its own way.

#include "game/save_format.h"
#include "nocturne.h"
#include "nocturne_test.h"

#include <string>

NOCTURNE_TEST(the_hooks_change_nothing) {
    char name[] = "SLOT01.NOC";
    CHECK_EQ(nocturne_save_format_write(name, sizeof(name)), 0);
    CHECK_EQ(std::string(name), std::string("SLOT01.NOC"));
    _FILE *const handle = (_FILE *)name;
    CHECK(nocturne_save_format_open(handle, name) == handle);
    CHECK(nocturne_save_format_open(nullptr, name) == nullptr);
    char extension[] = ".nsav";
    nocturne_save_format_known_extension(extension);
    CHECK_EQ(std::string(extension), std::string(".nsav"));
    CHECK(nocturne_save_format_newest(name) == name);
    CHECK_EQ(std::string(NOCTURNE_SAVE_FILE_PATTERN), std::string("*.noc"));
}

NOCTURNE_TEST_MAIN()
