// =============================================================================
// FRAME LIMIT — each frame held until a frame's time has passed since the last
// =============================================================================
//
// The wait remembers when it last let a frame through, so the tests run in
// order, each from where the one before left the clock. At 100 frames a second
// a frame is 10,000 of the stand's ticks, a microsecond each.

#include "frame_clock_support.h"
#include "gl/frame_limit.h"
#include "nocturne_test.h"

#include <vector>

namespace {

using frame_clock::stand;

constexpr int kLimit = 100;
constexpr unsigned long long kFrame = frame_clock::kFrequency / kLimit;

} // namespace

// The first frame has none before it to wait on.
NOCTURNE_TEST(the_first_frame_goes_at_once) {
    stand.limit = kLimit;
    nocturne_frame_limit_wait();
    CHECK(stand.delays.empty());
    CHECK_EQ(stand.counter, 50ull);
}

// A frame drawn quicker than the limit is held until its time, asleep until
// the last two milliseconds and watching the clock for those; the next counts
// from when this one was due.
NOCTURNE_TEST(a_quick_frame_is_held_until_its_time) {
    stand.counter += 3000;
    nocturne_frame_limit_wait();
    CHECK(stand.delays == std::vector<unsigned>({4}));
    CHECK_EQ(stand.counter, 50 + kFrame);
    nocturne_frame_limit_wait();
    CHECK(stand.delays == std::vector<unsigned>({4, 7}));
    CHECK_EQ(stand.counter, 50 + (2 * kFrame));
}

// A frame a little late goes at once and keeps the count, so the next is held
// to make it up; one late by a frame or more starts the count from itself.
NOCTURNE_TEST(a_late_frame_goes_at_once) {
    stand.delays.clear();
    stand.counter += 12000;
    nocturne_frame_limit_wait();
    CHECK(stand.delays.empty());
    nocturne_frame_limit_wait();
    CHECK_EQ(stand.counter, 50 + (4 * kFrame));

    stand.counter += 25000;
    const unsigned long long let_through = stand.counter + stand.read_cost;
    nocturne_frame_limit_wait();
    nocturne_frame_limit_wait();
    CHECK_EQ(stand.counter, let_through + kFrame);
}

// With no limit every frame goes at once, and the count starts again from the
// last of them when one is set.
NOCTURNE_TEST(with_no_limit_every_frame_goes_at_once) {
    stand.delays.clear();
    stand.limit = 0;
    nocturne_frame_limit_wait();
    nocturne_frame_limit_wait();
    CHECK(stand.delays.empty());
    const unsigned long long last = stand.counter;
    stand.limit = kLimit;
    nocturne_frame_limit_wait();
    CHECK_EQ(stand.counter, last + kFrame);
}

NOCTURNE_TEST_MAIN()
