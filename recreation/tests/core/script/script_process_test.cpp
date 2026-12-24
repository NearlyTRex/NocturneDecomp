#include "common/error/error.h"
#include "common/error/fatalerror.h"
#include "common/text/textscanner.h"
#include "core/actor/actor_functions.h"
#include "core/actor/demonactor.h"
#include "core/actor/savetext.h"
#include "core/game/actend.h"
#include "core/game/game.h"
#include "core/game/letterbox.h"
#include "core/script/script.h"
#include "engine/package/gamecontent.h"
#include "tests/mocks/core/scriptfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <format>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::Return;

// A script loaded unchecked, as a saved game's is, run a frame of a quarter second at a time.
// letterbox shows what ran, and an error or message box waits for a key the test gives it.
class CScriptProcessTest : public CScriptFixture {
protected:
    static constexpr float kQuarterSecond = 0.25F;

    CScriptProcessTest() {
        game_.slamDT(kQuarterSecond);
    }

    void load(const std::string &text) {
        givenFile("world\\m1.scr", text);
        ASSERT_TRUE(script_.loadScript("m1.scr", true));
        script_.initRuntime();
    }

    // A frame, with that many boxes shown.
    void frame(int boxes = 0) {
        EXPECT_CALL(raw_input_, getNextKeypress(_)).Times(boxes).WillRepeatedly(Return('x'));
        script_.process();
        ::testing::Mock::VerifyAndClearExpectations(&raw_input_);
    }

    [[nodiscard]] bool letterboxed() const {
        return game_.letterbox_mode == ELetterbox::On;
    }
};

TEST_F(CScriptProcessTest, AScriptWithoutLinesRunsNothing) {
    load("");
    frame();
    EXPECT_FALSE(letterboxed());
}

TEST_F(CScriptProcessTest, AFrameWithoutTimeRunsNothing) {
    load("letterbox(true)\nidle\n");
    game_.slamDT(0.0F);
    frame();
    EXPECT_FALSE(letterboxed());
}

// idle ends the frame's run past it, so the next frame starts after it.
TEST_F(CScriptProcessTest, AFrameRunsUntilACommandYields) {
    load("letterbox(true)\nidle\nletterbox(false)\nidle\n");
    frame();
    EXPECT_TRUE(letterboxed());
    frame();
    EXPECT_FALSE(letterboxed());
}

// A running script that steps past its last line has run off it.
TEST_F(CScriptProcessTest, RunningOffTheEndIsAnErrorThatStopsTheScript) {
    load("letterbox(true)\n");
    frame(1);
    EXPECT_TRUE(letterboxed());
    frame();
}

TEST_F(CScriptProcessTest, GotoJumpsToItsLabel) {
    load("goto skip\nletterbox(true)\n:skip\nidle\n");
    frame();
    EXPECT_FALSE(letterboxed());
}

TEST_F(CScriptProcessTest, GosubReturnsToTheLineAfterIt) {
    load("gosub sub\nidle\nletterbox(false)\nidle\n:sub\nletterbox(true)\nreturn\n");
    frame();
    EXPECT_TRUE(letterboxed());
    frame();
    EXPECT_FALSE(letterboxed());
}

// Eight gosubs deep is as far as a script goes; the ninth is an error, which stops it.
TEST_F(CScriptProcessTest, ANinthGosubOverflowsTheCallStack) {
    load(":top\ngosub top\n");
    frame(1);
    frame();
}

TEST_F(CScriptProcessTest, ReturnWithoutGosubIsAnError) {
    load("return\nletterbox(true)\nidle\n");
    frame(1);
    EXPECT_FALSE(letterboxed());
}

TEST_F(CScriptProcessTest, ElseSkipsTheStatementAfterIt) {
    load("else\nletterbox(true)\nidle\n");
    frame();
    EXPECT_FALSE(letterboxed());
}

// end holds the script on it, and the script runs no more.
TEST_F(CScriptProcessTest, EndEndsTheMission) {
    load("letterbox(true)\nend\nletterbox(false)\n");
    frame();
    EXPECT_TRUE(letterboxed());
    frame();
    EXPECT_TRUE(letterboxed());
}

// gtfo shows its message as an error once, ending the mission.
TEST_F(CScriptProcessTest, GtfoShowsItsMessageAndEndsTheMission) {
    load("gtfo(Leave)\n");
    frame(1);
    frame();
}

// chainToMission names the mission to go on to, trimmed, and ends this one, the script held on it.
TEST_F(CScriptProcessTest, ChainToMissionAsksForTheNextMissionAndEndsThisOne) {
    load("chainToMission(  town2  )\nletterbox(true)\n");
    frame();
    EXPECT_EQ(mission_.getPendingMissionName(), "town2");
    EXPECT_TRUE(script_.isMissionEnded());
    frame();
    EXPECT_FALSE(letterboxed());
}

