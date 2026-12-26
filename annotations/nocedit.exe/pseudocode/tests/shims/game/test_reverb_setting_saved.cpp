// =============================================================================
// REVERB SETTING, SAVED — what a saved INI holds
// =============================================================================

#include "../gl/ini_support.h"
#include "game/reverb_setting.h"
#include "nocturne_test.h"

#include <filesystem>
#include <system_error>

NOCTURNE_TEST(a_reverb_saved_off_is_off) {
    std::error_code ec;
    const std::filesystem::path dir =
        std::filesystem::temp_directory_path(ec) / "nocturne_reverb_setting_saved_test";
    std::filesystem::remove_all(dir, ec);
    std::filesystem::create_directories(dir, ec);
    std::filesystem::current_path(dir, ec);
    ini_support::save("Sound", "Reverb", "0");
    CHECK_EQ(nocturne_reverb_enabled(), 0);
}

NOCTURNE_TEST_MAIN()
