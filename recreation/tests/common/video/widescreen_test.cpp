#include "common/video/widescreen.h"

#include <gtest/gtest.h>

#include <optional>

namespace nocturne::common {
namespace {

TEST(EWidescreen, KeepsThePersistedValues) {
    static_assert(static_cast<int>(EWidescreen::Stretch) == 0);
    static_assert(static_cast<int>(EWidescreen::Pillarbox) == 1);
    static_assert(static_cast<int>(EWidescreen::PanAndScan) == 2);
    static_assert(kWidescreenCount == 3);
}

TEST(GetScreenWide, OnlyWiderThanFourByThree) {
    EXPECT_TRUE(getScreenWide({.width = 1920, .height = 1080}));
    EXPECT_TRUE(getScreenWide({.width = 1601, .height = 1200}));
    EXPECT_FALSE(getScreenWide({.width = 1600, .height = 1200}));
    EXPECT_FALSE(getScreenWide({.width = 1280, .height = 1024}));
}

TEST(GetSceneReframe, StretchIsTheRenderersOwnFill) {
    EXPECT_EQ(getSceneReframe(EWidescreen::Stretch, {.width = 1920, .height = 1080}), std::nullopt);
}

// The scene and the screen are one space at 480 lines; 4:3 needs no framing.
TEST(GetSceneReframe, NothingAtFourHundredEightyLinesOrFourByThree) {
    for (const EWidescreen mode : {EWidescreen::Pillarbox, EWidescreen::PanAndScan}) {
        EXPECT_EQ(getSceneReframe(mode, {.width = 848, .height = 480}), std::nullopt);
        EXPECT_EQ(getSceneReframe(mode, {.width = 1440, .height = 1080}), std::nullopt);
        EXPECT_EQ(getSceneReframe(mode, {.width = 1280, .height = 1024}), std::nullopt);
    }
}

TEST(GetSceneReframe, PillarboxPutsTheWholeSceneInACentredFourByThreeColumn) {
    EXPECT_EQ(getSceneReframe(EWidescreen::Pillarbox, {.width = 1920, .height = 1080}),
              (SSceneReframe{.source = {.x = 0, .y = 0, .width = 1920, .height = 1080},
                             .destination = {.x = 240, .y = 0, .width = 1440, .height = 1080}}));
    EXPECT_EQ(getSceneReframe(EWidescreen::Pillarbox, {.width = 1600, .height = 900}),
              (SSceneReframe{.source = {.x = 0, .y = 0, .width = 1600, .height = 900},
                             .destination = {.x = 200, .y = 0, .width = 1200, .height = 900}}));
}

// At 16:9 the width leaves room for 360 of the scene's 480 rows, 60 cropped above and below.
TEST(GetSceneReframe, PanAndScanFillsTheWidthWithTheMiddleOfTheShot) {
    EXPECT_EQ(getSceneReframe(EWidescreen::PanAndScan, {.width = 1920, .height = 1080}),
              (SSceneReframe{.source = {.x = 0, .y = 135, .width = 1920, .height = 810},
                             .destination = {.x = 0, .y = 0, .width = 1920, .height = 1080}}));
    EXPECT_EQ(getSceneReframe(EWidescreen::PanAndScan, {.width = 1600, .height = 900}),
              (SSceneReframe{.source = {.x = 0, .y = 113, .width = 1600, .height = 675},
                             .destination = {.x = 0, .y = 0, .width = 1600, .height = 900}}));
}

// Two and a quarter target rows to a scene row at 1080 lines; the crop stays in the shot.
TEST(GetSceneReframe, PanAndScanStartsAtTheCropsTop) {
    const auto first_row = [](float crop_top) {
        const std::optional<SSceneReframe> reframe =
            getSceneReframe(EWidescreen::PanAndScan, {.width = 1920, .height = 1080}, crop_top);
        return reframe ? reframe->source.y : -1;
    };
    EXPECT_EQ(first_row(0.0F), 0);
    EXPECT_EQ(first_row(20.0F), 45);
    EXPECT_EQ(first_row(-5.0F), 0);
    EXPECT_EQ(first_row(200.0F), 270);
}

TEST(GetSceneRowsShown, IsWhatTheWidthLeavesRoomFor) {
    EXPECT_FLOAT_EQ(getSceneRowsShown({.width = 1920, .height = 1080}), 360.0F);
    EXPECT_FLOAT_EQ(getSceneRowsShown({.width = 1280, .height = 800}), 400.0F);
}

// At 480 lines the scene and the screen are one space, whatever the mode.
TEST(GetScenePointOnScreen, IsThePointItselfAtFourHundredEightyLines) {
    EXPECT_EQ(getScenePointOnScreen(EWidescreen::Pillarbox, {.width = 848, .height = 480},
                                    {.x = 100, .y = 50}),
              (SPoint{.x = 100, .y = 50}));
}

// Stretched, or at 4:3, as the renderer spreads the 640x480 space over the screen.
TEST(GetScenePointOnScreen, StretchesOverTheScreen) {
    EXPECT_EQ(getScenePointOnScreen(EWidescreen::Stretch, {.width = 1920, .height = 1080},
                                    {.x = 320, .y = 240}),
              (SPoint{.x = 960, .y = 540}));
    EXPECT_EQ(getScenePointOnScreen(EWidescreen::Pillarbox, {.width = 1280, .height = 960},
                                    {.x = 100, .y = 50}),
              (SPoint{.x = 200, .y = 100}));
}

TEST(GetScenePointOnScreen, PillarboxPutsItInTheColumn) {
    EXPECT_EQ(getScenePointOnScreen(EWidescreen::Pillarbox, {.width = 1920, .height = 1080},
                                    {.x = 0, .y = 0}),
              (SPoint{.x = 240, .y = 0}));
    EXPECT_EQ(getScenePointOnScreen(EWidescreen::Pillarbox, {.width = 1920, .height = 1080},
                                    {.x = 320, .y = 240}),
              (SPoint{.x = 960, .y = 540}));
}

// The crop's top edge is the screen's.
TEST(GetScenePointOnScreen, PanAndScanMovesItUpByTheCrop) {
    EXPECT_EQ(getScenePointOnScreen(EWidescreen::PanAndScan, {.width = 1920, .height = 1080},
                                    {.x = 0, .y = 60}),
              (SPoint{.x = 0, .y = 0}));
    EXPECT_EQ(getScenePointOnScreen(EWidescreen::PanAndScan, {.width = 1920, .height = 1080},
                                    {.x = 640, .y = 420}),
              (SPoint{.x = 1920, .y = 1080}));
    EXPECT_EQ(getScenePointOnScreen(EWidescreen::PanAndScan, {.width = 1920, .height = 1080},
                                    {.x = 0, .y = 120}, 120.0F),
              (SPoint{.x = 0, .y = 0}));
}

} // namespace
} // namespace nocturne::common