// finishedAct and rollCredits end the mission on the act's end, the script held on them.
TEST_F(CScriptProcessTest, FinishedActAndRollCreditsEndTheAct) {
    for (const auto &[command, end] : {std::pair{"finishedAct()", EActEnd::Finished},
                                       std::pair{"rollCredits ( )", EActEnd::Credits}}) {
        game_.act_end = EActEnd::None;
        load(std::format("{}\nletterbox(true)\n", command));
        frame();
        EXPECT_EQ(game_.act_end, end) << command;
        EXPECT_TRUE(script_.isMissionEnded()) << command;
        frame();
        EXPECT_FALSE(letterboxed()) << command;
    }
}

TEST_F(CScriptProcessTest, DebugShowsItsMessageAndRunsOn) {
    load("debug(Here)\nletterbox(true)\nidle\n");
    frame(1);
    EXPECT_TRUE(letterboxed());
}

TEST_F(CScriptProcessTest, ABreakPointStopsTheScript) {
    load("breakPoint\nletterbox(true)\nidle\n");
    frame();
    EXPECT_FALSE(letterboxed());
    frame();
    EXPECT_FALSE(letterboxed());
}

// A frame's run of 201 steps without a command ending it is a loop, warned of once.
TEST_F(CScriptProcessTest, ARunOutOfStepsWarnsOfALoopOnce) {
    load(":top\ngoto top\n");
    frame(1);
    frame();
}

// The game's steps a frame: three run, then the warning.
TEST_F(CScriptProcessTest, TheGameSetsTheStepsAFrame) {
    game_parts_.getContent().script = engine::SScriptRun{.steps_per_frame = 3};
    load("letterbox(true)\nletterbox(false)\nletterbox(true)\nletterbox(false)\nidle\n");
    frame(1);
    EXPECT_TRUE(letterboxed());
}

// An error on the last step a frame allows still leaves the run out of steps.
TEST_F(CScriptProcessTest, AnErrorOnTheLastStepAlsoWarnsOfALoop) {
    game_parts_.getContent().script = engine::SScriptRun{.steps_per_frame = 1};
    load("return\n");
    frame(2);
}

// The script's start clears its end, its stop, its calls and its warning.
TEST_F(CScriptProcessTest, StartingTheScriptRunsItAgain) {
    load("gtfo(Leave)\n");
    frame(1);
    script_.initRuntime();
    frame(1);
    load("return\n");
    frame(1);
    script_.initRuntime();
    frame(1);
    load(":top\ngoto top\n");
    frame(1);
    script_.initRuntime();
    frame(1);
    load("gosub sub\nidle\n:sub\nidle\nreturn\n");
    frame();
    script_.initRuntime();
    frame();
    frame();
    frame();
    frame(1);
}

// Saved, the game's letterbox and what it allows, where the script is, its line, its focus and
// its calls, and a CRC of its lines.
TEST_F(CScriptProcessTest, ASavedStateIsWhereTheScriptIsAndWhatItShows) {
    load("gosub sub\nidle\n:sub\nletterbox(true)\ndisplay(Hi)\nidle\nreturn\n");
    frame();
    std::uint32_t crc = 0;
    for (const SScriptLine &line : script_.getParsedLines()) {
        for (const char character : line.text) {
            crc32ProcessByte(&crc, static_cast<std::uint8_t>(character));
        }
    }
    const CDemonActor *focus = script_.getFocusActor();
    CSaveText save;
    script_.saveState(save);
    EXPECT_EQ(save.getText(),
              std::format("// CScript version\n6\n// gGame->letterboxMode\n1\n"
                          "// gGame->allowDamageFlag\n0\n// gGame->allowEnemyAttackFlag\n0\n"
                          "// letterBoxBlackT\n0\n// nextCmd\n6\n// currentMessage\n\"Hi\"\n"
                          "// cmdTimer\n-1\n// dialogWavTime\n-1\n// whoIsSpeaking\n\"(none)\"\n"
                          "// focusActor\n\"{}\"\n// focusActorLocked\n0\n"
                          "// callStack count, list\n1\n1\n// CRC\n{}\n",
                          focus == nullptr ? "(none)" : focus->getActorName(), crc));
}

// The hero the script starts on is its focus, saved by name.
TEST_F(CScriptProcessTest, ASavedFocusIsTheActorsName) {
    addHero();
    load("idle\n");
    ASSERT_NE(script_.getFocusActor(), nullptr);
    CSaveText save;
    script_.saveState(save);
    EXPECT_THAT(save.getText(),
                ::testing::HasSubstr(std::format("// focusActor\n\"{}\"\n",
                                                 script_.getFocusActor()->getActorName())));
}

