#include "platform/framelimiter.h"

#include <algorithm>
#include <chrono>
#include <cstdint>

namespace nocturne::platform {

CFrameLimiter::CFrameLimiter(IClock &clock) : clock_(clock) {}

void CFrameLimiter::setLimit(int frames_per_second) {
    limit_ = std::max(frames_per_second, kNoLimit);
}

int CFrameLimiter::getLimit() const {
    return limit_;
}

void CFrameLimiter::wait() {
    const std::uint64_t now = clock_.getCounter();
    if (limit_ == kNoLimit || !last_) {
        last_ = now;
        return;
    }
    const std::uint64_t frequency = clock_.getCounterFrequency();
    const std::uint64_t period = frequency / static_cast<std::uint64_t>(limit_);
    const std::uint64_t due = *last_ + period;
    if (now >= due) {
        last_ = now - due < period ? due : now;
        return;
    }
    clock_.sleep(std::chrono::duration<double>(static_cast<double>(due - now) /
                                               static_cast<double>(frequency)));
    last_ = due;
}

} // namespace nocturne::platform
