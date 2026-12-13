#include "platform/framelimiter.h"
#include "tests/mocks/platform/mockclock.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <chrono>
#include <cstdint>
#include <type_traits>
#include <vector>

namespace nocturne::platform {
namespace {

using ::testing::NiceMock;
using ::testing::Return;

TEST(CFrameLimiter, PublicInterface) {
    static_assert(std::is_constructible_v<CFrameLimiter, IClock &>);
    static_assert(std::is_same_v<decltype(&CFrameLimiter::setLimit), void (CFrameLimiter::*)(int)>);
    static_assert(
        std::is_same_v<decltype(&CFrameLimiter::getLimit), int (CFrameLimiter::*)() const>);
    static_assert(std::is_same_v<decltype(&CFrameLimiter::wait), void (CFrameLimiter::*)()>);
}

// A clock a microsecond a tick, at the time the test sets; a sleep moves it on by as long.
class CFrameLimiterTest : public ::testing::Test {
protected:
    CFrameLimiterTest() {
        ON_CALL(clock_, getCounter()).WillByDefault([this] { return now_; });
        ON_CALL(clock_, getCounterFrequency()).WillByDefault(Return(kFrequency));
        ON_CALL(clock_, sleep).WillByDefault([this](std::chrono::duration<double> duration) {
            const auto ticks = static_cast<std::uint64_t>(
                std::chrono::round<std::chrono::microseconds>(duration).count());
            slept_.push_back(ticks);
            now_ += ticks;
        });
    }

    static constexpr std::uint64_t kFrequency = 1000000;
    // At 100 frames a second, a frame is 10,000 ticks.
    static constexpr int kLimit = 100;
    static constexpr std::uint64_t kFrame = kFrequency / kLimit;

    NiceMock<MockClock> clock_;
    std::uint64_t now_ = 0;
    std::vector<std::uint64_t> slept_;
    CFrameLimiter limiter_{clock_};
};

TEST_F(CFrameLimiterTest, ThereIsNoLimitUntilOneIsSetAndNoneBelowNothing) {
    EXPECT_EQ(limiter_.getLimit(), CFrameLimiter::kNoLimit);
    limiter_.setLimit(kLimit);
    EXPECT_EQ(limiter_.getLimit(), kLimit);
    limiter_.setLimit(-5);
    EXPECT_EQ(limiter_.getLimit(), CFrameLimiter::kNoLimit);
}

// With no limit every frame goes at once.
TEST_F(CFrameLimiterTest, WithNoLimitEveryFrameGoesAtOnce) {
    limiter_.wait();
    limiter_.wait();
    EXPECT_TRUE(slept_.empty());
}

// The first frame has none before it to wait on; one drawn quicker than the limit is held until
// its time, and the next counts from when it was due.
TEST_F(CFrameLimiterTest, AQuickFrameIsHeldUntilItsTime) {
    limiter_.setLimit(kLimit);
    now_ = 500;
    limiter_.wait();
    EXPECT_TRUE(slept_.empty());
    now_ += 3000;
    limiter_.wait();
    limiter_.wait();
    EXPECT_EQ(slept_, (std::vector<std::uint64_t>{kFrame - 3000, kFrame}));
    EXPECT_EQ(now_, 500 + (2 * kFrame));
}

// A frame a little late goes at once and keeps the count, so the next is held to make it up; one
// late by a frame or more starts the count from itself.
TEST_F(CFrameLimiterTest, ALateFrameGoesAtOnce) {
    limiter_.setLimit(kLimit);
    limiter_.wait();
    now_ += kFrame + 2000;
    limiter_.wait();
    EXPECT_TRUE(slept_.empty());
    limiter_.wait();
    EXPECT_EQ(now_, 2 * kFrame);

    now_ += (2 * kFrame) + 500;
    const std::uint64_t let_through = now_;
    limiter_.wait();
    limiter_.wait();
    EXPECT_EQ(now_, let_through + kFrame);
}

// Turned off and on again, the count starts from the last frame let through without it.
TEST_F(CFrameLimiterTest, TheCountStartsAgainWhenTheLimitIsSet) {
    limiter_.setLimit(kLimit);
    limiter_.wait();
    limiter_.setLimit(CFrameLimiter::kNoLimit);
    now_ = 7 * kFrame;
    limiter_.wait();
    limiter_.setLimit(kLimit);
    limiter_.wait();
    EXPECT_EQ(now_, 8 * kFrame);
}

} // namespace
} // namespace nocturne::platform
