#include "engine/keys/inputcodetype.h"
#include "shape/edittool/inputstring.h"
#include "tests/mocks/shape/picklistfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <string>
#include <string_view>

namespace nocturne::shape {
namespace {

using engine::EInputCodeType;
using ::testing::_;
using ::testing::Return;

constexpr int kRoom = 10;
// Where the field is drawn.
constexpr int kX = 10;
constexpr int kY = 10;
// The clock's bit the cursor shows under.
constexpr int kBlinkOn = 0x40000;
// The look's selection and cursor colours as the screen shows them.
constexpr std::uint32_t kSelectionGrey = 0x040404;
constexpr std::uint32_t kCursorGrey = 0xffffff;

// A field over the pick list fixture's keys, clipboard and screen.
class CInputStringTest : public CPickListFixture {
protected:
    // The keys held through one read of the field's keys, then let go.
    void keys(std::initializer_list<EInputCodeType> codes) {
        for (const EInputCodeType code : codes) {
            press(code);
        }
        input_.handleKeyboardInput(keys_, raw_input_, editor_tools_);
        keyboard_.fill(0);
    }

    void draw() {
        editor_tools_.initEditorFontMetrics();
        input_.draw({.two_d = two_d_,
                     .three_d = three_d_,
                     .font = font_,
                     .scale = 1,
                     .line_height = editor_tools_.getEditorFontLineHeight(),
                     .game_clock = game_clock_,
                     .look = editor_tools_.getDialogLook()},
                    kX, kY);
    }

