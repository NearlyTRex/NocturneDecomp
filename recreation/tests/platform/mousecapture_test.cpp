#include "platform/mousecapture.h"
#include "tests/mocks/platform/mockclock.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <type_traits>

namespace nocturne::platform {
namespace {

using ::testing::NiceMock;
using ::testing::Return;

TEST(CMouseCapture, PublicInterface) {
    static_assert(std::is_constructible_v<CMouseCapture, IClock &>);
    static_assert(
        std::is_same_v<decltype(&CMouseCapture::setMode), void (CMouseCapture::*)(EMouseCapture)>);
    static_assert(std::is_same_v<decltype(&CMouseCapture::getMode),
                                 EMouseCapture (CMouseCapture::*)() const>);
    static_assert(std::is_same_v<decltype(&CMouseCapture::noteWarp), void (CMouseCapture::*)()>);
    static_assert(
        std::is_same_v<decltype(&CMouseCapture::isWanted), bool (CMouseCapture::*)(bool)>);
    static_assert(std::is_same_v<decltype(&CMouseCapture::refuse), void (CMouseCapture::*)()>);
    static_assert(
        std::is_same_v<decltype(&CMouseCapture::hold),
                       void (CMouseCapture::*)(double, double, const common::SPresentation &)>);
    static_assert(std::is_same_v<decltype(&CMouseCapture::release), void (CMouseCapture::*)()>);
    static_assert(
        std::is_same_v<decltype(&CMouseCapture::isHeld), bool (CMouseCapture::*)() const>);
    static_assert(std::is_same_v<decltype(&CMouseCapture::move),
                                 common::SPoint (CMouseCapture::*)(double, double,
                                                                   const common::SPresentation &)>);
    static_assert(
        std::is_same_v<decltype(&CMouseCapture::getPoint),
                       common::SPoint (CMouseCapture::*)(const common::SPresentation &) const>);
    static_assert(
        std::is_same_v<decltype(&CMouseCapture::place),
                       void (CMouseCapture::*)(common::SPoint, const common::SPresentation &)>);
}

// A clock a millisecond a tick, at the time the test sets.
class CMouseCaptureTest : public ::testing::Test {
protected:
    CMouseCaptureTest() {
        ON_CALL(clock_, getCounter()).WillByDefault([this] { return now_; });
        ON_CALL(clock_, getCounterFrequency()).WillByDefault(Return(kFrequency));
    }

    void warpAt(std::uint64_t now) {
        now_ = now;
        capture_.noteWarp();
    }

    static constexpr std::uint64_t kFrequency = 1000;
    // A game pixel is four window units each way.
    static constexpr common::SPresentation kScaled{.window = {.width = 1280, .height = 960},
                                                   .drawable = {.width = 1280, .height = 960},
                                                   .logical = {.width = 320, .height = 240}};

