// =============================================================================
// REVERB SETTING — [Sound] Reverb
// =============================================================================
//
// With no INI yet; test_reverb_setting_saved.cpp starts from a saved one.

#include "../gl/ini_support.h"
#include "game/reverb_setting.h"
#include "nocturne_test.h"

#include <filesystem>
#include <string>
#include <system_error>

// On until it is turned off, which the INI keeps.
NOCTURNE_TEST(the_reverb_is_on_until_it_is_turned_off) {
    std::error_code ec;
    const std::filesystem::path dir =
        std::filesystem::temp_directory_path(ec) / "nocturne_reverb_setting_test";
    std::filesystem::remove_all(dir, ec);
    std::filesystem::create_directories(dir, ec);
    std::filesystem::current_path(dir, ec);

    CHECK_EQ(nocturne_reverb_enabled(), 1);
    nocturne_reverb_enable(0);
    CHECK_EQ(nocturne_reverb_enabled(), 0);
    CHECK_EQ(ini_support::values["Sound/Reverb"], std::string("0"));
    nocturne_reverb_enable(5);
    CHECK_EQ(nocturne_reverb_enabled(), 1);
    CHECK_EQ(ini_support::values["Sound/Reverb"], std::string("1"));
}

NOCTURNE_TEST_MAIN()
