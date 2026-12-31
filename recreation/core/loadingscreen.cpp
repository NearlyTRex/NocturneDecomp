#include "core/loadingscreen.h"

#include "engine/rawinput.h"
#include "platform/clock.h"

#include <algorithm>
#include <chrono>

namespace nocturne::core {
namespace {

// A held loading screen handles the window's messages this often: a 60th of a second.
constexpr double kHoldStepSeconds = 1.0 / 60.0;

} // namespace

void holdLoadingScreen(platform::IClock &clock, engine::IRawInput &raw_input, std::uint64_t shown,
                       double min_seconds) {
    if (min_seconds <= 0.0) {
        return;
    }
    const auto frequency = static_cast<double>(clock.getCounterFrequency());
    while (!raw_input.getInputDisabled()) {
        const double left =
            min_seconds - (static_cast<double>(clock.getCounter() - shown) / frequency);
        if (left <= 0.0) {
            return;
        }
        raw_input.processWindowMessages();
        clock.sleep(std::chrono::duration<double>(std::min(left, kHoldStepSeconds)));
    }
}

} // namespace nocturne::core
