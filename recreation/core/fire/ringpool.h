#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <span>

namespace nocturne::core {

// A fixed number of effects, given out in turn, the oldest again once all have been.
template <typename T, std::size_t Size>
class CRingPool {
public:
    // The next to use, as whoever had it left it.
    [[nodiscard]] T &take() {
        T &item = items_.at(next_);
        next_ = (next_ + 1) % Size;
        used_ = std::max(used_, next_ == 0 ? Size : next_);
        return item;
    }

    // From the first again, none given out.
    void restart() {
        next_ = 0;
        used_ = 0;
    }

    // Those given out since the last restart.
    [[nodiscard]] std::span<T> getUsed() {
        return std::span(items_).first(used_);
    }

    [[nodiscard]] std::span<const T> getUsed() const {
        return std::span(items_).first(used_);
    }

private:
    std::array<T, Size> items_{};
    std::size_t next_ = 0;
    std::size_t used_ = 0;
};

} // namespace nocturne::core
