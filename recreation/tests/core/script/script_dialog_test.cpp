#include "common/text/textscanner.h"
#include "core/actor/savetext.h"
#include "core/charactr/deathstate.h"
#include "core/game/letterbox.h"
#include "core/sound/sound.h"
#include "platform/filesystem.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/core/scriptfixture.h"
#include "tests/mocks/core/testhero.h"
#include "tests/mocks/sound/wavfile.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <format>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::HasSubstr;
using ::testing::Return;

// A character Mob and a door Door1, and a dialogue database whose lines Mob, someone missing and
// the Stranger say. There is no game hero for "$" unless the test adds one.
class CScriptDialogTest : public CScriptFixture {
protected:
    CScriptDialogTest() {
        addActor("Mob", kScriptCharacterType);
        addActor("Door1", kScriptDoorType);
        givenFile("world\\m1.txt",
                  "hello, Mob, Hello.\nbye, Nobody, Bye.\nlater, stranger, Later.\n");
    }
};

TEST_F(CScriptDialogTest, SayTakesASpeakerASoundAndACaption) {
    expectPasses("say(Mob, hi.wav, Hello)\nstartSay( Mob , hi.wav , )\nsay($, hi.wav, Hi)\n");
    expectSyntaxError(
        "say(Door1, hi.wav, Hi)\n", 1,
        "Actor \"Door1\" is of type CTestDoor, this command requires an actor of type "
        "CCharacter.");
    expectSyntaxError("startSay(Nobody, hi.wav, Hi)\n", 1, "Actor \"Nobody\" does not exist.");
    expectSyntaxError("say Mob\n", 1, "No opening parenthesis");
    expectSyntaxError("startSay Mob\n", 1, "No opening parenthesis");
    expectSyntaxError(std::format("say(Mob, hi.wav, {})\n", std::string(500, 'x')), 1,
                      "Argument too long");
}

// The original's scan of "speaker, sound," had to take five characters.
TEST_F(CScriptDialogTest, SayNeedsItsSpeakerAndSound) {
    expectSyntaxError("say(Mob, hi.wav)\n", 1, "Error parsing speaker and wav arguments");
    expectSyntaxError("startSay(a,b,c)\n", 1, "Error parsing speaker and wav arguments");
    expectPasses("say(Mob, b,c)\n");
}

TEST_F(CScriptDialogTest, DbSayTakesALineOfTheDatabaseWhoseSpeakerMustExist) {
    expectPasses("dbSay(hello)\ndbStartSay( hello.wav )\ndbSay(later)\n");
    expectSyntaxError("dbSay(bye)\n", 1, "Actor \"Nobody\" does not exist.");
    expectSyntaxError("dbStartSay(bye)\n", 1, "Actor \"Nobody\" does not exist.");
    expectSyntaxError("dbSay()\n", 1, "Error parsing dbSay arguments");
    expectSyntaxError("dbStartSay()\n", 1, "Error parsing dbSay arguments");
}

// A line the database doesn't hold is the Stranger's: "$", which names no one until there is a
// hero.
TEST_F(CScriptDialogTest, AMissingLineIsTheStrangers) {
    expectPasses("dbSay(missing)\n");
    addHero();
    expectPasses("dbStartSay(missing)\n");
}

TEST_F(CScriptDialogTest, SetSpeakerTakesACharacterOrNoOne) {
    expectPasses("setSpeaker()\nsetSpeaker(Mob)\nsetSpeaker(@nobody) junk\n");
    expectSyntaxError("setSpeaker(Door1)\n", 1,
                      "Actor \"Door1\" is of type CTestDoor, this command requires an actor of "
                      "type CCharacter.");
    expectSyntaxError("setSpeaker Mob\n", 1, "No opening parenthesis");
}

TEST_F(CScriptDialogTest, SetSayTimeOverrideTakesSecondsOrNothing) {
    expectPasses("setSayTimeOverride()\nsetSayTimeOverride ( 2.5 )\n");
    expectSyntaxError("setSayTimeOverride 2.5\n", 1,
                      "Error parsing setSayTimeOverride parameters.");
    expectSyntaxError("setSayTimeOverride(long)\n", 1,
                      "Error parsing setSayTimeOverride parameters.");
}

// The same, run a quarter second a frame, with the game's hero, a test hero as dead as the test
// says, and an output that plays sound\hi.wav, ten seconds long.
class CScriptSayTest : public CScriptDialogTest {
protected:
    static constexpr float kQuarterSecond = 0.25F;

    CScriptSayTest() {
        auto owned = std::make_unique<CTestHero>(actor_);
        hero_ = owned.get();
        addHero(std::move(owned));
        game_.slamDT(kQuarterSecond);
        ON_CALL(audio_device_, open).WillByDefault(Return(true));
        givenFile("sound\\hi.wav", sound::makeConstantWav(std::size_t{22050} * 10, 8192));
        ON_CALL(file_system_, findFiles(std::string_view("sound\\*.wav")))
            .WillByDefault(Return(std::vector<platform::SFileInfo>{{.name = "hi.wav"}}));
        sound_.findAllSoundFiles();
        EXPECT_TRUE(sound_main_.enableSoundSystem());
    }

