#include "common/error/fatalerror.h"
#include "common/text/textscanner.h"
#include "core/actor/demonactor.h"
#include "core/actor/savetext.h"
#include "core/event/eventlist.h"
#include "tests/mocks/core/scriptfixture.h"
#include "tests/mocks/core/testactor.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <format>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

using ::testing::StrEq;
using ::testing::ThrowsMessage;

// The actors Mob and Lever1, both in the set.
class CEventListActorVarTest : public CScriptFixture {
protected:
    CEventListActorVarTest() {
        addActor("Mob", kScriptCharacterType);
        addActor("Lever1", kScriptDoorType);
        putActorsInSet();
    }

    [[nodiscard]] CDemonActor *actor(std::string_view name) const {
        return mission_.findActorByName(name);
    }
};

TEST_F(CEventListActorVarTest, AVariableIsUnsetUntilItNamesAnActor) {
    EXPECT_EQ(events_.getActorByVarName("@who"), nullptr);
    events_.setActorVariable("@who", nullptr);
    EXPECT_EQ(events_.getActorByVarName("@who"), nullptr);
    events_.setActorVariable("@who", actor("Mob"));
    EXPECT_EQ(events_.getActorByVarName("@WHO"), actor("Mob"));
}

TEST_F(CEventListActorVarTest, SettingAVariableAgainRenamesItsActor) {
    events_.setActorVariable("@who", actor("Mob"));
    events_.setActorVariable("@WHO", actor("Lever1"));
    EXPECT_EQ(events_.getActorByVarName("@who"), actor("Lever1"));
}

// The actor is kept by name, so another of that name in the set is the one found.
TEST_F(CEventListActorVarTest, TheActorIsFoundByItsNameAmongTheSets) {
    events_.setActorVariable("@who", actor("Mob"));
    actor("Mob")->setActorName("Moved");
    EXPECT_EQ(events_.getActorByVarName("@who"), nullptr);
    actor("Lever1")->setActorName("MOB");
    EXPECT_EQ(events_.getActorByVarName("@who"), actor("MOB"));
}

TEST_F(CEventListActorVarTest, AnActorOutsideTheSetIsNamedByNoVariable) {
    events_.setActorVariable("@who", actor("Mob"));
    set_.setActors({});
    EXPECT_EQ(events_.getActorByVarName("@who"), nullptr);
}

TEST_F(CEventListActorVarTest, ANullActorClearsTheVariableAndKeepsTheOthers) {
    events_.setActorVariable("@first", actor("Mob"));
    events_.setActorVariable("@second", actor("Mob"));
    events_.setActorVariable("@third", actor("Lever1"));
    events_.setActorVariable("@Second", nullptr);
    EXPECT_EQ(events_.getActorByVarName("@second"), nullptr);
    EXPECT_EQ(events_.getActorByVarName("@first"), actor("Mob"));
    EXPECT_EQ(events_.getActorByVarName("@third"), actor("Lever1"));
}

TEST_F(CEventListActorVarTest, ResetForgetsEveryVariable) {
    events_.setActorVariable("@who", actor("Mob"));
    events_.reset();
    EXPECT_EQ(events_.getActorByVarName("@who"), nullptr);
}

TEST_F(CEventListActorVarTest, AnActorWithoutANameIsFatal) {
    CTestActor nameless(kScriptCharacterType);
    EXPECT_THAT(
        [&] { events_.setActorVariable("@who", &nameless); },
        ThrowsMessage<common::CFatalError>(
            StrEq("Tried to assign actor var @who an actor of type CTestCharacter with no name")));
}

