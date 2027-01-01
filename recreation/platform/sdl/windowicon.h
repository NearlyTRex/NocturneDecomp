#pragma once

struct SDL_Window;

namespace nocturne::platform::sdl {

// The moon on the window and its taskbar button, the decomp's too; before the window is shown. A
// desktop that takes none leaves the window as it was.
void applyWindowIcon(SDL_Window *window);

} // namespace nocturne::platform::sdl
