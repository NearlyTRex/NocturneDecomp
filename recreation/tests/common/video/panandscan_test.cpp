#include "common/video/panandscan.h"

#include <gtest/gtest.h>

#include <cmath>
#include <optional>

namespace nocturne::common {
namespace {

// A 16:9 screen shows 360 of the scene's 480 rows, so the crop's top runs from 0 to 120.
constexpr SExtent kWide{.width = 1280, .height = 720};
constexpr float kCentre = 60.0F;
constexpr float kBottom = 120.0F;
// The focus in the middle of the scene, which the crop's centre shows in its own.
constexpr float kMiddleRow = 240.0F;
constexpr float kFrame = 0.1F;

class CPanAndScanTest : public ::testing::Test {
protected:
    void frames(int count) {
        for (int frame = 0; frame < count; ++frame) {
            crop_.track(scene_);
        }
    }

    [[nodiscard]] float top() const {
        return crop_.getTop().value_or(-1.0F);
    }

    CPanAndScan crop_;
    SPanAndScanScene scene_{
        .screen = kWide, .camera = 1, .focus_row = kMiddleRow, .seconds = kFrame};
};

TEST_F(CPanAndScanTest, HasNoTopBeforeAScene) {
    EXPECT_EQ(crop_.getTop(), std::nullopt);
}

// A screen shown whole isn't tracked.
TEST_F(CPanAndScanTest, AScreenThatIsntCroppedLeavesItAlone) {
    scene_.screen = {.width = 1280, .height = 960};
    frames(1);
    EXPECT_EQ(crop_.getTop(), std::nullopt);
}

// At once, held to the shot.
TEST_F(CPanAndScanTest, ACutIsPlacedOnTheFocus) {
    scene_.focus_row = 250.0F;
    frames(1);
    EXPECT_FLOAT_EQ(top(), 70.0F);
    scene_.camera = 2;
    scene_.focus_row = 400.0F;
    frames(1);
    EXPECT_FLOAT_EQ(top(), kBottom);
    scene_.camera = 3;
    scene_.focus_row = 20.0F;
    frames(1);
    EXPECT_FLOAT_EQ(top(), 0.0F);
}

TEST_F(CPanAndScanTest, AFocusOutOfShotHoldsItAndACutWithoutOneCentresIt) {
    scene_.focus_row = 400.0F;
    frames(1);
    scene_.focus_row = std::nullopt;
    frames(5);
    EXPECT_FLOAT_EQ(top(), kBottom);
    scene_.camera = 2;
    frames(1);
    EXPECT_FLOAT_EQ(top(), kCentre);
}

// Sixteen rows either way move nothing; past them the rest is closed at six a second.
TEST_F(CPanAndScanTest, FollowsTheFocusPastADeadBand) {
    frames(1);
    scene_.focus_row = kMiddleRow + 16.0F;
    frames(1);
    EXPECT_FLOAT_EQ(top(), kCentre);
    scene_.focus_row = kMiddleRow + 36.0F;
    frames(1);
    const float closed = 20.0F * (1.0F - std::exp(-0.6F));
    EXPECT_FLOAT_EQ(top(), kCentre + closed);
}

// A long frame is a tenth of a second, and a clock gone back is none.
TEST_F(CPanAndScanTest, AFramesStepIsHeld) {
    frames(1);
    scene_.focus_row = kMiddleRow - 36.0F;
    scene_.seconds = -1.0F;
    frames(1);
    EXPECT_FLOAT_EQ(top(), kCentre);
    scene_.seconds = 5.0F;
    frames(1);
    EXPECT_FLOAT_EQ(top(), kCentre - (20.0F * (1.0F - std::exp(-0.6F))));
}

TEST_F(CPanAndScanTest, AFullLookReachesTheEdgesAndGoesBack) {
    frames(1);
    scene_.look = 1.0F;
    frames(60);
    EXPECT_NEAR(top(), 0.0F, 0.01F);
    scene_.look = -1.0F;
    frames(60);
    EXPECT_NEAR(top(), kBottom, 0.01F);
    scene_.look = 0.0F;
    frames(60);
    EXPECT_NEAR(top(), kCentre, 0.01F);
}

TEST_F(CPanAndScanTest, ACutDropsTheLook) {
    frames(1);
    scene_.look = 1.0F;
    frames(10);
    EXPECT_LT(top(), kCentre);
    scene_.camera = 2;
    frames(1);
    EXPECT_FLOAT_EQ(top(), kCentre);
}

// A full look covers the crop's travel one and a half times a second; let go, the crop is left
// whatever the focus does.
TEST_F(CPanAndScanTest, ALookThatStaysIsLeftUntilACut) {
    scene_.look_stays = true;
    frames(3);
    EXPECT_FLOAT_EQ(top(), kCentre);
    scene_.look = 1.0F;
    frames(1);
    EXPECT_FLOAT_EQ(top(), kCentre - 18.0F);
    scene_.look = 0.0F;
    scene_.focus_row = 400.0F;
    frames(60);
    EXPECT_NEAR(top(), kCentre - 18.0F, 0.01F);
    scene_.look = -1.0F;
    frames(60);
    EXPECT_NEAR(top(), kBottom, 0.01F);
    scene_.look = 0.0F;
    scene_.camera = 2;
    scene_.focus_row = kMiddleRow;
    frames(1);
    EXPECT_FLOAT_EQ(top(), kCentre);
}

// The letterbox takes a look back whether it stays or not, and the player can't move the shot.
TEST_F(CPanAndScanTest, ALetterboxCentresTheShotAndHoldsIt) {
    for (const bool stays : {false, true}) {
        scene_.look_stays = stays;
        scene_.cinematic = false;
        ++scene_.camera;
        scene_.look = 1.0F;
        frames(60);
        EXPECT_NEAR(top(), 0.0F, 0.01F);
        scene_.cinematic = true;
        scene_.look = -1.0F;
        frames(1);
        EXPECT_GT(top(), 0.0F);
        EXPECT_LT(top(), kCentre);
        frames(60);
        EXPECT_NEAR(top(), kCentre, 0.01F);
    }
}

TEST_F(CPanAndScanTest, ACutUnderALetterboxIsCentred) {
    scene_.cinematic = true;
    scene_.focus_row = 400.0F;
    frames(1);
    EXPECT_FLOAT_EQ(top(), kCentre);
}

// A narrower screen shows more rows, so the top can't be as low.
TEST_F(CPanAndScanTest, AnotherScreenHoldsItToItsOwnTravel) {
    scene_.focus_row = 400.0F;
    frames(1);
    scene_.screen = {.width = 1280, .height = 800};
    scene_.focus_row = std::nullopt;
    frames(1);
    EXPECT_FLOAT_EQ(top(), 80.0F);
}

} // namespace
} // namespace nocturne::common
