#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/event/eventlist.h"
#include "core/lever/lever.h"
#include "core/npc/npc.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/deformablemodelmanager.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/core/deformablemodelfixture.h"
#include "tests/mocks/core/scriptfixture.h"
#include "tests/mocks/core/setfilefixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <format>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::ElementsAre;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

constexpr CDemonActorType kLeverType = makeActorType("CTestLever", &CLever::kType, nullptr, 1);

// A hero Gabriel, a character Mob and a lever Lever1, with no game hero for "$" unless the test
// adds one.
class CEventListCommandTest : public CScriptFixture {
protected:
    CEventListCommandTest() {
        addActor("Gabriel", kScriptHeroType);
        addActor("Mob", kScriptCharacterType);
        addActor("Lever1", kLeverType);
    }

    // A set with a spotlight Beam of two filters, a light omni that isn't one, and a camera cam1.
    void givenLightsAndCamera() {
        givenSet({.lights = "2\n" + lightText("omni", 1) + lightText("Beam", 0),
                  .cameras = "1\n" + cameraText("cam1"),
                  .pvs = "0\n"});
    }

    void expectValid(std::string_view commands) {
        EXPECT_TRUE(events_.validateCommands(commands).has_value()) << commands;
    }

    void expectError(std::string_view commands, std::string_view message) {
        const CEventList::CheckResult result = events_.validateCommands(commands);
        ASSERT_FALSE(result.has_value()) << commands;
        EXPECT_EQ(result.error(), message) << commands;
    }

    void expectNotPorted(std::string_view commands, const std::string &message) {
        EXPECT_THAT([&] { return events_.validateCommands(commands); },
                    ThrowsMessage<common::CFatalError>(StrEq(message)))
            << commands;
    }

    static std::string wrongClass(const std::string &name, const std::string &type,
                                  const std::string &needed) {
        return std::format("Actor \"{}\" is of type {}, this command requires an actor of type {}.",
                           name, type, needed);
    }
};

TEST_F(CEventListCommandTest, NothingOrNoneIsValid) {
    expectValid("");
    expectValid("NONE");
    expectValid(std::string_view("\0garbage", 8));
}

TEST_F(CEventListCommandTest, CommandsAreSeparatedBySemicolonsAndEmptyOnesPassedOver) {
    expectValid(" .flagOn(a) ; ; flagOff(b) ;");
    expectError("flagOn(a); bogus(1)", "Unknown meta-function starting at bogus(1)");
}

TEST_F(CEventListCommandTest, ACommandWithoutParenthesesRaisesAnEvent) {
    expectValid("door_open-2");
    expectValid(std::string(31, 'e'));
    expectError(std::string(32, 'e'),
                std::format("Event name {} is too long", std::string(32, 'e')));
    expectError("bad name", "Event name bad name is not valid");
}

// The name must be followed by something other than a letter or digit.
TEST_F(CEventListCommandTest, AFunctionIsKnownByItsWholeName) {
    expectError("flagOnce(a)", "Unknown meta-function starting at flagOnce(a)");
    expectError("flagOn_x(a)", "No opening parenthesis");
}

TEST_F(CEventListCommandTest, NothingMayFollowTheArguments) {
    expectValid("flagOn(a)  ");
    expectError("flagOn(a) junk", "Extra characters found");
}

// The parentheses must hold fewer than 32 characters, spaces included. Without a '(' anywhere the
// command is an event's name.
TEST_F(CEventListCommandTest, AFlagsNameIsShorterThan32Characters) {
    for (const char *command : {"flagOn", "flagOff", "gameFlagOn", "gameFlagOff"}) {
        expectValid(std::format("{} ({})", command, std::string(31, 'f')));
        expectError(std::format("{}({} )", command, std::string(31, 'f')), "Argument too long");
        expectError(std::format("{} f()", command), "No opening parenthesis");
        expectError(std::format("{} f", command),
                    std::format("Event name {} f is not valid", command));
    }
}

TEST_F(CEventListCommandTest, AdvanceLightFilterTakesASpotlight) {
    givenLightsAndCamera();
    expectValid("advanceLightFilter( beam )");
    expectError("advanceLightFilter(omni)", "SpotLight omni doesn't exist.");
    expectError("advanceLightFilter beam()", "No opening parenthesis");
}

