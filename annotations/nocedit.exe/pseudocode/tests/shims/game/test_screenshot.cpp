// =============================================================================
// SCREENSHOT — the frame shown saved under screenshots\, named by the time
// =============================================================================
//
// Only a frame asked for is saved, once; it goes in screenshots\ in the
// working directory (no user directory here), named for the second it was
// taken, a second in the same second told apart; and each way it can fail is
// reported once. The clock is the real one, so a test that needs a name taken
// fills every name the next few seconds could give.

#include "game/screenshot.h"
#include "nocturne_test.h"
#include "screenshot_support.h"

#include <ctime>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>

namespace {

namespace fs = std::filesystem;
using screenshot_support::stand;

// How far past the clock names are taken, for the seconds a test could still
// be running in after taking them.
constexpr int kSecondsAhead = 2;

// A fresh working directory with nothing in it.
void fresh(const char *name) {
    std::error_code ec;
    const fs::path dir = fs::temp_directory_path(ec) / name;
    fs::remove_all(dir, ec);
    fs::create_directories(dir, ec);
    fs::current_path(dir, ec);
    stand = screenshot_support::Stand();
    static_cast<void>(nocturne_screenshot_result());
}

// `name` with its directory separator as this host writes it.
fs::path on_disk(const std::string &name) {
    std::string path = name;
    for (char &c : path) {
        if (c == '\\')
            c = '/';
    }
    return fs::path(path);
}

// Takes names 1 to `last` for each second from now until kSecondsAhead past
// the clock, however long the taking takes (seconds, on Windows under full page
// heap); the seconds it took them for.
int take_names(int last) {
    std::error_code ec;
    fs::create_directories("screenshots", ec);
    const std::time_t first = std::time(nullptr);
    std::time_t then = first;
    for (; then <= std::time(nullptr) + kSecondsAhead; ++then) {
        const std::tm when = *std::localtime(&then);
        for (int n = 1; n <= last; ++n)
            std::ofstream(on_disk(nocturne_screenshot_name(when, n))) << "taken";
    }
    return (int)(then - first);
}

int files_in_screenshots() {
    std::error_code ec;
    int count = 0;
    for (const auto &entry : fs::directory_iterator("screenshots", ec)) {
        static_cast<void>(entry);
        ++count;
    }
    return count;
}

} // namespace

NOCTURNE_TEST(a_name_is_the_time_and_a_second_in_the_same_second_is_numbered) {
    std::tm when = {};
    when.tm_year = 126;
    when.tm_mon = 11;
    when.tm_mday = 13;
    when.tm_hour = 9;
    when.tm_min = 5;
    when.tm_sec = 7;
    CHECK_EQ(nocturne_screenshot_name(when, 1),
             std::string("screenshots\\nocturne-20261213-090507.png"));
    CHECK_EQ(nocturne_screenshot_name(when, 2),
             std::string("screenshots\\nocturne-20261213-090507-2.png"));
}

NOCTURNE_TEST(nothing_is_saved_unless_asked) {
    fresh("nocturne_screenshot_unasked");
    nocturne_screenshot_on_present();
    CHECK_EQ(stand.writes, 0);
    CHECK_EQ(nocturne_screenshot_result(), 0);
}

// Asked once, the next frame is saved at the frame's size, and the one after
// is not; the result is told once.
NOCTURNE_TEST(the_frame_asked_for_is_saved_once) {
    fresh("nocturne_screenshot_saved");
    nocturne_screenshot_request();
    nocturne_screenshot_on_present();
    nocturne_screenshot_on_present();
    CHECK_EQ(stand.writes, 1);
    CHECK_EQ(stand.written_width, 4);
    CHECK_EQ(stand.written_height, 2);
    CHECK_EQ(files_in_screenshots(), 1);
    CHECK_EQ(nocturne_screenshot_result(), 1);
    CHECK_EQ(nocturne_screenshot_result(), 0);
}

// A name already taken is passed over for the next number.
NOCTURNE_TEST(a_taken_name_is_passed_over) {
    fresh("nocturne_screenshot_numbered");
    const int seconds = take_names(1);
    nocturne_screenshot_request();
    nocturne_screenshot_on_present();
    CHECK_EQ(nocturne_screenshot_result(), 1);
    CHECK_EQ(files_in_screenshots(), (seconds * 1) + 1);
    bool numbered = false;
    std::error_code ec;
    for (const auto &entry : fs::directory_iterator("screenshots", ec)) {
        const std::string name = entry.path().filename().string();
        numbered = numbered || name.find("-2.png") != std::string::npos;
    }
    CHECK(numbered);
}

NOCTURNE_TEST(a_frame_that_cannot_be_read_is_not_saved) {
    fresh("nocturne_screenshot_unread");
    stand.read_fails = true;
    nocturne_screenshot_request();
    nocturne_screenshot_on_present();
    CHECK_EQ(stand.writes, 0);
    CHECK_EQ(nocturne_screenshot_result(), -1);
}

NOCTURNE_TEST(a_write_that_fails_is_not_saved) {
    fresh("nocturne_screenshot_unwritten");
    stand.write_fails = true;
    nocturne_screenshot_request();
    nocturne_screenshot_on_present();
    CHECK_EQ(stand.writes, 1);
    CHECK_EQ(nocturne_screenshot_result(), -1);
}

// screenshots is a file, so nothing can be made in it.
NOCTURNE_TEST(a_file_that_cannot_be_made_is_not_saved) {
    fresh("nocturne_screenshot_unmade");
    std::ofstream("screenshots") << "in the way";
    nocturne_screenshot_request();
    nocturne_screenshot_on_present();
    CHECK_EQ(stand.writes, 0);
    CHECK_EQ(nocturne_screenshot_result(), -1);
}

// Every name the second allows already taken, none is overwritten.
NOCTURNE_TEST(a_second_with_every_name_taken_saves_nothing) {
    fresh("nocturne_screenshot_full");
    const int seconds = take_names(99);
    nocturne_screenshot_request();
    nocturne_screenshot_on_present();
    CHECK_EQ(stand.writes, 0);
    CHECK_EQ(nocturne_screenshot_result(), -1);
    CHECK_EQ(files_in_screenshots(), seconds * 99);
}

NOCTURNE_TEST_MAIN()