    NiceMock<MockClock> clock_;
    std::uint64_t now_ = 0;
    CMouseCapture capture_{clock_};
};

TEST_F(CMouseCaptureTest, InGameUntilSetAndNothingHeld) {
    EXPECT_EQ(capture_.getMode(), EMouseCapture::InGame);
    EXPECT_FALSE(capture_.isHeld());
    capture_.setMode(EMouseCapture::Always);
    EXPECT_EQ(capture_.getMode(), EMouseCapture::Always);
}

// Off never wants it, Always always does, and neither without the focus.
TEST_F(CMouseCaptureTest, OffAndAlwaysNeedNoWarps) {
    capture_.setMode(EMouseCapture::Off);
    EXPECT_FALSE(capture_.isWanted(true));
    capture_.setMode(EMouseCapture::Always);
    EXPECT_TRUE(capture_.isWanted(true));
    EXPECT_FALSE(capture_.isWanted(false));
}

// In game wants it once the game has warped twice within half a second, until half a second after
// the last. A lone warp, or two further apart, is a menu's.
TEST_F(CMouseCaptureTest, InGameWantsItWhileMouseLookWarps) {
    EXPECT_FALSE(capture_.isWanted(true));
    warpAt(1000);
    EXPECT_FALSE(capture_.isWanted(true));
    warpAt(1600);
    EXPECT_FALSE(capture_.isWanted(true));
    warpAt(1900);
    EXPECT_TRUE(capture_.isWanted(true));
    EXPECT_FALSE(capture_.isWanted(false));
    now_ = 2400;
    EXPECT_TRUE(capture_.isWanted(true));
    now_ = 2401;
    EXPECT_FALSE(capture_.isWanted(true));
}

// A window that could not hold the pointer is never asked again.
TEST_F(CMouseCaptureTest, ARefusalIsFinal) {
    capture_.setMode(EMouseCapture::Always);
    capture_.refuse();
    EXPECT_FALSE(capture_.isWanted(true));
}

// Held from the system's pointer, kept inside the window; let go, not held.
TEST_F(CMouseCaptureTest, HeldFromWhereTheSystemsPointerWas) {
    capture_.hold(5000.0, -5.0, kScaled);
    EXPECT_TRUE(capture_.isHeld());
    EXPECT_EQ(capture_.getPoint(kScaled), (common::SPoint{.x = 319, .y = 0}));
    capture_.release();
    EXPECT_FALSE(capture_.isHeld());
}

// Movement smaller than a game pixel adds up, and the point stays inside the window, however
// small.
TEST_F(CMouseCaptureTest, MovementAddsUpInsideTheWindow) {
    capture_.hold(100.0, 100.0, kScaled);
    EXPECT_EQ(capture_.move(1.5, 0.0, kScaled), (common::SPoint{.x = 25, .y = 25}));
    EXPECT_EQ(capture_.move(1.5, 0.0, kScaled), (common::SPoint{.x = 25, .y = 25}));
    EXPECT_EQ(capture_.move(1.0, 0.0, kScaled), (common::SPoint{.x = 26, .y = 25}));
    EXPECT_EQ(capture_.move(-1e6, 1e6, kScaled), (common::SPoint{.x = 0, .y = 239}));
    constexpr common::SPresentation kNoWindow{};
    capture_.move(5.0, 5.0, kNoWindow);
    EXPECT_EQ(capture_.getPoint(kScaled), (common::SPoint{.x = 0, .y = 0}));
}

// Placing keeps what was left over within the pixel, so the next movement still counts it.
TEST_F(CMouseCaptureTest, PlacingKeepsWhatWasLeftOver) {
    capture_.hold(101.0, 100.0, kScaled);
    capture_.place({.x = 25, .y = 25}, kScaled);
    EXPECT_EQ(capture_.getPoint(kScaled), (common::SPoint{.x = 25, .y = 25}));
    capture_.place({.x = 30, .y = 25}, kScaled);
    EXPECT_EQ(capture_.getPoint(kScaled), (common::SPoint{.x = 30, .y = 25}));
    EXPECT_EQ(capture_.move(2.0, 0.0, kScaled), (common::SPoint{.x = 30, .y = 25}));
    EXPECT_EQ(capture_.move(1.0, 0.0, kScaled), (common::SPoint{.x = 31, .y = 25}));
}

// Past the frame's edge in a letterbox the leftover is more than a pixel; the point is then the
// middle of the asked-for pixel, across or down.
TEST_F(CMouseCaptureTest, PlacingFromALetterboxBarLandsOnThePixel) {
    constexpr common::SPresentation kPillarbox{.window = {.width = 1000, .height = 480},
                                               .drawable = {.width = 1000, .height = 480},
                                               .logical = {.width = 640, .height = 480}};
    capture_.hold(900.0, 100.0, kPillarbox);
    EXPECT_EQ(capture_.getPoint(kPillarbox), (common::SPoint{.x = 639, .y = 100}));
    capture_.place({.x = 50, .y = 100}, kPillarbox);
    EXPECT_EQ(capture_.getPoint(kPillarbox), (common::SPoint{.x = 50, .y = 100}));

    constexpr common::SPresentation kLetterbox{.window = {.width = 640, .height = 1000},
                                               .drawable = {.width = 640, .height = 1000},
                                               .logical = {.width = 640, .height = 480}};
    capture_.hold(50.0, 900.0, kLetterbox);
    EXPECT_EQ(capture_.getPoint(kLetterbox), (common::SPoint{.x = 50, .y = 479}));
    capture_.place({.x = 50, .y = 10}, kLetterbox);
    EXPECT_EQ(capture_.getPoint(kLetterbox), (common::SPoint{.x = 50, .y = 10}));
}

} // namespace
} // namespace nocturne::platform