TEST_F(CEventListCommandTest, CreateExplosionTakesARadiusAPlaceAndADamage) {
    expectValid("createExplosion( 5 , 1 , 2 , 3 ) ; createExplosion(5, Mob) ; "
                "createExplosion(5, Mob , 10 ) ; createExplosion(5, $)");
    expectError("createExplosion(5, Nobody)", "Actor \"Nobody\" does not exist.");
    expectError("createExplosion(big, Mob)", "Error parsing createExplosion() parms");
    expectError("createExplosion(5, )", "Error parsing createExplosion() parms");
    expectError("createExplosion(5, Mob, much)", "Error parsing createExplosion() parms");
    expectError("createExplosion(5, Mob",
                "Error parsing createExplosion() parms, expected matching ')'");
}

TEST_F(CEventListCommandTest, DeleteActorTakesAnyActor) {
    expectValid("deleteActor( Lever1 ) ; deleteActor($)");
    expectError("deleteActor(Nobody)", "Actor \"Nobody\" does not exist.");
    expectError("deleteActor Mob()", "No opening parenthesis");
}

TEST_F(CEventListCommandTest, DisplayBitmapTakesABitmapOfItsSize) {
    givenFile("art\\pic.raw", std::string(8, 'x'));
    expectValid("displayBitmap( pic.raw, 4, 2 )");
    expectError("displayBitmap(pic.raw, 3, 3)",
                "Bitmap file size does not match specified dimensions");
    expectError("displayBitmap(none.raw, 1, 1)", "Bitmap doesn't exist");
    expectError("displayBitmap(pic.raw)", "Error parsing displayBitmap() parms");
}

TEST_F(CEventListCommandTest, TheFadesTakeTheirNumbers) {
    expectValid("fadeAmbientSound(0.5, 2) ; fadeSfx( bell , 0.5, 2 )");
    expectError("fadeAmbientSound(0.5)", "Error parsing fadeAmbientSound parms");
    expectError("fadeSfx(bell, 0.5)", "Error parsing fadeSfx parms");
}

// The original's message for hurtCharacter names killHero.
TEST_F(CEventListCommandTest, HurtCharacterTakesACharacterADamageTypeAndAnAmount) {
    expectValid("hurtCharacter( Mob , fire ,10) ; hurtCharacter($, electrocute, 1)");
    expectError("hurtCharacter(Mob, laser, 10)",
                "Unknown damage type \"laser\" in hurtCharacter command.");
    expectError("hurtCharacter(Lever1, Fire, 1)", wrongClass("Lever1", "CTestLever", "CCharacter"));
    expectError("hurtCharacter(Mob)", "Syntax error in killHero() parms");
}

// The original's scan had to take five characters, so a two-letter counter needs a space.
TEST_F(CEventListCommandTest, IncCounterTakesACounter) {
    expectValid("incCounter(count) ; incCounter( ab )");
    expectError("incCounter(ab)", "Error parsing incCounter arguments");
    expectError("incCounter()", "Error parsing incCounter arguments");
}

TEST_F(CEventListCommandTest, KillCharacterTakesADeathTypeAndADirection) {
    expectValid("killCharacter(Mob, FALL) ; killCharacter(Mob, fall, 1, 2, 3) ; "
                "killCharacter( Mob , fall , 1 , 2 , 3 , 90) ; killCharacter(Mob, gas)");
    expectError("killCharacter(Mob, melt)",
                "Unknown death type \"melt\" in killCharacter command.");
    expectError("killCharacter(Nobody, fall)", "Actor \"Nobody\" does not exist.");
    expectError("killCharacter(Mob)", "Syntax error in killCharacter() parms");
}

// The death type isn't trimmed, so a space after it makes it unknown.
TEST_F(CEventListCommandTest, KillHeroTakesADeathType) {
    expectValid("killHero(fall) ; killHero( gas)");
    expectError("killHero( fall )", "Unknown death type \"fall \" in killHero command.");
    expectError("killHero()", "Syntax error in killHero() parms");
}

// The original's scans had to take three characters.
TEST_F(CEventListCommandTest, KillSfxTakesAHandleAndAFade) {
    expectValid("killSfx( bell ) ; killSfx(bell, 2.5 ) ; killSfx(bell, 1)");
    expectError("killSfx(b)", "Error parsing killSfx parms");
    expectError("killSfx()", "Error parsing killSfx parms");
    expectError("killSfx(bell, soon)", "Error parsing killSfx parms");
    expectError("killSfx(bell,1)", "Error parsing killSfx parms");
    expectError("killSfx(bell", "Can't find matching ) in killSfx command");
}

TEST_F(CEventListCommandTest, LightningTakesNothing) {
    expectValid("lightning( )");
    expectError("lightning(1)", "Error parsing lightning command");
}

