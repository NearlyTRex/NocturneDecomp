// =============================================================================
// INI SETTING — the empty nocturne.ini an install without one is given
// =============================================================================

#include "core/ini_setting.h"
#include "nocturne_test.h"
#include "watcom/path.h"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <system_error>

namespace {

namespace fs = std::filesystem;

// A fresh directory, made the working one, with the roots cleared.
fs::path fresh(const char *name) {
    std::error_code ec;
    const fs::path dir = fs::temp_directory_path(ec) / name;
    fs::remove_all(dir, ec);
    fs::create_directories(dir, ec);
    fs::current_path(dir, ec);
    watcom_set_path_roots({});
    return dir;
}

std::string contents(const fs::path &path) {
    std::ifstream in(path, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
}

} // namespace

// The installer's file: its first line, the Stranger as the hero, and the DOS
// end-of-file byte it closes with, 1108 bytes in all.
NOCTURNE_TEST(an_install_without_an_ini_is_given_the_installers) {
    const fs::path dir = fresh("nocturne_ini_create_missing");
    fs::create_directories(dir / "system");
    CHECK_EQ(nocturne_ini_exists(), 0);
    nocturne_ini_create();
    CHECK_EQ(nocturne_ini_exists(), 1);
    const std::string ini = contents(dir / "system" / "nocturne.ini");
    CHECK_EQ(ini.size(), (size_t)1108);
    CHECK_EQ(ini.substr(0, 21), std::string("; Nocturne settings\r\n"));
    CHECK(ini.find("\r\nheroNumber=2\r\n") != std::string::npos);
    CHECK_EQ(ini.back(), '\x1a');
}

NOCTURNE_TEST(an_ini_that_is_there_is_left_as_it_is) {
    const fs::path dir = fresh("nocturne_ini_create_present");
    fs::create_directories(dir / "SYSTEM");
    std::ofstream(dir / "SYSTEM" / "nocturne.ini", std::ios::binary)
        << "[Graphics]\ngamePIXX=800\n";
    nocturne_ini_create();
    CHECK_EQ(contents(dir / "SYSTEM" / "nocturne.ini"), std::string("[Graphics]\ngamePIXX=800\n"));
}

// The data directory's copy is the one a read takes, so the user directory gets no empty one
// to hide it behind.
NOCTURNE_TEST(the_data_directorys_ini_is_not_hidden_behind_an_empty_one) {
    const fs::path dir = fresh("nocturne_ini_create_roots");
    fs::create_directories(dir / "data" / "system");
    fs::create_directories(dir / "user");
    std::ofstream(dir / "data" / "system" / "nocturne.ini") << "[Graphics]\n";
    watcom_set_path_roots({(dir / "data").string(), (dir / "user").string()});
    nocturne_ini_create();
    CHECK(!fs::exists(dir / "user" / "system" / "nocturne.ini"));
    watcom_set_path_roots({});
}

// Where the file can't be made, nothing is, and readIniData's own check reports it.
NOCTURNE_TEST(an_ini_that_cant_be_made_is_left_to_the_games_check) {
    const fs::path dir = fresh("nocturne_ini_create_blocked");
    std::ofstream(dir / "system") << "a file where the folder should be";
    nocturne_ini_create();
    CHECK_EQ(nocturne_ini_exists(), 0);
}

NOCTURNE_TEST_MAIN()