    CInputString input_;
};

TEST_F(CInputStringTest, InitKeepsWhatFitsAndHoldsTheLengthTo299) {
    input_.init("ABCDEFG", 4, false);
    EXPECT_EQ(input_.getText(), "ABCD");
    const std::string long_text(400, 'A');
    input_.init(long_text, -1, false);
    EXPECT_EQ(input_.getText().size(), 299U);
    input_.init(long_text, 1000, false);
    EXPECT_EQ(input_.getText().size(), 299U);
}

// The cursor starts at the end, and the start moves it to the front.
TEST_F(CInputStringTest, ACharacterGoesInAtTheCursor) {
    input_.init("AC", kRoom, false);
    keys({EInputCodeType::DIK_NUMPAD4});
    input_.insertChar('B', true);
    EXPECT_EQ(input_.getText(), "ABC");
    input_.insertChar('X', false);
    EXPECT_EQ(input_.getText(), "ABXC");
    input_.backspace();
    EXPECT_EQ(input_.getText(), "AXC");
}

// Its last place takes nothing.
TEST_F(CInputStringTest, AFullFieldLosesItsLastCharacter) {
    input_.init("ABC", 4, false);
    keys({EInputCodeType::DIK_NUMPAD7});
    input_.insertChar('X', true);
    EXPECT_EQ(input_.getText(), "XAB");
    keys({EInputCodeType::DIK_NUMPAD1});
    input_.insertChar('Y', true);
    EXPECT_EQ(input_.getText(), "XAB");
}

TEST_F(CInputStringTest, ARangeIsHeldInsideTheText) {
    input_.init("ABCD", kRoom, false);
    input_.deleteRange(-2, 2);
    EXPECT_EQ(input_.getText(), "CD");
    input_.deleteRange(1, kRoom);
    EXPECT_EQ(input_.getText(), "C");
    input_.deleteRange(1, 1);
    EXPECT_EQ(input_.getText(), "C");
    input_.insertChar('D', true);
    EXPECT_EQ(input_.getText(), "CD");
}

TEST_F(CInputStringTest, BackspaceAtTheStartDoesNothing) {
    input_.init("AB", kRoom, false);
    keys({EInputCodeType::DIK_NUMPAD7});
    input_.backspace();
    EXPECT_EQ(input_.getText(), "AB");
}

// A new field's text is all selected.
TEST_F(CInputStringTest, TheSelectionIsDeletedEitherWayRound) {
    input_.init("ABCD", kRoom, false);
    input_.deleteSelection();
    EXPECT_EQ(input_.getText(), "");
    input_.init("ABCD", kRoom, false);
    keys({EInputCodeType::DIK_NUMPAD1});
    keys({EInputCodeType::DIK_LSHIFT, EInputCodeType::DIK_NUMPAD4});
    keys({EInputCodeType::DIK_LSHIFT, EInputCodeType::DIK_NUMPAD4});
    input_.deleteSelection();
    EXPECT_EQ(input_.getText(), "AB");
    input_.deleteSelection();
    EXPECT_EQ(input_.getText(), "AB");
}

// Right is held to the end.
TEST_F(CInputStringTest, AMoveAloneSelectsNothing) {
    input_.init("ABC", kRoom, false);
    keys({EInputCodeType::DIK_NUMPAD6});
    keys({EInputCodeType::DIK_NUMPAD7});
    keys({EInputCodeType::DIK_NUMPAD6});
    input_.deleteSelection();
    EXPECT_EQ(input_.getText(), "ABC");
}

TEST_F(CInputStringTest, DeleteTakesTheSelectionOrElseTheCharacterAtTheCursor) {
    input_.init("ABC", kRoom, false);
    keys({EInputCodeType::DIK_NUMPAD7});
    keys({EInputCodeType::DIK_DECIMAL});
    EXPECT_EQ(input_.getText(), "BC");
    input_.init("ABC", kRoom, false);
    keys({EInputCodeType::DIK_DECIMAL});
    EXPECT_EQ(input_.getText(), "");
}

TEST_F(CInputStringTest, CtrlCopiesCutsPastesAndDeletes) {
    input_.init("AB", kRoom, false);
    EXPECT_CALL(clipboard_, setClipboardText(std::string_view("AB"))).Times(3);
    EXPECT_CALL(raw_input_, clearKeypresses()).Times(5);
    keys({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_C});
    keys({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_NUMPAD0});
    keys({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_X});
    EXPECT_EQ(input_.getText(), "");
    ON_CALL(clipboard_, getClipboardText()).WillByDefault(Return("A\tB"));
    keys({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_V});
    EXPECT_EQ(input_.getText(), "AB");
    input_.init("AB", kRoom, false);
    keys({EInputCodeType::DIK_LCONTROL, EInputCodeType::DIK_DECIMAL});
    EXPECT_EQ(input_.getText(), "");
}

// Nothing selected, nothing is copied.
TEST_F(CInputStringTest, ShiftPastesAndCuts) {
    input_.init("AB", kRoom, false);
    ON_CALL(clipboard_, getClipboardText()).WillByDefault(Return("XY"));
    keys({EInputCodeType::DIK_LSHIFT, EInputCodeType::DIK_NUMPAD0});
    EXPECT_EQ(input_.getText(), "XY");
    EXPECT_CALL(clipboard_, setClipboardText(_)).Times(0);
    keys({EInputCodeType::DIK_LSHIFT, EInputCodeType::DIK_DECIMAL});
    EXPECT_EQ(input_.getText(), "XY");
    keys({EInputCodeType::DIK_LSHIFT, EInputCodeType::DIK_NUMPAD4});
    EXPECT_CALL(clipboard_, setClipboardText(std::string_view("Y")));
    keys({EInputCodeType::DIK_LSHIFT, EInputCodeType::DIK_DECIMAL});
    EXPECT_EQ(input_.getText(), "X");
}

TEST_F(CInputStringTest, TheXIsTheWidthOfWhatComesBefore) {
    input_.init("!!!", kRoom, false);
    EXPECT_EQ(input_.calcX(-1, font_, 1), 0);
    EXPECT_EQ(input_.calcX(2, font_, 1), font_.getTextWidth("!!", 1));
    EXPECT_EQ(input_.calcX(kRoom, font_, 1), font_.getTextWidth("!!!", 1));
    input_.init("!!!", kRoom, true);
    EXPECT_EQ(input_.calcX(2, font_, 1), font_.getTextWidth("**", 1));
}

// Behind the text, and only while something is selected.
TEST_F(CInputStringTest, TheSelectionIsFilled) {
    const auto filled = [this] {
        int count = 0;
        for (int y = kY; y <= kY + editor_tools_.getEditorFontLineHeight(); ++y) {
            for (int x = kX; x <= kX + font_.getTextWidth("!!", 1); ++x) {
                count += screen_.pixel(x, y) == kSelectionGrey ? 1 : 0;
            }
        }
        return count;
    };
    input_.init("!!", kRoom, false);
    draw();
    EXPECT_GT(filled(), 0);
    screen_.fill(kBackground);
    input_.setSelectionToCursor();
    draw();
    EXPECT_EQ(filled(), 0);
}

TEST_F(CInputStringTest, TheCursorBlinks) {
    input_.init("", kRoom, false);
    draw();
    EXPECT_EQ(screen_.pixel(kX, kY), kBackground);
    time_ = kBlinkOn;
    draw();
    EXPECT_EQ(screen_.pixel(kX, kY), kCursorGrey);
}

TEST_F(CInputStringTest, SettingTheTextMovesTheCursorToItsEnd) {
    input_.init("AB", kRoom, false);
    input_.setText("ab.c");
    input_.uppercase();
    input_.insertChar('D', true);
    EXPECT_EQ(input_.getText(), "AB.CD");
}

} // namespace
} // namespace nocturne::shape