// The original's scans had to take three characters, as killSfx's did.
TEST_F(CEventListCommandTest, PlaySfxTakesASoundAndAHandle) {
    expectValid("playSfx(bell.wav) ; playSfx( bell.wav , handle ) ");
    expectValid(std::format("playSfx(bell.wav, {})", std::string(19, 'h')));
    expectError(std::format("playSfx(bell.wav, {})", std::string(20, 'h')),
                std::format("handle name {} is too long, max 19 chars", std::string(20, 'h')));
    expectError("playSfx(b)", "Error parsing playSfx parms");
    expectError("playSfx()", "Error parsing playSfx parms");
    expectError("playSfx(bell.wav,)", "Error parsing playSfx parms");
    expectError("playSfx(bell.wav,h)", "Error parsing playSfx parms");
    expectError("playSfx(bell.wav", "Can't find matching ) in playSfx command");
}

TEST_F(CEventListCommandTest, TheAmbientCommandsTakeAPercentage) {
    givenLightsAndCamera();
    expectValid("setCameraAmbient( CAM1 , 50) ; setGroupAmbient(2, 100)");
    expectError("setCameraAmbient(cam9, 50)", "Camera \"cam9\" does not exist.");
    expectError("setCameraAmbient(cam1, 150)", "Ambient value 150 is out of range (1..100)");
    expectError("setGroupAmbient(2, -0.5)", "Ambient value -0.5 is out of range (1..100)");
    expectError("setCameraAmbient(cam1)", "Error parsing setCameraAmbient parms");
    expectError("setGroupAmbient(two, 5)", "Error parsing setGroupAmbient parms");
}

// Run, the percent is a fraction of the camera's ambient; a group takes it for each of its
// cameras, and another group's are left. Only checked, nothing changes.
TEST_F(CEventListCommandTest, RunTheAmbientCommandsSetTheCamerasAmbient) {
    givenSet({.cameras = "3\n" + cameraText("cam1") + cameraText("cam2") + cameraText("cam3"),
              .pvs = "0\n0\n0\n"});
    set_.getCameras()[1].setCameraGroup(2);
    set_.getCameras()[2].setCameraGroup(2);
    const float loaded = set_.getCameras()[1].getAmbientValue();
    expectValid("setCameraAmbient(cam2, 50); setGroupAmbient(2, 50)");
    EXPECT_EQ(set_.getCameras()[1].getAmbientValue(), loaded);
    events_.executeCommands("setCameraAmbient(cam1, 75)");
    EXPECT_EQ(set_.getCameras()[0].getAmbientValue(), 75.0F * 0.01F);
    events_.executeCommands("setGroupAmbient(2, 40)");
    EXPECT_EQ(set_.getCameras()[0].getAmbientValue(), 75.0F * 0.01F);
    EXPECT_EQ(set_.getCameras()[1].getAmbientValue(), 40.0F * 0.01F);
    EXPECT_EQ(set_.getCameras()[2].getAmbientValue(), 40.0F * 0.01F);
}

// The original's scan of "( counter" had to take five characters.
TEST_F(CEventListCommandTest, SetCounterTakesACounterAndAValue) {
    expectValid("setCounter(count) ; setCounter( count ,5 )");
    expectError("setCounter(abc)", "Error parsing setCounter arguments");
    expectError("setCounter()", "Error parsing setCounter arguments");
    expectError("setCounter(count, many)", "Error parsing setCounter value argument");
    expectError("setCounter(count", "Error parsing setCounter arguments");
}

TEST_F(CEventListCommandTest, SetLightFilterFrameTakesOneOfTheSpotlightsFilters) {
    givenLightsAndCamera();
    expectValid("setLightFilterFrame( Beam , 1 )");
    expectError("setLightFilterFrame(Beam, 2)", "Invalid filter frame, Beam has 2 filters");
    expectError("setLightFilterFrame(Beam, -1)", "Invalid filter frame, Beam has 2 filters");
    expectError("setLightFilterFrame(omni, 0)", "SpotLight omni doesn't exist.");
    expectError("setLightFilterFrame(Beam)", "Error parsing setLightFilterFrame parms");
}

TEST_F(CEventListCommandTest, SetLeverStateTakesALeverAndACondition) {
    expectValid("setLeverState( Lever1 , !flag )");
    expectError("setLeverState(Lever1, flag &)", "Unexpected end of string");
    expectError("setLeverState(Mob, flag)", wrongClass("Mob", "CTestCharacter", "CLever"));
    expectError("setLeverState(Lever1)", "Error parsing setLeverState command parms");
}

