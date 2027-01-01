#include "common/video/framestats.h"

#include <gtest/gtest.h>

namespace nocturne::common {
namespace {

TEST(CFrameStats, NothingIsKnownBeforeHalfASecond) {
    CFrameStats stats;
    stats.addFrame(10.0);
    stats.addFrame(10.25);
    EXPECT_EQ(stats.get(), SFrameStats{});
}

TEST(CFrameStats, HalfASecondsFramesAreSummedUp) {
    CFrameStats stats;
    stats.addFrame(10.0);
    stats.addPresent(0.0625);
    stats.addFrame(10.125);
    stats.addPresent(0.0625);
    stats.addFrame(10.5);
    EXPECT_EQ(stats.get(), (SFrameStats{.frames_per_second = 4.0,
                                        .mean_seconds = 0.25,
                                        .worst_seconds = 0.375,
                                        .present_seconds = 0.0625}));
}

TEST(CFrameStats, EachHalfSecondStandsAlone) {
    CFrameStats stats;
    stats.addFrame(0.0);
    stats.addPresent(0.25);
    stats.addFrame(0.5);
    stats.addFrame(0.75);
    EXPECT_EQ(stats.get().worst_seconds, 0.5);
    stats.addFrame(1.0);
    EXPECT_EQ(stats.get(), (SFrameStats{.frames_per_second = 4.0,
                                        .mean_seconds = 0.25,
                                        .worst_seconds = 0.25,
                                        .present_seconds = 0.0}));
}

// The time it was hidden would otherwise count as one long frame.
TEST(CFrameStats, AResetForgetsTheFramesBeforeIt) {
    CFrameStats stats;
    stats.addFrame(0.0);
    stats.addFrame(0.5);
    stats.reset();
    EXPECT_EQ(stats.get(), SFrameStats{});
    stats.addFrame(100.0);
    stats.addFrame(100.5);
    EXPECT_EQ(stats.get().worst_seconds, 0.5);
}

} // namespace
} // namespace nocturne::common
