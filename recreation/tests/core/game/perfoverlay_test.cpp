#include "core/dfont/dfont.h"
#include "core/game/game.h"
#include "core/game/perfoverlay.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/keys/inputcodetype.h"
#include "engine/special/special.h"
#include "tests/mocks/core/gameparts.h"
#include "tests/mocks/core/overlayscreen.h"
#include "tests/mocks/engine/memoryscreen.h"
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/engine/podfixture.h"
#include "tests/mocks/platform/memorysprites.h"
#include "tests/mocks/platform/mockclock.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>
#include <type_traits>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::NiceMock;
using ::testing::Return;

constexpr int kWidth = 320;
constexpr int kHeight = 400;
constexpr std::uint32_t kPicture = 0x123456;

TEST(CPerfOverlay, PublicInterface) {
    static_assert(std::is_base_of_v<engine::IFrameOverlay, CPerfOverlay>);
}

// The game's screen in memory, showing a picture of one colour, and a clock of a thousand ticks a
// second.
class CPerfOverlayTest : public engine::CPodFixture {
protected:
    CPerfOverlayTest() {
        ON_CALL(clock_, getCounterFrequency).WillByDefault(Return(1000));
        ON_CALL(clock_, getCounter).WillByDefault([this] { return now_; });
        game_.restoreDefaultControls();
        parts_.getTwoD().setupViewportAndClipping(0, 0, kWidth - 1, kHeight - 1);
        screen_.fill(kPicture);
    }

    void loadFonts() {
        drawGameOnto(parts_, screen_, [this](const std::string &name, const std::string &contents) {
            givenFile(name, contents);
        });
    }

    // The renderer running the screen's mode, with a frame of its own or one on the rows.
    void startRenderer(platform::ISpriteRenderer *sprites) {
        ON_CALL(parts_.getRenderer(), init).WillByDefault(Return(1));
        ON_CALL(parts_.getRenderer(), setVideoMode2).WillByDefault(Return(1));
        ON_CALL(parts_.getRenderer(), lockFrame).WillByDefault(Return(1));
        ON_CALL(parts_.getRenderer(), getSprites).WillByDefault(Return(sprites));
        screen_.sprites = sprites;
        parts_.getSpecial().setUseDirect3D(true);
        ASSERT_EQ(parts_.getSpecial().setResolutionAndColorTable(kWidth, kHeight, 32), 1);
    }

    void pressF7() {
        parts_.hold(engine::EInputCodeType::DIK_F7, true);
        overlay_.drawOverFrame();
        parts_.hold(engine::EInputCodeType::DIK_F7, false);
    }

    // The columns and rows, from the first to past the last, that differ from the picture.
    struct SDrawn {
        int left = kWidth;
        int right = 0;
        int bottom = 0;
        bool operator==(const SDrawn &) const = default;
    };
    [[nodiscard]] SDrawn drawn() const {
        SDrawn found;
        for (int y = 0; y < kHeight; ++y) {
            for (int x = 0; x < kWidth; ++x) {
                if (screen_.pixel(x, y) != kPicture) {
                    found.left = std::min(found.left, x);
                    found.right = std::max(found.right, x + 1);
                    found.bottom = std::max(found.bottom, y + 1);
                }
            }
        }
        return found;
    }

    std::uint64_t now_ = 1000;
    int saves_ = 0;
    NiceMock<engine::MockGameClock> game_clock_;
    NiceMock<platform::MockClock> clock_;
    CGameParts parts_{game_clock_, dosio_};
    CGame &game_ = parts_.getGame();
    engine::CMemoryScreen screen_{kWidth, kHeight, 32};
    CPerfOverlay overlay_{{.game = game_,
                           .fonts = parts_.getFonts(),
                           .screen = parts_.getScreen(),
                           .special = parts_.getSpecial(),
                           .two_d = parts_.getTwoD(),
                           .three_d = parts_.getThreeD(),
                           .clock = clock_,
                           .save_settings = [this] { ++saves_; }}};
};

TEST_F(CPerfOverlayTest, HiddenItDrawsNothing) {
    loadFonts();
    overlay_.drawOverFrame();
    overlay_.takeOffFrame(0.0);
    EXPECT_EQ(drawn(), SDrawn{});
    EXPECT_EQ(saves_, 0);
}

TEST_F(CPerfOverlayTest, ItsKeyShowsAndHidesItAndSavesTheChoice) {
    loadFonts();
    pressF7();
    EXPECT_EQ(game_.perf_stats, 1);
    EXPECT_EQ(saves_, 1);
    EXPECT_NE(drawn(), SDrawn{});
    overlay_.takeOffFrame(0.0);
    pressF7();
    EXPECT_EQ(game_.perf_stats, 0);
    EXPECT_EQ(saves_, 2);
    EXPECT_EQ(drawn(), SDrawn{});
}

