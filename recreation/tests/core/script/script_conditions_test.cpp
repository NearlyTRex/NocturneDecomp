#include "common/text/textscanner.h"
#include "core/actor/savetext.h"
#include "core/event/eventlist.h"
#include "core/game/game.h"
#include "core/game/letterbox.h"
#include "core/script/script.h"
#include "tests/mocks/core/scriptfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <string>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::HasSubstr;
using ::testing::Return;

// A script loaded unchecked and run a quarter second a frame, the flag door off until a test
// raises it.
class CScriptConditionTest : public CScriptFixture {
protected:
    CScriptConditionTest() {
        game_.slamDT(kQuarterSecond);
    }

    void load(const std::string &text) {
        givenFile("world\\m1.scr", text);
        ASSERT_TRUE(script_.loadScript("m1.scr", true));
        script_.initRuntime();
    }

    // A frame, with that many boxes shown.
    void frame(int boxes = 0) {
        if (boxes > 0) {
            EXPECT_CALL(raw_input_, getNextKeypress(_)).Times(boxes).WillRepeatedly(Return('x'));
        }
        script_.process();
        ::testing::Mock::VerifyAndClearExpectations(&raw_input_);
    }

    void openTheDoor() {
        events_.executeCommands("flagOn(door)");
    }

    // The letterbox a script leaves after its first frame, the door open or not.
    ELetterbox letterboxAfter(const std::string &text, bool door_open) {
        load(text);
        events_.executeCommands(door_open ? "flagOn(door)" : "flagOff(door)");
        frame();
        return game_.letterbox_mode;
    }

    [[nodiscard]] std::string saved() const {
        CSaveText save;
        script_.saveState(save);
        return save.getText();
    }

    static constexpr float kQuarterSecond = 0.25F;
};

TEST_F(CScriptConditionTest, WaitForHoldsTheScriptUntilItsConditionHolds) {
    load("waitFor(door)\nletterbox(true)\nidle\n");
    frame();
    frame();
    EXPECT_EQ(game_.letterbox_mode, ELetterbox::Off);
    openTheDoor();
    frame();
    EXPECT_EQ(game_.letterbox_mode, ELetterbox::On);
}

// False, the statement after it is skipped, a block whole.
TEST_F(CScriptConditionTest, AnIfThatDoesNotHoldSkipsItsStatement) {
    const std::string text = "if(door)\nletterbox(true)\nidle\n";
    EXPECT_EQ(letterboxAfter(text, false), ELetterbox::Off);
    EXPECT_EQ(letterboxAfter(text, true), ELetterbox::On);
    const std::string block = "if(door)\n{\nletterbox(true)\nletterbox(bottom)\n}\nidle\n";
    EXPECT_EQ(letterboxAfter(block, false), ELetterbox::Off);
    EXPECT_EQ(letterboxAfter(block, true), ELetterbox::Bottom);
    const std::string inner_else = "if(door)\n{\nelse\nletterbox(true)\n}\nidle\n";
    EXPECT_EQ(letterboxAfter(inner_else, false), ELetterbox::Off);
}

// False, it runs the else's statement; true, the else skips it.
TEST_F(CScriptConditionTest, AnIfThatDoesNotHoldRunsItsElse) {
    const std::string text = "if(door)\nletterbox(true)\nelse\nletterbox(bottom)\nidle\n";
    EXPECT_EQ(letterboxAfter(text, false), ELetterbox::Bottom);
    EXPECT_EQ(letterboxAfter(text, true), ELetterbox::On);
}

// An if's statement that is an if ends before the else, which is the outer if's.
TEST_F(CScriptConditionTest, AnElseAfterAnInnerIfIsTheOuterIfs) {
    const std::string text = "if(door)\nif(bell)\nletterbox(true)\nelse\nletterbox(bottom)\nidle\n";
    EXPECT_EQ(letterboxAfter(text, false), ELetterbox::Bottom);
}

TEST_F(CScriptConditionTest, AnIfWithNothingAfterItIsAnError) {
    load("idle\nif(door)\n");
    frame();
    frame(1);
}

// Its statement the script's last, it runs off the end.
TEST_F(CScriptConditionTest, AnIfSkippingTheLastStatementRunsOffTheEnd) {
    load("if(door)\nidle\n");
    frame(1);
}

TEST_F(CScriptConditionTest, TheAllowsSetWhatTheGameAllows) {
    load("allowEnemyAttack(door)\nallowHeroDamage(!door)\nidle\n");
    frame();
    EXPECT_FALSE(game_.allow_enemy_attack);
    EXPECT_TRUE(game_.allow_damage);
}

// Taken, the heroes' controls are noted for the play loop once; given back, nothing is.
TEST_F(CScriptConditionTest, AllowHeroControlsTakesThemWhileItsConditionDoesNotHold) {
    load("allowHeroControls(door)\nidle\nallowHeroControls(!door)\nidle\n");
    frame();
    EXPECT_TRUE(game_.hero_controls_blocked);
    EXPECT_TRUE(script_.takeInputTaken());
    EXPECT_FALSE(script_.takeInputTaken());
    frame();
    EXPECT_FALSE(game_.hero_controls_blocked);
    EXPECT_FALSE(script_.takeInputTaken());
}

// A letterbox takes the controls, and its end gives them back, each noted for the play loop;
// given back in the same run, nothing is left to note.
TEST_F(CScriptConditionTest, TheLetterboxTakesTheControlsAndGivesThemBack) {
    load("letterbox(true)\nidle\nletterbox(false)\nidle\nletterbox(true)\nallowHeroControls(true)\n"
         "idle\n");
    frame();
    EXPECT_TRUE(game_.hero_controls_blocked);
    EXPECT_TRUE(script_.takeInputTaken());
    frame();
    EXPECT_FALSE(game_.hero_controls_blocked);
    EXPECT_TRUE(script_.takeInputTaken());
    frame();
    EXPECT_FALSE(game_.hero_controls_blocked);
    EXPECT_FALSE(script_.takeInputTaken());
}

// What a run noted and the play loop never took is forgotten as the next run starts.
TEST_F(CScriptConditionTest, EachRunNotesTheControlsAfresh) {
    load("letterbox(true)\nidle\nidle\n");
    frame();
    frame();
    EXPECT_FALSE(script_.takeInputTaken());
}

// The lock is saved and loaded, and the script's start lifts it.
TEST_F(CScriptConditionTest, TheFocusLockIsKeptWithTheScript) {
    load("lockFocusActor(!door)\nidle\n");
    frame();
    const std::string locked = saved();
    EXPECT_THAT(locked, HasSubstr("// focusActorLocked\n1\n"));
    script_.initRuntime();
    EXPECT_THAT(saved(), HasSubstr("// focusActorLocked\n0\n"));
    common::CTextScanner scanner(locked);
    script_.loadState(scanner);
    EXPECT_THAT(saved(), HasSubstr("// focusActorLocked\n1\n"));
}

} // namespace
} // namespace nocturne::core