// Started again and loaded, the script is where it was saved, with its focus.
TEST_F(CScriptProcessTest, ALoadedStateIsTheOneSaved) {
    addHero();
    load("gosub sub\nidle\n:sub\nletterbox(true)\ndisplay(Hi)\nidle\nreturn\n");
    frame();
    ASSERT_NE(script_.getFocusActor(), nullptr);
    CSaveText save;
    script_.saveState(save);
    script_.initRuntime();
    game_.allow_damage = false;
    game_.allow_enemy_attack = false;
    common::CTextScanner scanner(save.getText());
    script_.loadState(scanner);
    EXPECT_TRUE(scanner.atEnd());
    CSaveText again;
    script_.saveState(again);
    EXPECT_EQ(again.getText(), save.getText());
}

// The first version held no flags, focus lock, calls or CRC; a letterbox the game doesn't have is
// none, and an actor the mission doesn't have, or no name, is no focus.
TEST_F(CScriptProcessTest, AnOldStateLoadsWhatItHolds) {
    addHero();
    load("idle\nidle\nidle\nidle\n");
    const auto first = [](int letterbox, std::string_view focus) {
        return std::format("// v\n1\n// l\n{}\n// t\n0.5\n// n\n3\n// m\n\"Yo\"\n// c\n0\n// d\n0\n"
                           "// w\n\"(none)\"\n// f\n\"{}\"\n",
                           letterbox, focus);
    };
    const std::string bottom = first(2, "Nobody");
    common::CTextScanner scanner(bottom);
    script_.loadState(scanner);
    EXPECT_TRUE(scanner.atEnd());
    EXPECT_EQ(game_.letterbox_mode, ELetterbox::Bottom);
    EXPECT_TRUE(game_.allow_damage);
    EXPECT_EQ(script_.getFocusActor(), nullptr);
    CSaveText save;
    script_.saveState(save);
    EXPECT_THAT(save.getText(), ::testing::HasSubstr("// letterBoxBlackT\n0.5\n// nextCmd\n3\n"
                                                     "// currentMessage\n\"Yo\"\n"));
    const std::string unknown = first(7, "");
    common::CTextScanner unknown_scanner(unknown);
    script_.loadState(unknown_scanner);
    EXPECT_EQ(game_.letterbox_mode, ELetterbox::Off);
    EXPECT_EQ(script_.getFocusActor(), nullptr);
    const std::string on = first(1, "(none)");
    common::CTextScanner on_scanner(on);
    script_.loadState(on_scanner);
    EXPECT_EQ(game_.letterbox_mode, ELetterbox::On);
}

// Another script's CRC is warned of in a box.
TEST_F(CScriptProcessTest, AnotherScriptsStateIsWarnedOf) {
    load("idle\n");
    CSaveText save;
    script_.saveState(save);
    std::string text = save.getText();
    text.replace(text.rfind("// CRC\n") + 7, std::string::npos, "1\n");
    load("idle\nidle\n");
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    common::CTextScanner scanner(text);
    script_.loadState(scanner);
}

TEST_F(CScriptProcessTest, ANewerStateIsFatal) {
    common::CTextScanner scanner("// CScript version\n7\n");
    EXPECT_THAT([&] { script_.loadState(scanner); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("CScript::loadState - file version is newer than .EXE")));
}

// The script's start lets the heroes be hurt and the enemies attack again.
TEST_F(CScriptProcessTest, TheLetterboxStopsTheDamageUntilTheScriptStartsAgain) {
    load("letterbox(true)\nidle\n");
    frame();
    EXPECT_FALSE(game_.allow_damage);
    EXPECT_FALSE(game_.allow_enemy_attack);
    script_.initRuntime();
    EXPECT_TRUE(game_.allow_damage);
    EXPECT_TRUE(game_.allow_enemy_attack);
}

// A cinematic up, its skip label set after the letterbox, and its end at the label.
constexpr std::string_view kSkippableCinematic =
    "letterbox(true)\nsetSkipLabel(done)\nidle\nidle\n:done\nletterbox(false)\nidle\n";

TEST_F(CScriptProcessTest, WithoutASkipLabelASkipRunsNothing) {
    load("letterbox(true)\nidle\n");
    frame();
    EXPECT_FALSE(script_.skipCinematic());
    EXPECT_TRUE(letterboxed());
}

TEST_F(CScriptProcessTest, ASkipRunsFromItsLabelUntilTheLetterboxIsDown) {
    load(std::string(kSkippableCinematic));
    frame();
    EXPECT_TRUE(script_.skipCinematic());
    EXPECT_FALSE(letterboxed());
    // It stopped past the letterbox, so the next frame idles there rather than running on.
    frame();
    EXPECT_FALSE(letterboxed());
}

