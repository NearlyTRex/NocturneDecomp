#include "common/error/fatalerror.h"
#include "common/text/textscanner.h"
#include "core/actor/savetext.h"
#include "core/event/eventlist.h"
#include "platform/filesystem.h"
#include "tests/mocks/core/scriptfixture.h"
#include "tests/mocks/engine/twodfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <format>
#include <memory>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

using ::testing::EndsWith;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

// The events with nothing set, which the commands set things in and conditions read.
class CEventListStateTest : public CScriptFixture {
protected:
    [[nodiscard]] bool holds(std::string_view name) {
        return events_.evaluateCondition(name);
    }

    // What is written to events.txt, once it is.
    const std::string &recordEventsDump() {
        ON_CALL(file_system_, openFile(EndsWith("events.txt"), platform::EFileMode::Write))
            .WillByDefault([this](std::string_view /*path*/, platform::EFileMode /*mode*/) {
                return std::make_unique<engine::CRecordingFile>(events_dump_);
            });
        return events_dump_;
    }

    std::string events_dump_;

    void expectFatal(std::string_view commands, const std::string &message) {
        EXPECT_THAT([&] { events_.executeCommands(commands); },
                    ThrowsMessage<common::CFatalError>(StrEq(message)))
            << commands;
    }
};

TEST_F(CEventListStateTest, AnEventRaisedHoldsForTheNextFrameOnly) {
    events_.executeCommands("Open");
    EXPECT_FALSE(holds("open"));
    events_.process(0.0F);
    EXPECT_TRUE(holds("open"));
    events_.process(0.0F);
    EXPECT_FALSE(holds("open"));
}

TEST_F(CEventListStateTest, CheckedCommandsChangeNothing) {
    constexpr std::string_view kCommands = "Open; flagOn(a); setCounter(hits, 2); "
                                           "incCounter(more); gameFlagOn(won); setTimer(t, 1)";
    ASSERT_TRUE(events_.validateCommands(kCommands).has_value());
    events_.process(0.0F);
    EXPECT_FALSE(holds("open | a | won | t"));
    EXPECT_EQ(events_.getCounterValue("hits"), 0);
    EXPECT_EQ(events_.getCounterValue("more"), 0);
}

// A 101st event raised in a frame is fatal, but one raised again isn't counted. The frame's
// events are written to events.txt first.
TEST_F(CEventListStateTest, AFrameRaisesAtMost100Events) {
    const std::string &dump = recordEventsDump();
    std::string expected;
    for (int i = 0; i < 100; ++i) {
        events_.executeCommands(std::format("e{}", i));
        expected += std::format("E{}\n", i);
    }
    events_.executeCommands("E0");
    expectFatal("more", "Too many events - check events.txt");
    EXPECT_EQ(dump, expected);
}

TEST_F(CEventListStateTest, AFailedCommandSaysWhyAndTheNextRuns) {
    events_.executeCommands("bad name!; Next ; x23456789012345678901234567890123");
    EXPECT_EQ(console_.getRow(0), "Event name bad name! is not valid");
    EXPECT_EQ(console_.getRow(1), "Event name x23456789012345678901234567890123 is too long");
    events_.process(0.0F);
    EXPECT_TRUE(holds("NEXT"));
}

// A function has done its work before what follows it is found.
TEST_F(CEventListStateTest, AFunctionRunsBeforeCharactersAfterItAreFound) {
    events_.executeCommands("setCounter(count, 1) more");
    EXPECT_EQ(console_.getRow(0), "Extra characters found");
    EXPECT_EQ(events_.getCounterValue("count"), 1);
}

TEST_F(CEventListStateTest, AFunctionNotPortedQuitsWhenRun) {
    expectFatal("lightning()", "CEventList::executeCommand's lightning function is not ported yet");
}

TEST_F(CEventListStateTest, APersistentEventHoldsUntilCleared) {
    events_.executeCommands("flagOn(Door)");
    EXPECT_TRUE(holds("door"));
    events_.process(0.0F);
    events_.executeCommands("flagOn(DOOR); flagOn()");
    EXPECT_TRUE(holds("Door"));
    events_.executeCommands("flagOff(door); flagOff(door)");
    EXPECT_FALSE(holds("Door"));
}

// The flags are written to events.txt first.
TEST_F(CEventListStateTest, A101stPersistentEventIsFatal) {
    const std::string &dump = recordEventsDump();
    std::string expected;
    for (int i = 0; i < 100; ++i) {
        events_.addOrRemovePersistentEvent(std::format("p{}", i), true);
        expected += std::format("P{}\n", i);
    }
    expectFatal("flagOn(more)", "Too many persistent events - check events.txt");
    EXPECT_EQ(dump, expected);
}

// A dump that can't be written leaves only the quit.
TEST_F(CEventListStateTest, AFullListQuitsWhenEventsTxtCantBeWritten) {
    for (int i = 0; i < 100; ++i) {
        events_.addOrRemovePersistentEvent(std::format("p{}", i), true);
    }
    expectFatal("flagOn(more)", "Too many persistent events - check events.txt");
}

TEST_F(CEventListStateTest, AFlagNameOf32CharactersIsFatal) {
    const std::string name(32, 'f');
    EXPECT_THAT(
        [&] { events_.addOrRemovePersistentEvent(name, true); },
        ThrowsMessage<common::CFatalError>(StrEq(std::format("Event name {} too long!", name))));
}