    void load(const std::string &text) {
        givenFile("world\\m1.scr", text);
        ASSERT_TRUE(script_.loadScript("m1.scr", true));
        script_.initRuntime();
    }

    [[nodiscard]] std::string saved() const {
        CSaveText save;
        script_.saveState(save);
        return save.getText();
    }

    [[nodiscard]] static std::string caption(std::string_view text) {
        return std::format("// currentMessage\n\"{}\"\n", text);
    }

    [[nodiscard]] static std::string speaker(std::string_view name) {
        return std::format("// whoIsSpeaking\n\"{}\"\n", name);
    }

    [[nodiscard]] bool letterboxed() const {
        return game_.letterbox_mode == ELetterbox::On;
    }

    CTestHero *hero_ = nullptr;
};

// The line is shown, said by the hero, until its time is over, the script held on it; then the
// hero is let go and the script goes on.
TEST_F(CScriptSayTest, RunningSayHoldsOnTheLineUntilItIsOver) {
    load("say($, 0.6, Hello)\nletterbox(true)\nidle\n");
    script_.process();
    const std::string held = saved();
    EXPECT_THAT(held, HasSubstr(caption("Hello")));
    EXPECT_THAT(held, HasSubstr(speaker(hero_->getActorName())));
    script_.process();
    EXPECT_FALSE(letterboxed());
    script_.process();
    EXPECT_TRUE(letterboxed());
    EXPECT_THAT(saved(), HasSubstr(caption("") + "// cmdTimer\n-1\n// dialogWavTime\n-1\n" +
                                   speaker("(none)")));
}

// A start shows the line and runs on past it.
TEST_F(CScriptSayTest, RunningAStartGoesOnPastTheLine) {
    load("startSay($, 5, Hi)\nletterbox(true)\nidle\n");
    script_.process();
    EXPECT_TRUE(letterboxed());
    EXPECT_THAT(saved(), HasSubstr(caption("Hi") + "// cmdTimer\n-1\n// dialogWavTime\n-1\n" +
                                   speaker(hero_->getActorName())));
    load("dbStartSay(later)\nletterbox(true)\nidle\n");
    script_.process();
    EXPECT_TRUE(letterboxed());
    EXPECT_THAT(saved(), HasSubstr(caption("Later.")));
}

// The line's sound plays on the dialogue channel for its length; a dying speaker's is killed,
// its caption left.
TEST_F(CScriptSayTest, ALineIsAsLongAsItsSoundWhichStopsWithItsSpeaker) {
    load("say($, hi.wav, Hi)\nidle\n");
    script_.process();
    EXPECT_EQ(sound_main_.countActiveSfx(), 1);
    EXPECT_THAT(saved(), HasSubstr("// dialogWavTime\n10\n"));
    hero_->death_state = EDeathState::DEATH_STATE_DYING;
    script_.process();
    EXPECT_EQ(sound_main_.countActiveSfx(), 0);
    EXPECT_THAT(saved(), HasSubstr(caption("Hi")));
    hero_->death_state = EDeathState::DEATH_STATE_ALIVE;
    load("startSay($, hi.wav, Hi)\nidle\n");
    script_.process();
    ASSERT_EQ(sound_main_.countActiveSfx(), 1);
    sound_main_.enableSfxChannel(CSound::kDialogChannel, false);
    EXPECT_EQ(sound_main_.countActiveSfx(), 0);
}

// A missing sound is 0.4 seconds and two hundredths a character, here 0.44 seconds.
TEST_F(CScriptSayTest, AMissingSoundsLineIsTimedByItsCaption) {
    load("say($, gone.wav, Hi)\nletterbox(true)\nidle\n");
    script_.process();
    EXPECT_THAT(saved(), HasSubstr("// dialogWavTime\n0.44\n"));
    EXPECT_FALSE(letterboxed());
    script_.process();
    EXPECT_TRUE(letterboxed());
}

// A line of the database the script holds on, the Stranger's when the database lacks it.
TEST_F(CScriptSayTest, RunningDbSayHoldsOnTheDatabasesLine) {
    load("dbSay(missing)\nidle\n");
    script_.process();
    EXPECT_THAT(saved(), HasSubstr(caption("[Can't find missing in database]") +
                                   "// cmdTimer\n0.79\n// dialogWavTime\n1.04\n" +
                                   speaker(hero_->getActorName())));
}

