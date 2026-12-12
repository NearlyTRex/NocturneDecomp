#include "core/game/acttime.h"

#include <gtest/gtest.h>

namespace nocturne::core {
namespace {

TEST(ActTime, NoTimeIsAllZeros) {
    EXPECT_EQ(formatActTime(0.0F), "00:00:00.00");
}

// An hour, two minutes and five and a half seconds.
TEST(ActTime, EachPartIsGivenTwoDigits) {
    EXPECT_EQ(formatActTime(3725.5F), "01:02:05.50");
}

// Each part is chopped, never rounded up: a hair under a minute is still 59 seconds, and the
// hundredths are cut from the float nearest 59.999.
TEST(ActTime, EachPartIsChoppedToAWhole) {
    EXPECT_EQ(formatActTime(59.999F), "00:00:59.99");
    EXPECT_EQ(formatActTime(3599.75F), "00:59:59.75");
}

// The original's reciprocals fell short here: 00:59:60.00 and 00:00:60.00.
TEST(ActTime, AWholeHourOrMinuteRollsOver) {
    EXPECT_EQ(formatActTime(3600.0F), "01:00:00.00");
    EXPECT_EQ(formatActTime(60.0F), "00:01:00.00");
}

TEST(ActTime, AHundredHoursTakeThreeDigits) {
    EXPECT_EQ(formatActTime(360000.0F), "100:00:00.00");
}

} // namespace
} // namespace nocturne::core