// The lever's condition, checked, leaves the commands after it only checked as well.
TEST_F(CEventListCommandTest, CommandsAfterASetLeverStateAreOnlyChecked) {
    expectValid("setLeverState(Lever1, flag); flagOn(after)");
    EXPECT_FALSE(events_.evaluateCondition("after"));
}

// The priest's model's skeleton has the state walk and the motion run, in any case.
TEST_F(CEventListCommandTest, TheModelCommandsNeedTheModelsStateOrMotion) {
    givenFile("data\\TEST.SKL",
              "// v\n3\n// counts\n6,1\n// bones\n\"root\",-1\n\"one\",0\n\"two\",1\n\"three\",2\n"
              "\"four\",3\n\"five\",0\n// angles\n1,0,0,0\n1,0,0,0\n1,0,0,0\n1,0,0,0\n1,0,0,0\n"
              "1,0,0,0\n// roots\n0,0,0\n// canceled\n0,0,0\n// motion list version\n2\n"
              "// states\n1\nwalk\n// motions\n1\n// m\n\"run\",30,0,0,1\n// exit\n1,0,0\n"
              "// cmd\n1,0,0\n// back\n0,0\n// transitions\n0\n// signals\n0\n// markers\n0\n"
              "// origins\n0,0,0\n0,0,0\n0,0,0\n0,0,0\n0,0,0\n0,0,0\n");
    givenFile("models\\priest.dfm", SDfmFile{}.text());
    for (const char *texture : {"SKIN.RAW", "FACE.RAW", "SKIN2.RAW", "FACE2.RAW"}) {
        givenFile(std::format("art\\{}", texture), std::string(std::size_t{32} * 32, '\x01'));
    }
    CDeformableModelManager models{dosio_, demon_renderer_};
    ON_CALL(models_, getDeformableModel)
        .WillByDefault([&models](std::string_view name) -> CDeformableModel & {
            return models.getDeformableModel(name);
        });
    auto priest = std::make_unique<CNPC>(actor_);
    priest->setActorName("Priest");
    priest->getModel().preCache();
    CNPC &placed = *priest;
    mission_.addActorToList(std::move(priest));
    expectValid("setModelState($, walk) ; slamModelToMotion($, run)");
    EXPECT_EQ(placed.getModel().getStateIndex(), -1);
    // Run, the priest's model moves to the state; "$", naming no one, moves nothing.
    events_.executeCommands("setModelState($, walk); setModelState(Priest, Walk)");
    EXPECT_EQ(placed.getModel().getStateIndex(), 0);
    expectValid("setModelState(Priest, WALK) ; slamModelToMotion( Priest , Run )");
    expectError("setModelState(Priest, run)", "Model priest.dfm does not have state run");
    expectError("slamModelToMotion(Priest, walk)", "Model priest.dfm does not have motion walk");
    expectError("setModelState(Nobody, walk)", "Actor \"Nobody\" does not exist.");
    expectError("setModelState(Mob)", "Error parsing setModelState command parms");
    expectError("slamModelToMotion(Mob)", "Error parsing slamModelToMotion command parms");
}

TEST_F(CEventListCommandTest, SetTimerTakesANameAndSeconds) {
    expectValid(std::format("setTimer( {} , 5)", std::string(31, 't')));
    expectError(std::format("setTimer({}, 5)", std::string(32, 't')),
                std::format("Timer name \"{}\" is too long, (max 31 chars)", std::string(32, 't')));
    expectError("setTimer(t1, -1)", "Invalid timer duration");
    expectError("setTimer(t1)", "Error parsing setTimer command parms");
}

TEST_F(CEventListCommandTest, SetWeatherTakesNoneRainOrSnow) {
    expectValid("setWeather( Rain ) ; setWeather(none) ; setWeather(SNOW)");
    expectError("setWeather(fog)", "Invalid weather type: fog");
    expectError("setWeather()", "Error parsing setWeather command parms");
}

TEST_F(CEventListCommandTest, ShakeScreenTakesFourNumbers) {
    expectValid("shakeScreen( 1, 2, 3, 4 )");
    expectError("shakeScreen(1, 2, 3)", "Error parsing shakeScreen command parms");
}

TEST_F(CEventListCommandTest, SwitchCameraTakesACameraAndSeconds) {
    givenLightsAndCamera();
    expectValid("switchCamera( cam1 ) ; switchCamera(cam1 ,2 )");
    expectError("switchCamera(cam9)", "Camera \"cam9\" doesn't exist");
    expectError("switchCamera()", "Syntax error in switchCamera() parms");
    expectError("switchCamera(cam1, soon)", "Syntax error in switchCamera() parms");
    expectError("switchCamera(cam1 junk", "Missing ')' in switchCamera() statement");
}

