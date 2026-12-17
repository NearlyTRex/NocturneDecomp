// =============================================================================
// SCREENSHOT — implementation
// =============================================================================
//
// See screenshot.h.

#include "game/screenshot.h"

#include "core/png_write.h"
#include "gl/gl_present.h"
#include "watcom/path.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <system_error>

namespace {

// What nocturne_screenshot_result answers.
constexpr int kNothingYet = 0;
constexpr int kSaved = 1;
constexpr int kNotSaved = -1;

// The most screenshots told apart within one second.
constexpr int kMostInASecond = 99;

bool s_requested = false;
int s_result = kNothingYet;

} // namespace

std::string nocturne_screenshot_name(const std::tm &when, int n) {
    char name[64];
    std::strftime(name, sizeof(name), "screenshots\\nocturne-%Y%m%d-%H%M%S", &when);
    std::string path = name;
    if (n > 1) {
        path += "-" + std::to_string(n);
    }
    return path + ".png";
}

extern "C" void nocturne_screenshot_request(void) {
    s_requested = true;
}

extern "C" void nocturne_screenshot_on_present(void) {
    if (!s_requested) {
        return;
    }
    s_requested = false;
    s_result = kNotSaved;
    unsigned char *rgb = nullptr;
    int width = 0;
    int height = 0;
    if (nocturne_gl_read_front(&rgb, &width, &height) != 0) {
        return;
    }
    const std::time_t now = std::time(nullptr);
    const std::tm when = *std::localtime(&now);
    std::error_code ec;
    for (int n = 1; n <= kMostInASecond; ++n) {
        const std::string path = watcom_resolve_fs_path(
            nocturne_screenshot_name(when, n).c_str(), WatcomPathUse::Write);
        if (std::filesystem::exists(path, ec)) {
            continue;
        }
        // The resolver makes the folder only in a user directory; with none
        // the game writes beside itself, where it may not be yet.
        std::filesystem::create_directories(std::filesystem::path(path).parent_path(), ec);
        std::FILE *out = std::fopen(path.c_str(), "wb");
        if (out != nullptr) {
            s_result = nocturne_png_write(out, rgb, width, height) ? kSaved : kNotSaved;
            static_cast<void>(std::fclose(out));
        }
        break;
    }
    std::free(rgb);
}

extern "C" int nocturne_screenshot_result(void) {
    const int result = s_result;
    s_result = kNothingYet;
    return result;
}
