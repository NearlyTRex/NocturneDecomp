#pragma once

#include "platform/clock.h"

#include <cstdint>
#include <optional>

namespace nocturne::platform {

// The most frames shown a second. The original drew as fast as it could, which with vsync off
// on a fast machine is hundreds of frames a second, for a hot, loud machine and nothing gained.
// With a limit, each frame is held until its share of a second has passed since the last was let
// through. A frame late by a whole frame or more starts the count from itself, rather than
// hurrying the next to make it up.
class CFrameLimiter {
public:
    static constexpr int kNoLimit = 0;

    explicit CFrameLimiter(IClock &clock);

    // In frames a second; kNoLimit, or below it, for none.
    void setLimit(int frames_per_second);
    [[nodiscard]] int getLimit() const;
    // Holds the frame about to be shown until it is due; returns at once with no limit.
    void wait();

private:
    IClock &clock_;
    int limit_ = kNoLimit;
    // When the last frame was let through, by the clock's counter.
    std::optional<std::uint64_t> last_;
};

} // namespace nocturne::platform