// The override times every line, playing none of their sounds, until it is taken away by none
// or less than none.
TEST_F(CScriptSayTest, TheSayTimeOverrideTimesTheLines) {
    load("setSayTimeOverride(0.2)\nsay($, hi.wav, Hi)\nidle\n");
    script_.process();
    EXPECT_EQ(sound_main_.countActiveSfx(), 0);
    EXPECT_THAT(saved(), HasSubstr(speaker("(none)")));
    for (const std::string_view off : {"setSayTimeOverride()", "setSayTimeOverride(-1)"}) {
        load(std::format("setSayTimeOverride(0.2)\n{}\nsay($, 3, Hi)\nidle\n", off));
        script_.process();
        EXPECT_THAT(saved(), HasSubstr("// dialogWavTime\n3\n"));
    }
}

// Through a variable naming no one, a line is no one's and over at once, cutting off what was
// shown.
TEST_F(CScriptSayTest, ALineOfNoOneEndsAtOnce) {
    load("display(Yo)\nsay(@nobody, 5, Hi)\nletterbox(true)\nidle\n");
    script_.process();
    EXPECT_TRUE(letterboxed());
    EXPECT_THAT(saved(), HasSubstr(caption("")));
}

// The cameras follow the speaker, unless the focus is locked.
TEST_F(CScriptSayTest, TheCamerasFollowTheSpeaker) {
    load("setFocusActor(Door1)\nstartSay($, 5, Hi)\nidle\n");
    script_.process();
    EXPECT_EQ(script_.getFocusActor(), hero_);
    load("setFocusActor(Door1)\nlockFocusActor(!door)\nstartSay($, 5, Hi)\nidle\n");
    script_.process();
    EXPECT_EQ(script_.getFocusActor(), mission_.findActorByName("Door1"));
}

// setSpeaker makes the character the speaker and the focus; none makes neither, and one missing
// through a variable no speaker; a locked focus stays.
TEST_F(CScriptSayTest, SetSpeakerMakesTheSpeakerTheFocus) {
    load("setFocusActor(Door1)\nsetSpeaker($)\nidle\n");
    script_.process();
    EXPECT_EQ(script_.getFocusActor(), hero_);
    EXPECT_THAT(saved(), HasSubstr(speaker(hero_->getActorName())));
    load("setSpeaker($)\nsetSpeaker()\nidle\n");
    script_.process();
    EXPECT_EQ(script_.getFocusActor(), nullptr);
    EXPECT_THAT(saved(), HasSubstr(speaker("(none)")));
    load("setSpeaker($)\nsetSpeaker(@nobody)\nidle\n");
    script_.process();
    EXPECT_EQ(script_.getFocusActor(), hero_);
    EXPECT_THAT(saved(), HasSubstr(speaker("(none)")));
    load("lockFocusActor(!door)\nsetFocusActor(Door1)\nsetSpeaker($)\nidle\n");
    script_.process();
    EXPECT_EQ(script_.getFocusActor(), mission_.findActorByName("Door1"));
}

// The speaker is given the line's time, and the mission lets the speaker go when that runs out,
// which only cuts off the speaker's own line.
TEST_F(CScriptSayTest, ASpeakersLineRunsOutWithItsTimer) {
    load("startSay($, 0.5, Hi)\nidle\n");
    script_.process();
    EXPECT_EQ(hero_->getSpeechTimer(), 0.5F);
    mission_.releaseSpeaker(common::required(mission_.findActorByName("Door1"), "the door"));
    EXPECT_THAT(saved(), HasSubstr(caption("Hi")));
    mission_.releaseSpeaker(*hero_);
    EXPECT_THAT(saved(), HasSubstr(caption("") + "// cmdTimer\n-1\n// dialogWavTime\n-1\n" +
                                   speaker("(none)")));
}

// A skip cuts the line off, and its length is run out.
TEST_F(CScriptSayTest, ASkipCutsTheLineOff) {
    load("setSkipLabel(done)\nsay($, 5, Hi)\n:done\nidle\n");
    script_.process();
    EXPECT_TRUE(script_.skipCinematic());
    EXPECT_THAT(saved(), HasSubstr(caption("") + "// cmdTimer\n0\n// dialogWavTime\n0\n" +
                                   speaker("(none)")));
}

// The speaker and the line's length are saved, and loaded; a saved speaker that isn't a
// character is none.
TEST_F(CScriptSayTest, TheSpeakerAndTheLinesLengthAreSaved) {
    load("say($, 2, Hi)\nidle\n");
    script_.process();
    const std::string state = saved();
    EXPECT_THAT(state, HasSubstr("// cmdTimer\n1.75\n// dialogWavTime\n2\n" +
                                 speaker(hero_->getActorName())));
    script_.initRuntime();
    common::CTextScanner scanner(state);
    script_.loadState(scanner);
    EXPECT_EQ(saved(), state);
    std::string door = state;
    door.replace(door.find(hero_->getActorName(), door.find("whoIsSpeaking")),
                 hero_->getActorName().size(), "Door1");
    common::CTextScanner door_scanner(door);
    script_.loadState(door_scanner);
    EXPECT_THAT(saved(), HasSubstr(speaker("(none)")));
}

} // namespace
} // namespace nocturne::core
