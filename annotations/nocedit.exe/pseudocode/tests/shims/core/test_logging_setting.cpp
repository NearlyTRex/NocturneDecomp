// =============================================================================
// LOGGING SETTING — every log on or off, kept in nocturne.ini
// =============================================================================
//
// On with nothing saved; a saved 0 is off; toggling saves the new state.

#include "../gl/ini_support.h"
#include "core/debug_log.h"
#include "core/logging_setting.h"
#include "nocturne_test.h"

#include <filesystem>
#include <string>
#include <system_error>

NOCTURNE_TEST(logging_is_on_unless_saved_off_and_a_toggle_is_saved) {
    std::error_code ec;
    const std::filesystem::path dir =
        std::filesystem::temp_directory_path(ec) / "nocturne_logging_setting_test";
    std::filesystem::remove_all(dir, ec);
    std::filesystem::create_directories(dir, ec);
    std::filesystem::current_path(dir, ec);
    nocturne_logging_load();
    CHECK(nocturne_logging_enabled());
    ini_support::save("Debug", "logging", "0");
    nocturne_logging_load();
    CHECK(!nocturne_logging_enabled());
    CHECK_EQ(nocturne_logging_toggle(), 1);
    CHECK(nocturne_logging_enabled());
    CHECK_EQ(ini_support::values["Debug/logging"], std::string("1"));
    CHECK_EQ(nocturne_logging_toggle(), 0);
    CHECK_EQ(ini_support::values["Debug/logging"], std::string("0"));
    nocturne_set_logging_enabled(true);
}

NOCTURNE_TEST_MAIN()