// The place is all of the second argument: three numbers, four or six, or an actor.
TEST_F(CEventListCommandTest, WarpToTakesAnActorAndAPlace) {
    expectValid("warpTo( Mob , 1,2,3 ) ; warpTo(Mob, 1,2,3,90) ; warpTo(Mob, 1,2,3,4,5,6) ; "
                "warpTo($, Gabriel)");
    expectError("warpTo(Mob, $)", "Error parsing warpTo command parms");
    expectError("warpTo(Mob, 1,2,3 4)", "Error parsing warpTo command parms");
    expectError("warpTo(Mob, Nobody)", "Actor \"Nobody\" does not exist.");
    expectError("warpTo(Nobody, 1,2,3)", "Actor \"Nobody\" does not exist.");
    expectError("warpTo(Mob)", "Error parsing warpTo command parms");
}

// A priest turned 0.1, 0.2, 0.3, and the actors each warp is heard of for.
class CEventListWarpTest : public CEventListCommandTest {
protected:
    CEventListWarpTest() {
        auto owned = std::make_unique<CNPC>(actor_);
        owned->setActorName("Priest");
        common::CVector3f start{};
        common::CVector3f turn{.x = 0.1F, .y = 0.2F, .z = 0.3F};
        owned->setPositionAndOrientation(&start, &turn);
        priest_ = owned.get();
        mission_.addActorToList(std::move(owned));
        events_.setWarpListener([this](const CDemonActor &warped) { heard_.push_back(&warped); });
    }

    void expectPriestAt(const common::CVector3f &position, const common::CVector3f &turn) const {
        EXPECT_TRUE(priest_->getLocation().position.equals(position));
        EXPECT_TRUE(priest_->getOrientation().equals(turn));
    }

    CNPC *priest_ = nullptr;
    std::vector<const CDemonActor *> heard_;
};

TEST_F(CEventListWarpTest, APositionAloneKeepsTheActorsTurn) {
    events_.executeCommands("warpTo(Priest, 1,2,3)");
    expectPriestAt({.x = 1, .y = 2, .z = 3}, {.x = 0.1F, .y = 0.2F, .z = 0.3F});
    EXPECT_THAT(heard_, ElementsAre(priest_));
}

TEST_F(CEventListWarpTest, AFourthNumberIsTheHeading) {
    events_.executeCommands("warpTo(Priest, 1,2,3,1.5)");
    expectPriestAt({.x = 1, .y = 2, .z = 3}, {.x = 0.1F, .y = 1.5F, .z = 0.3F});
}

// The turn is read x, z then y.
TEST_F(CEventListWarpTest, SixNumbersAreThePositionAndTheWholeTurn) {
    events_.executeCommands("warpTo(Priest, 1,2,3,0.4,0.5,0.6)");
    expectPriestAt({.x = 1, .y = 2, .z = 3}, {.x = 0.4F, .y = 0.6F, .z = 0.5F});
}

TEST_F(CEventListWarpTest, AnActorsPlaceAndTurnAreTakenForAnotherActor) {
    events_.executeCommands("warpTo(Priest, 1,2,3); warpTo(Lever1, Priest)");
    const CDemonActor &lever = common::required(mission_.findActorByName("Lever1"), "Lever1");
    EXPECT_TRUE(lever.getLocation().position.equals({.x = 1, .y = 2, .z = 3}));
    EXPECT_TRUE(lever.getOrientation().equals({.x = 0.1F, .y = 0.2F, .z = 0.3F}));
    EXPECT_THAT(heard_, ElementsAre(priest_, &lever));
}

// "$" names no one: nothing moves, and a place naming no one is wrong.
TEST_F(CEventListWarpTest, AnActorMissingForNowIsntWarped) {
    events_.executeCommands("warpTo($, 1,2,3); warpTo(Priest, $)");
    expectPriestAt({}, {.x = 0.1F, .y = 0.2F, .z = 0.3F});
    EXPECT_TRUE(heard_.empty());
}

TEST_F(CEventListWarpTest, WithoutAListenerAWarpIsHeardOfByNoOne) {
    events_.setWarpListener({});
    events_.executeCommands("warpTo(Priest, 1,2,3)");
    expectPriestAt({.x = 1, .y = 2, .z = 3}, {.x = 0.1F, .y = 0.2F, .z = 0.3F});
    EXPECT_TRUE(heard_.empty());
}

} // namespace
} // namespace nocturne::core
