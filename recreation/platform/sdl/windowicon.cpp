#include "platform/sdl/windowicon.h"

#include "icon/window_icon_moon.h"

#include <SDL3/SDL.h>
#include <iterator>
#include <memory>
#include <vector>

namespace nocturne::platform::sdl {
namespace {

constexpr int kBytesPerPixel = 4;

} // namespace

void applyWindowIcon(SDL_Window *window) {
    std::vector<unsigned char> pixels(std::begin(NOCTURNE_ICON_RGBA), std::end(NOCTURNE_ICON_RGBA));
    const std::unique_ptr<SDL_Surface, decltype(&SDL_DestroySurface)> icon(
        SDL_CreateSurfaceFrom(NOCTURNE_ICON_WIDTH, NOCTURNE_ICON_HEIGHT, SDL_PIXELFORMAT_RGBA32,
                              pixels.data(), NOCTURNE_ICON_WIDTH * kBytesPerPixel),
        &SDL_DestroySurface);
    if (icon) {
        SDL_SetWindowIcon(window, icon.get());
    }
}

} // namespace nocturne::platform::sdl