// letterbox forgets the label, as the script's start does.
TEST_F(CScriptProcessTest, TheLetterboxOrTheStartForgetsTheSkipLabel) {
    load("setSkipLabel(done)\nletterbox(true)\nidle\n:done\nletterbox(false)\nidle\n");
    frame();
    EXPECT_FALSE(script_.skipCinematic());
    load(std::string(kSkippableCinematic));
    frame();
    script_.initRuntime();
    EXPECT_FALSE(script_.skipCinematic());
}

TEST_F(CScriptProcessTest, ASkipStopsWhereTheMissionEnds) {
    load("letterbox(true)\nsetSkipLabel(done)\nidle\n:done\nend\n");
    frame();
    EXPECT_TRUE(script_.skipCinematic());
    EXPECT_TRUE(letterboxed());
}

// The error is shown, and the skip goes on past it.
TEST_F(CScriptProcessTest, AnErrorInASkipIsShownAndTheSkipRunsOn) {
    load("letterbox(true)\nsetSkipLabel(done)\nidle\n:done\nreturn\nletterbox(false)\nidle\n");
    frame();
    EXPECT_CALL(raw_input_, getNextKeypress(_)).WillOnce(Return('x'));
    EXPECT_TRUE(script_.skipCinematic());
    EXPECT_FALSE(letterboxed());
}

// The 301st step quits, naming the line the skip was going on to.
TEST_F(CScriptProcessTest, ASkipOfMoreThanThreeHundredStepsIsALoop) {
    load("letterbox(true)\nsetSkipLabel(done)\nidle\n:done\ngoto done\n");
    frame();
    EXPECT_THAT([this] { static_cast<void>(script_.skipCinematic()); },
                ::testing::ThrowsMessage<common::CFatalError>(::testing::StrEq(
                    "Infinite loop detected trying to skip cinematic, at script line 5")));
}

// The wait holds the script over the frames until its time has passed, then the frame runs on.
TEST_F(CScriptProcessTest, AWaitHoldsTheScriptForItsTime) {
    load("wait(0.6)\nletterbox(true)\nidle\n");
    frame();
    frame();
    EXPECT_FALSE(letterboxed());
    frame();
    EXPECT_TRUE(letterboxed());
}

// Each wait takes its time from what the frame has left; one the frame can't finish goes on in
// the next. A frame whose time a wait uses up runs nothing after it.
TEST_F(CScriptProcessTest, WaitsShareTheFramesTime) {
    load("wait(0.1)\nwait(0.1)\nletterbox(true)\nwait(0.1)\nletterbox(false)\nidle\n");
    frame();
    EXPECT_TRUE(letterboxed());
    frame();
    EXPECT_FALSE(letterboxed());
    load("wait(0.25)\nletterbox(true)\nidle\n");
    frame();
    EXPECT_FALSE(letterboxed());
    frame();
    EXPECT_TRUE(letterboxed());
}

TEST_F(CScriptProcessTest, RunningANegativeWaitIsFatal) {
    load("wait(-1)\nidle\n");
    EXPECT_THAT([this] { script_.process(); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("CScript::processTimer - invalidTimeToWait")));
}

// The time still to wait is saved, and a loaded state waits only that long, where the whole wait
// would take a frame more.
TEST_F(CScriptProcessTest, AStateSavedInAWaitWaitsOutTheRest) {
    load("wait(0.9)\nletterbox(true)\nidle\n");
    frame();
    CSaveText save;
    script_.saveState(save);
    EXPECT_THAT(save.getText(), ::testing::HasSubstr("// cmdTimer\n0.65\n"));
    script_.initRuntime();
    common::CTextScanner scanner(save.getText());
    script_.loadState(scanner);
    frame();
    frame();
    EXPECT_FALSE(letterboxed());
    frame();
    EXPECT_TRUE(letterboxed());
}

// A skip runs out the wait's timer, which a skip with the letterbox already down leaves so.
TEST_F(CScriptProcessTest, ASkipRunsOutTheWaitsTimer) {
    load("setSkipLabel(done)\nwait(5)\n:done\nidle\n");
    frame();
    EXPECT_TRUE(script_.skipCinematic());
    CSaveText save;
    script_.saveState(save);
    EXPECT_THAT(save.getText(), ::testing::HasSubstr("// cmdTimer\n0\n"));
}

// A breakpoint's stop doesn't hold the frames a skip runs.
TEST_F(CScriptProcessTest, WhileACinematicSkipsAStoppedScriptRunsAgain) {
    load("breakPoint\nletterbox(true)\nidle\n");
    frame();
    frame();
    EXPECT_FALSE(letterboxed());
    game_.skipping_cinematic = true;
    frame();
    EXPECT_TRUE(letterboxed());
}

} // namespace
} // namespace nocturne::core