// A new mission keeps the game flags; a game started or loaded doesn't.
TEST_F(CEventListStateTest, AGameFlagOutlastsAReset) {
    events_.executeCommands("gameFlagOn(won); flagOn(door)");
    events_.reset();
    EXPECT_TRUE(holds("WON"));
    EXPECT_FALSE(holds("door"));
    events_.resetGameFlags();
    EXPECT_FALSE(holds("won"));
    events_.executeCommands("gameFlagOn(won); gameFlagOff(WON)");
    EXPECT_FALSE(holds("won"));
}

// Every game has as many game flags as persistent events, written to events.txt when full.
TEST_F(CEventListStateTest, A101stGameFlagIsFatal) {
    const std::string &dump = recordEventsDump();
    std::string expected;
    for (int i = 0; i < 100; ++i) {
        events_.addOrRemoveGameFlag(std::format("g{}", i), true);
        expected += std::format("G{}\n", i);
    }
    expectFatal("gameFlagOn(more)", "Too many game flags - check events.txt!");
    EXPECT_EQ(dump, expected);
}

TEST_F(CEventListStateTest, ATimerHoldsUntilItRunsOut) {
    events_.executeCommands("setTimer(Wait, 1.5)");
    EXPECT_TRUE(holds("wait"));
    events_.process(1.0F);
    EXPECT_TRUE(holds("wait"));
    events_.process(0.5F);
    EXPECT_FALSE(holds("wait"));
}

TEST_F(CEventListStateTest, ATimerSetAgainStartsOverOrStops) {
    events_.executeCommands("setTimer(wait, 1); setTimer(WAIT, 3)");
    events_.process(2.0F);
    EXPECT_TRUE(holds("wait"));
    events_.executeCommands("setTimer(wait, 0); setTimer(other, 0)");
    EXPECT_FALSE(holds("wait | other"));
}

TEST_F(CEventListStateTest, ATimerOfNegativeSecondsIsFatal) {
    EXPECT_THAT([&] { events_.setTimerEvent("wait", -1.0F); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("CEventList::setTimerEvent - invalid duration for wait: -1.000000")));
}

TEST_F(CEventListStateTest, AnEleventhTimerIsFatal) {
    for (int i = 0; i < 10; ++i) {
        events_.setTimerEvent(std::format("t{}", i), 1.0F);
    }
    expectFatal("setTimer(more, 1)", "CEventList::setTimerEvent - too many timers!");
}

TEST_F(CEventListStateTest, ACounterCountsAndIsForgottenAtNone) {
    EXPECT_EQ(events_.getCounterValue("hits"), 0);
    events_.executeCommands("incCounter( hits ); incCounter( HITS )");
    EXPECT_EQ(events_.getCounterValue("Hits"), 2);
    events_.executeCommands("setCounter( hits , 5)");
    EXPECT_EQ(events_.getCounterValue("hits"), 5);
    events_.executeCommands("setCounter(hits); setCounter(none)");
    EXPECT_EQ(events_.getCounterValue("hits"), 0);
}

TEST_F(CEventListStateTest, AnEleventhCounterIsFatal) {
    for (int i = 0; i < 10; ++i) {
        events_.setCounter(std::format("c{}", i), 1);
    }
    expectFatal("setCounter(more, 1)", "CEventList::setCounter - too many counters!");
}

// The events, in capitals, the timers' seconds, the counters' values and the game flags.
TEST_F(CEventListStateTest, ASavedStateHoldsEveryList) {
    events_.executeCommands("open; flagOn(door); setTimer(Wait, 1.5); setCounter(Hits, 3)");
    events_.process(0.25F);
    events_.executeCommands("shut; gameFlagOn(won)");
    CSaveText save;
    events_.saveState(save);
    EXPECT_EQ(save.getText(),
              "// CEventList version\n5\n// eventCount, list\n1\nSHUT\n"
              "// currentEventCount, list\n1\nOPEN\n// persistentEventCount, list\n1\nDOOR\n"
              "// timerCount, list(duration, name)\n1\n1.250000, Wait\n"
              "// counterCount, list(value, name)\n1\n3, Hits\n"
              "// actorVarCount, list(varName, actorName)\n0\n// gameFlagCount, list\n1\nWON\n");
}

TEST_F(CEventListStateTest, ALoadedStateIsTheOneSaved) {
    events_.executeCommands("open; flagOn(door); setTimer(Wait, 1.5); setCounter(Hits, 3)");
    events_.process(0.25F);
    events_.executeCommands("shut; gameFlagOn(won)");
    CSaveText save;
    events_.saveState(save);
    events_.reset();
    events_.resetGameFlags();
    common::CTextScanner scanner(save.getText());
    events_.loadState(scanner);
    EXPECT_TRUE(scanner.atEnd());
    CSaveText again;
    events_.saveState(again);
    EXPECT_EQ(again.getText(), save.getText());
    EXPECT_TRUE(holds("open & door & wait & won"));
    EXPECT_EQ(events_.getCounterValue("hits"), 3);
}

// Before version 5 a state has no game flags, and those set are kept.
TEST_F(CEventListStateTest, AnOlderStateKeepsTheGameFlags) {
    events_.executeCommands("gameFlagOn(won); flagOn(door)");
    common::CTextScanner scanner("// v\n4\n// e\n0\n// c\n0\n// p\n0\n// t\n0\n// n\n0\n// a\n0\n");
    events_.loadState(scanner);
    EXPECT_TRUE(holds("won"));
    EXPECT_FALSE(holds("door"));
}

} // namespace
} // namespace nocturne::core