// Saved, each variable is its name and its actor's, quoted, and every other list is empty.
TEST_F(CEventListActorVarTest, ASavedStateHoldsTheActorVariables) {
    events_.setActorVariable("@who", actor("Mob"));
    events_.setActorVariable("@lever", actor("Lever1"));
    CSaveText save;
    events_.saveState(save);
    EXPECT_EQ(save.getText(),
              "// CEventList version\n5\n// eventCount, list\n0\n// currentEventCount, list\n0\n"
              "// persistentEventCount, list\n0\n// timerCount, list(duration, name)\n0\n"
              "// counterCount, list(value, name)\n0\n"
              "// actorVarCount, list(varName, actorName)\n2\n\"@who\", \"Mob\"\n"
              "\"@lever\", \"Lever1\"\n// gameFlagCount, list\n0\n");
}

// A load forgets what was set before, and a saved state loads back as it was.
TEST_F(CEventListActorVarTest, ALoadedStateIsTheOneSaved) {
    events_.setActorVariable("@who", actor("Mob"));
    events_.setActorVariable("@lever", actor("Lever1"));
    CSaveText save;
    events_.saveState(save);
    events_.setActorVariable("@other", actor("Mob"));
    common::CTextScanner scanner(save.getText());
    events_.loadState(scanner);
    EXPECT_TRUE(scanner.atEnd());
    CSaveText again;
    events_.saveState(again);
    EXPECT_EQ(again.getText(), save.getText());
    EXPECT_EQ(events_.getActorByVarName("@other"), nullptr);
}

// The lists not kept are passed over, the timers from version 2 and the counters from 3; there
// are no actor variables before version 4 or game flags before 5.
TEST_F(CEventListActorVarTest, AnOlderStateLoadsWhatItHolds) {
    events_.setActorVariable("@who", actor("Mob"));
    const std::string text = "// v\n3\n// e\n1\nopen\n// c\n0\n// p\n2\nA\nB\n// t\n1\n1.5, tick\n"
                             "// n\n1\n3, count\nafter\n";
    common::CTextScanner scanner(text);
    events_.loadState(scanner);
    EXPECT_EQ(events_.getActorByVarName("@who"), nullptr);
    EXPECT_EQ(scanner.readLine(), "after");
    const std::string first = "// v\n1\n// e\n0\n// c\n0\n// p\n0\nafter\n";
    common::CTextScanner first_scanner(first);
    events_.loadState(first_scanner);
    EXPECT_EQ(first_scanner.readLine(), "after");
}

// Past the 25 there can be, a saved variable is dropped.
TEST_F(CEventListActorVarTest, ALoadKeepsAtMost25Variables) {
    std::string text = "// v\n4\n// e\n0\n// c\n0\n// p\n0\n// t\n0\n// n\n0\n// a\n26\n";
    for (int i = 0; i < 26; ++i) {
        text += std::format("\"@v{}\", \"Mob\"\n", i);
    }
    common::CTextScanner scanner(text);
    events_.loadState(scanner);
    EXPECT_EQ(events_.getActorByVarName("@v24"), actor("Mob"));
    EXPECT_EQ(events_.getActorByVarName("@v25"), nullptr);
}

TEST_F(CEventListActorVarTest, ANewerStateIsFatal) {
    common::CTextScanner scanner("// CEventList version\n6\n");
    EXPECT_THAT([&] { events_.loadState(scanner); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("CEventList::loadState - file version 6 is newer than .EXE, which can "
                          "only handle up to version 5")));
}

// Setting one already set, or clearing one, doesn't count against the 25.
TEST_F(CEventListActorVarTest, A26thVariableIsFatal) {
    for (int i = 0; i < 25; ++i) {
        events_.setActorVariable(std::format("@v{}", i), actor("Mob"));
    }
    events_.setActorVariable("@v0", actor("Lever1"));
    events_.setActorVariable("@extra", nullptr);
    EXPECT_THAT(
        [&] { events_.setActorVariable("@extra", actor("Mob")); },
        ThrowsMessage<common::CFatalError>(
            StrEq("CEventList::setActorVariable - already too many actor variables.  Max is 25.")));
}

} // namespace
} // namespace nocturne::core