TEST_F(CPerfOverlayTest, ItsKeyBeingBoundIsLeftToTheBindingsPage) {
    loadFonts();
    game_.is_binding_key = true;
    pressF7();
    EXPECT_EQ(game_.perf_stats, 0);
    EXPECT_EQ(saves_, 0);
}

TEST_F(CPerfOverlayTest, ItIsInTheTopRightCornerUntilTheFrameIsShown) {
    loadFonts();
    game_.perf_stats = 1;
    overlay_.drawOverFrame();
    const SDrawn at = drawn();
    EXPECT_GT(at.left, kWidth / 2);
    EXPECT_GE(at.right, kWidth - 5);
    EXPECT_LT(at.bottom, kHeight / 4);
    overlay_.takeOffFrame(0.0);
    EXPECT_EQ(drawn(), SDrawn{});
}

TEST_F(CPerfOverlayTest, BeforeTheFontsAreLoadedThereIsNothingToDrawItIn) {
    game_.perf_stats = 1;
    overlay_.drawOverFrame();
    overlay_.takeOffFrame(0.0);
    EXPECT_EQ(drawn(), SDrawn{});
}

TEST_F(CPerfOverlayTest, TheScreensClipAndAlphaAreLeftAsTheyWere) {
    loadFonts();
    game_.perf_stats = 1;
    const engine::SClipRect clip{.left = 1, .top = 2, .right = 3, .bottom = 4};
    parts_.getTwoD().setClipRect(clip);
    static_cast<void>(parts_.getThreeD().setRenderAlpha(0x8000));
    overlay_.drawOverFrame();
    EXPECT_NE(drawn(), SDrawn{});
    EXPECT_EQ(parts_.getTwoD().getClipRect().left, clip.left);
    EXPECT_EQ(parts_.getTwoD().getClipRect().bottom, clip.bottom);
    EXPECT_EQ(parts_.getThreeD().getCurrentAlphaValue(), 0x80);
}

// The renderer takes the rows again as they are unlocked.
TEST_F(CPerfOverlayTest, OnAFrameTheRendererSharesTheRowsAreLockedForIt) {
    loadFonts();
    startRenderer(nullptr);
    game_.perf_stats = 1;
    EXPECT_CALL(parts_.getRenderer(), lockFrame).WillOnce(Return(1));
    EXPECT_CALL(parts_.getRenderer(), unlockFrame).WillOnce([this] {
        EXPECT_NE(drawn(), SDrawn{});
        return 1;
    });
    EXPECT_CALL(parts_.getRenderer(), holdArea).Times(0);
    overlay_.drawOverFrame();
    overlay_.takeOffFrame(0.0);
    EXPECT_EQ(drawn(), SDrawn{});
}

TEST_F(CPerfOverlayTest, OnTheRenderersOwnFrameTheRendererKeepsWhatIsUnderIt) {
    loadFonts();
    platform::CMemorySprites sprites;
    startRenderer(&sprites);
    game_.perf_stats = 1;
    common::SViewport held;
    int place = 0;
    EXPECT_CALL(parts_.getRenderer(), holdArea).WillOnce([&](int at, const auto &area) {
        EXPECT_TRUE(sprites.drawn.empty());
        place = at;
        held = area;
        return true;
    });
    overlay_.drawOverFrame();
    EXPECT_FALSE(sprites.drawn.empty());
    EXPECT_EQ(held.x + held.width, kWidth);
    EXPECT_EQ(held.y, 0);
    EXPECT_EQ(drawn(), SDrawn{});
    EXPECT_CALL(parts_.getRenderer(), returnArea(place)).WillOnce(Return(true));
    overlay_.takeOffFrame(0.0);
    overlay_.takeOffFrame(0.0);
}

// "0 FPS" and "0.0 ms" become "100 FPS" and "10.0 ms", a sprite to each new letter.
TEST_F(CPerfOverlayTest, TheFiguresAreTheLastHalfSeconds) {
    loadFonts();
    platform::CMemorySprites sprites;
    startRenderer(&sprites);
    game_.perf_stats = 1;
    overlay_.drawOverFrame();
    const std::size_t before = sprites.drawn.size();
    for (int frame = 0; frame < 50; ++frame) {
        overlay_.takeOffFrame(0.002);
        now_ += 10;
        sprites.drawn.clear();
        overlay_.drawOverFrame();
    }
    EXPECT_GT(sprites.drawn.size(), before);
}

} // namespace
} // namespace nocturne::core
