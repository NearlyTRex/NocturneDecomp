#include "common/error/fatalerror.h"
#include "common/math/quaternion4f.h"
#include "common/math/vector3f.h"
#include "common/random/watcomrandom.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/demonactor.h"
#include "core/actor/savetext.h"
#include "core/box/box.h"
#include "core/cloth/clothlist.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/event/rulelist.h"
#include "core/game/game.h"
#include "core/location.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "tests/mocks/core/fakeactormission.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/gameparts.h"
#include "tests/mocks/core/mockactorlookup.h"
#include "tests/mocks/core/mockactorsounds.h"
#include "tests/mocks/core/mockdeformablemodels.h"
#include "tests/mocks/core/mockeventconditions.h"
#include "tests/mocks/core/mockfireeffects.h"
#include "tests/mocks/core/mockgoreeffects.h"
#include "tests/mocks/core/mockkeyframedmodels.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/sound/mocksfxplayer.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <format>
#include <functional>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::ElementsAre;
using ::testing::Ref;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

// An actor Door whose fields are read from the text each test gives.
class CActorArchiveTest : public ::testing::Test {
protected:
    CActorArchiveTest() {
        actor_.setActorName("Door");
    }

    // Reads with a fresh archive over the text, then gives what is left of it.
    std::string read(std::string_view text, const std::function<void(CActorArchive &)> &fields) {
        common::CTextScanner scanner(text);
        CActorArchive archive(scanner, actor_, owners_);
        fields(archive);
        return std::string(scanner.readLine());
    }

    // Writes with a fresh archive into a save a level in, then gives what was written.
    std::string write(const std::function<void(CActorArchive &)> &fields) {
        CSaveText save;
        save.indent(1);
        CActorArchive archive(save, actor_, owners_);
        fields(archive);
        return save.getText();
    }

    void expectFatal(std::string_view text, const std::function<void(CActorArchive &)> &fields,
                     std::string_view description, std::string_view type) {
        EXPECT_THAT([&] { read(text, fields); },
                    ThrowsMessage<common::CFatalError>(StrEq(std::format(
                        "Error loading actor property.\nActor name: Door\nActor type: CTestLeaf\n"
                        "Property description: {}\nProperty type: {}\n",
                        description, type))))
            << text;
    }

    ::testing::NiceMock<engine::MockGameClock> clock_;
    CGameParts game_parts_{clock_};
    CGame &game_ = game_parts_.getGame();
    common::CWatcomRandom crt_;
    ::testing::NiceMock<MockDeformableModels> models_;
    ::testing::NiceMock<MockKeyFramedModels> keyframed_models_;
    ::testing::NiceMock<MockEventConditions> actor_events_;
    CFakeActorSet actor_set_;
    CFakeActorMission actor_mission_;
    ::testing::NiceMock<sound::MockSfxPlayer> actor_sfx_;
    ::testing::NiceMock<MockActorSounds> actor_sounds_;
    ::testing::NiceMock<MockFireEffects> fire_effects_;
    ::testing::NiceMock<MockGoreEffects> gore_effects_;
    CActor classes_{game_,         crt_,          models_,        keyframed_models_,
                    actor_events_, actor_set_,    actor_mission_, actor_sfx_,
                    actor_sounds_, fire_effects_, gore_effects_,  game_parts_.getConsole()};
    ::testing::StrictMock<MockActorLookup> actors_;
    const SActorArchiveOwners owners_{
        .actor_classes = classes_, .actors = actors_, .crt_random = crt_};
    CTestActor actor_{kTestLeafType};
};

// Each value is followed by its description, which the read passes over to the next line.
TEST_F(CActorArchiveTest, ALocationIsTheAreaThenThePoint) {
    CLocation location;
    EXPECT_EQ(read("3,1.5,-2,4    // location\nnext",
                   [&](CActorArchive &archive) { archive.archiveLocation(location, "location"); }),
              "next");
    EXPECT_EQ(location.area_id, 3);
    EXPECT_EQ(location.position.x, 1.5F);
    EXPECT_EQ(location.position.y, -2.0F);
    EXPECT_EQ(location.position.z, 4.0F);
}

// Pitch, heading and bank, which the vector holds as x, z and y.
TEST_F(CActorArchiveTest, AnOrientationIsPitchHeadingAndBank) {
    common::CVector3f orientation;
    read("1,2,3\n", [&](CActorArchive &archive) { archive.archiveOrientation(orientation, "o"); });
    EXPECT_EQ(orientation.x, 1.0F);
    EXPECT_EQ(orientation.y, 3.0F);
    EXPECT_EQ(orientation.z, 2.0F);
}

TEST_F(CActorArchiveTest, AVectorIsXYAndZ) {
    common::CVector3f vector;
    read("1,2,3\n", [&](CActorArchive &archive) { archive.archiveVector(vector, "v"); });
    EXPECT_EQ(vector.x, 1.0F);
    EXPECT_EQ(vector.y, 2.0F);
    EXPECT_EQ(vector.z, 3.0F);
}

TEST_F(CActorArchiveTest, NumbersAreReadOneToALine) {
    float value = 0.0F;
    int count = 0;
    EXPECT_EQ(read(" 0.25 // f\n -7\nnext",
                   [&](CActorArchive &archive) {
                       archive.archiveFloat(value, "f");
                       archive.archiveInteger(count, "i");
                   }),
              "next");
    EXPECT_EQ(value, 0.25F);
    EXPECT_EQ(count, -7);
}

// The opening quote may come after any whitespace, lines included, and the quotes may hold
// nothing.
TEST_F(CActorArchiveTest, AStringIsQuoted) {
    std::string text = "old";
    read(" \n \"open door 2\" // e\n",
         [&](CActorArchive &archive) { archive.archiveString(text, "e"); });
    EXPECT_EQ(text, "open door 2");
    read("\"\"\n", [&](CActorArchive &archive) { archive.archiveString(text, "e"); });
    EXPECT_EQ(text, "");
}

TEST_F(CActorArchiveTest, AValueThatCantBeReadIsFatal) {
    CLocation location;
    common::CVector3f vector;
    float value = 0.0F;
    int count = 0;
    expectFatal(
        "1,2,3\n", [&](CActorArchive &archive) { archive.archiveLocation(location, "location"); },
        "location", "4D location");
    expectFatal(
        "1,2\n", [&](CActorArchive &archive) { archive.archiveOrientation(vector, "orient"); },
        "orient", "Euler PBH orientation");
    expectFatal(
        "1 2 3\n", [&](CActorArchive &archive) { archive.archiveVector(vector, "size"); }, "size",
        "3D vector");
    expectFatal(
        "x\n", [&](CActorArchive &archive) { archive.archiveFloat(value, "speed"); }, "speed",
        "Floating point value");
    expectFatal(
        "x\n", [&](CActorArchive &archive) { archive.archiveInteger(count, "count"); }, "count",
        "Integer value");
}

TEST_F(CActorArchiveTest, AStringWithoutBothQuotesIsFatal) {
    std::string text;
    const auto read_string = [&](CActorArchive &archive) { archive.archiveString(text, "name"); };
    for (const std::string_view broken : {"name\"\n", "\"", "\"name\n"}) {
        expectFatal(broken, read_string, "name", "String");
    }
}

// The original reached the end of the file looking for the line's end.
TEST_F(CActorArchiveTest, AValueWithoutItsLineEndIsFatal) {
    int count = 0;
    expectFatal(
        "5 // count", [&](CActorArchive &archive) { archive.archiveInteger(count, "count"); },
        "count", "Integer value");
}

TEST_F(CActorArchiveTest, AFieldWithNoDescriptionIsUnknown) {
    int count = 0;
    expectFatal(
        "x\n", [&](CActorArchive &archive) { archive.archiveInteger(count, ""); }, "(unknown)",
        "Integer value");
}

// The text after the description names it for whoever translates the game.
TEST_F(CActorArchiveTest, ALocalizedStringIsMarkedSo) {
    std::string text;
    read("\"Mob boss\"\n",
         [&](CActorArchive &archive) { archive.archiveLocalizedString(text, "descriptiveName"); });
    EXPECT_EQ(text, "Mob boss");
    expectFatal(
        "x\n", [&](CActorArchive &archive) { archive.archiveLocalizedString(text, "name"); },
        "name !LOCALIZE!", "String");
}

// The mission finds the actor, reading its reference for the actor being read.
TEST_F(CActorArchiveTest, AnActorIsFoundByTheMission) {
    CTestActor carried(kTestOtherType);
    CDemonActor *actor = nullptr;
    EXPECT_CALL(actors_, loadActor(_, Ref(actor_), StrEq("carry actor")))
        .WillOnce([&](common::CTextScanner &scanner, const CDemonActor &, std::string_view) {
            scanner.skipLine();
            return &carried;
        });
    EXPECT_EQ(read("\"Crate\"\nnext",
                   [&](CActorArchive &archive) { archive.archiveActor(actor, "carry actor"); }),
              "next");
    EXPECT_EQ(actor, &carried);
}

TEST_F(CActorArchiveTest, AMarkerInAnActorsPlaceIsReadWithoutTheMission) {
    CTestActor carried(kTestOtherType);
    CDemonActor *actor = &carried;
    bool marked = false;
    EXPECT_CALL(actors_, loadActor).Times(0);
    EXPECT_EQ(read("\n ffffffff\t\t// victim\nnext",
                   [&](CActorArchive &archive) {
                       archive.archiveActorOrMarker(actor, marked, "victim");
                   }),
              "next");
    EXPECT_EQ(actor, nullptr);
    EXPECT_TRUE(marked);
}

// So is a marker without the end of its line, for the mission to be fatal over.
TEST_F(CActorArchiveTest, AnActorWhereAMarkerMayBeIsReadByTheMission) {
    CTestActor carried(kTestOtherType);
    for (const std::string_view text : {"\"Crate\"\n", "ffffffff"}) {
        CDemonActor *actor = nullptr;
        bool marked = true;
        EXPECT_CALL(actors_, loadActor(_, Ref(actor_), StrEq("victim")))
            .WillOnce(
                [&](const common::CTextScanner &scanner, const CDemonActor &, std::string_view) {
                    EXPECT_EQ(scanner.getPosition(), 0U);
                    return &carried;
                });
        read(text, [&](CActorArchive &archive) {
            archive.archiveActorOrMarker(actor, marked, "victim");
        });
        EXPECT_EQ(actor, &carried);
        EXPECT_FALSE(marked);
    }
}

// A line opening the list, the count, a name to a line, and a line closing it.
TEST_F(CActorArchiveTest, AClothListIsItsFileNames) {
    CClothList cloth_list{game_parts_.getDosIo(), keyframed_models_};
    EXPECT_EQ(read("\t{ // clothList\n\t\t2 // clothCount\n\t\t\"coat.cls\"\n\t\t\"skirt.cls\"\n"
                   "\t}\nnext",
                   [&](CActorArchive &archive) { archive.archiveClothList(cloth_list, "c"); }),
              "next");
    EXPECT_THAT(cloth_list.getFilenames(), ElementsAre("coat.cls", "skirt.cls"));
    read("{\n0\n}\n", [&](CActorArchive &archive) { archive.archiveClothList(cloth_list, "c"); });
    EXPECT_TRUE(cloth_list.getFilenames().empty());
}

TEST_F(CActorArchiveTest, AClothListThatCantBeReadIsFatal) {
    CClothList cloth_list{game_parts_.getDosIo(), keyframed_models_};
    const auto read_list = [&](CActorArchive &archive) {
        archive.archiveClothList(cloth_list, "clothList");
    };
    expectFatal("{", read_list, "clothList", "Cloth list opening brace");
    expectFatal("{\nnone\n", read_list, "clothList", "cloth count");
    expectFatal("{\n1", read_list, "clothList", "clothCount");
    expectFatal("{\n1\ncoat.cls\n}\n", read_list, "clothList", "cloth filename entry");
    expectFatal("{\n1\n\"coat.cls\"\n}", read_list, "clothList", "Cloth list closing brace");
}

TEST_F(CActorArchiveTest, AQuaternionIsWThenXYAndZ) {
    common::CQuaternion4f quaternion;
    EXPECT_EQ(read("1,0.5,-2,3    // origOrient\nnext",
                   [&](CActorArchive &archive) { archive.archiveQuaternion(quaternion, "q"); }),
              "next");
    EXPECT_EQ(quaternion, (common::CQuaternion4f{.w = 1.0F, .x = 0.5F, .y = -2.0F, .z = 3.0F}));
    const auto read_quaternion = [&](CActorArchive &archive) {
        archive.archiveQuaternion(quaternion, "q");
    };
    expectFatal("1,2,3\n", read_quaternion, "q", "Quaternion");
}

TEST_F(CActorArchiveTest, ABoxIsBetweenItsBraces) {
    CBox box;
    EXPECT_EQ(read("\t{ // simBox\n\t\tboxVersion\n\t\t1\n\t\tboxStateInfo\n\t\t1,2,3\n\t\t0,0,0\n"
                   "\t\t4,5,6\n\t\t7\n\t\t0,0,0\n\t\t0,0,0\n\t\t1\n\t}\nnext",
                   [&](CActorArchive &archive) { archive.archiveBox(box, "simBox"); }),
              "next");
    EXPECT_EQ(box.getPosition().y, 2.0F);
    EXPECT_EQ(box.getExtents().z, 6.0F);
    EXPECT_EQ(box.getValidity(), 1);
}

TEST_F(CActorArchiveTest, ABoxWithoutItsBracesIsFatal) {
    CBox box;
    const auto read_box = [&](CActorArchive &archive) { archive.archiveBox(box, "simBox"); };
    expectFatal("{", read_box, "simBox", "sim box state info opening brace");
    expectFatal("{\nv\n1\ns\n0,0,0\n0,0,0\n0,0,0\n0\n0,0,0\n0,0,0\n1\n}", read_box, "simBox",
                "sim box state info closing brace");
}

TEST_F(CActorArchiveTest, RulesAreEachConditionAndItsEvent) {
    CRuleList rules;
    EXPECT_EQ(read("\t{ // openRules\n\t\t2 // ruleCount\n\t\t\"true\" => \"Open\"\n"
                   "\t\t\"@flag\" => \"Shut it\"\n\t}\nnext",
                   [&](CActorArchive &archive) { archive.archiveRules(rules, "openRules"); }),
              "next");
    EXPECT_THAT(rules.getRules(), ElementsAre(SRule{.condition = "true", .event = "Open"},
                                              SRule{.condition = "@flag", .event = "Shut it"}));
    read("{\n0 // ruleCount\n}\n",
         [&](CActorArchive &archive) { archive.archiveRules(rules, "openRules"); });
    EXPECT_TRUE(rules.getRules().empty());
}

TEST_F(CActorArchiveTest, RulesThatCantBeReadAreFatal) {
    CRuleList rules;
    const auto read_rules = [&](CActorArchive &archive) { archive.archiveRules(rules, "rules"); };
    expectFatal("{", read_rules, "rules", "Rule list opening brace");
    expectFatal("{\nnone\n", read_rules, "rules", "rule count");
    expectFatal("{\n1", read_rules, "rules", "ruleCount");
    expectFatal("{\n1\n\"true\" \"Open\"\n}\n", read_rules, "rules", "rule");
    expectFatal("{\n1\n\"\" => \"Open\"\n}\n", read_rules, "rules", "rule");
    expectFatal("{\n1\n\"true\" => \"Open\"\n}", read_rules, "rules", "Rule list closing brace");
}

TEST_F(CActorArchiveTest, ADeformableModelIsItsFileNameWithEveryPartShown) {
    CDeformableModelInstance model(models_);
    model.setPartVisibility(0, EPartVisibility::kHidden);
    EXPECT_EQ(read("\t\"ZOMBIE2.DFM\"    // modelName\nnext",
                   [&](CActorArchive &archive) {
                       archive.archiveDeformableModelInstance(model, "modelName");
                   }),
              "next");
    EXPECT_EQ(model.getModelName(), "ZOMBIE2.DFM");
    EXPECT_EQ(model.getPartVisibility(0), EPartVisibility::kShown);
}

TEST_F(CActorArchiveTest, AMotionStateIsTheMotionAndFrame) {
    CDeformableModelInstance model(models_);
    EXPECT_EQ(read("\t{ // motion state\n\t\t12,3.5\n\t}\nnext",
                   [&](CActorArchive &archive) { archive.archiveMotionState(model, "m"); }),
              "next");
    EXPECT_EQ(model.getCurrentMotionIndex(), 12);
    EXPECT_EQ(model.getCurrentFrameNumber(), 3.5F);
    EXPECT_EQ(model.getCurrentMotionName(), "");
}

// A motion named instead of numbered has no index until it is looked up.
TEST_F(CActorArchiveTest, AMotionStateCanNameTheMotion) {
    CDeformableModelInstance model(models_);
    read("{\n\"run fast\" , 7\n}\n",
         [&](CActorArchive &archive) { archive.archiveMotionState(model, "m"); });
    EXPECT_EQ(model.getCurrentMotionIndex(), -1);
    EXPECT_EQ(model.getCurrentMotionName(), "run fast");
    EXPECT_EQ(model.getCurrentFrameNumber(), 7.0F);
}

TEST_F(CActorArchiveTest, AMotionStateThatCantBeReadIsFatal) {
    CDeformableModelInstance model(models_);
    const auto read_motion = [&](CActorArchive &archive) {
        archive.archiveMotionState(model, "motion state");
    };
    expectFatal("{", read_motion, "motion state", "motion state info opening brace");
    expectFatal("{\n1,2\n}", read_motion, "motion state", "motion state info closing brace");
    for (const std::string_view broken : {"{\n5,x\n}\n", "{\n\"walk\"\n}\n"}) {
        EXPECT_THAT([&] { read(broken, read_motion); },
                    ThrowsMessage<common::CFatalError>(
                        StrEq("CMotionController::load - error parsing file")))
            << broken;
    }
}

// Every part is shown in its first texture set until the file says otherwise, and any number but
// 0 shows a part.
TEST_F(CActorArchiveTest, APartStatusIsEachPartsVisibilityThenTextureSet) {
    CDeformableModelInstance model(models_);
    model.setPartVisibility(2, EPartVisibility::kHidden);
    model.setPartTextureSet(2, 9);
    EXPECT_EQ(read("\t{ // partStatus\n\t\t2\n\t\t0 3 \n\t\t5 6 \n\t}\nnext",
                   [&](CActorArchive &archive) { archive.archivePartStatus(model, "p"); }),
              "next");
    EXPECT_EQ(model.getPartVisibility(0), EPartVisibility::kHidden);
    EXPECT_EQ(model.getPartVisibility(1), EPartVisibility::kShown);
    EXPECT_EQ(model.getPartVisibility(2), EPartVisibility::kShown);
    EXPECT_EQ(model.getPartTextureSet(0), 5);
    EXPECT_EQ(model.getPartTextureSet(1), 6);
    EXPECT_EQ(model.getPartTextureSet(2), CDeformableModelInstance::kFirstTextureSet);
}

// The original read on with whatever its stack held for a count it couldn't read.
TEST_F(CActorArchiveTest, APartCountThatCantBeReadIsNone) {
    CDeformableModelInstance model(models_);
    model.setPartVisibility(0, EPartVisibility::kHidden);
    EXPECT_EQ(
        read("{\n}\nnext", [&](CActorArchive &archive) { archive.archivePartStatus(model, "p"); }),
        "next");
    EXPECT_EQ(model.getPartVisibility(0), EPartVisibility::kShown);
}

TEST_F(CActorArchiveTest, APartStatusThatCantBeReadIsFatal) {
    CDeformableModelInstance model(models_);
    const auto read_parts = [&](CActorArchive &archive) {
        archive.archivePartStatus(model, "partStatus");
    };
    expectFatal("{", read_parts, "partStatus", "part status opening brace");
    expectFatal("{\n2\n1\n}\n", read_parts, "description", "part status entry");
    expectFatal("{\n1\n1\n}\n", read_parts, "description", "part texture entry");
    expectFatal("{\n1\n1\n0\n}", read_parts, "partStatus", "part status info closing brace");
    EXPECT_THAT([&] { read("{\n31\n", read_parts); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("CActorArchive::archivePartStatus - Door has 31 parts")));
}

TEST_F(CActorArchiveTest, ItGivesTheVersionTheFileSavedAClassIn) {
    classes_.setSavedVersion(kTestBaseType, 4);
    read("", [&](CActorArchive &archive) {
        EXPECT_EQ(archive.getSavedVersion(kTestBaseType), 4);
        EXPECT_EQ(archive.getSavedVersion(kTestLeafType), 1);
    });
}

// Written, each value is at the save's level, as %g, ending its line: retail's and BW's saves
// leave the descriptions out.
TEST_F(CActorArchiveTest, AWrittenValueEndsItsLine) {
    CLocation location{.position = {.x = 1.5F, .y = -2.0F, .z = 0.1F}, .area_id = 3};
    common::CVector3f orientation{.x = 1.0F, .y = 3.0F, .z = 2.0F};
    common::CVector3f vector{.x = 123456789.0F, .y = 0.0F, .z = 1e-7F};
    common::CQuaternion4f quaternion{.w = 1.0F, .x = 0.5F, .y = -2.0F, .z = 3.0F};
    float value = 0.25F;
    int count = -7;
    bool flag = true;
    EXPECT_EQ(write([&](CActorArchive &archive) {
                  archive.archiveLocation(location, "location");
                  archive.archiveOrientation(orientation, "orient");
                  archive.archiveVector(vector, "v");
                  archive.archiveQuaternion(quaternion, "q");
                  archive.archiveFloat(value, "f");
                  archive.archiveInteger(count, "i");
                  archive.archiveFlag(flag, "flag");
              }),
              "\t3,1.5,-2,0.1\n\t1,2,3\n\t1.23457e+08,0,1e-07\n\t1,0.5,-2,3\n\t0.25\n\t-7\n"
              "\t1\n");
}

// A localized string's marker is part of its description, which goes with the rest.
TEST_F(CActorArchiveTest, AWrittenStringIsQuoted) {
    std::string name = "Mob boss";
    std::string empty;
    EXPECT_EQ(write([&](CActorArchive &archive) {
                  archive.archiveString(name, "");
                  archive.archiveLocalizedString(empty, "descriptiveName");
              }),
              "\t\"Mob boss\"\n\t\"\"\n");
}

// An actor is written by name, or as "(none)", its description two tabs on.
TEST_F(CActorArchiveTest, AWrittenActorIsItsNameOrNone) {
    CTestActor carried(kTestOtherType);
    carried.setActorName("Crate");
    CDemonActor *actor = &carried;
    CDemonActor *none = nullptr;
    EXPECT_EQ(write([&](CActorArchive &archive) {
                  archive.archiveActor(actor, "carry actor");
                  archive.archiveActor(none, "");
              }),
              "\t\"Crate\"\t\t// carry actor\n\t\"(none)\"\n");
}

TEST_F(CActorArchiveTest, AWrittenMarkerIsInItsActorsPlace) {
    CDemonActor *none = nullptr;
    bool marked = true;
    bool unmarked = false;
    EXPECT_EQ(write([&](CActorArchive &archive) {
                  archive.archiveActorOrMarker(none, marked, "victim");
                  archive.archiveActorOrMarker(none, unmarked, "victim");
              }),
              "\tffffffff\t\t// victim\n\t\"(none)\"\t\t// victim\n");
}

// The lists are blocks, their entries a level further in.
TEST_F(CActorArchiveTest, WrittenListsAreBlocks) {
    CClothList cloth_list{game_parts_.getDosIo(), keyframed_models_};
    cloth_list.setFilenames({"coat.cls", "skirt.cls"});
    CRuleList rules;
    rules.setRules({{.condition = "true", .event = "Open"}});
    EXPECT_EQ(write([&](CActorArchive &archive) {
                  archive.archiveClothList(cloth_list, "clothList");
                  archive.archiveRules(rules, "openRules");
              }),
              "\t{ // clothList\n\t\t2 // clothCount\n\t\t\"coat.cls\"\n\t\t\"skirt.cls\"\n\t}\n"
              "\t{ // openRules\n\t\t1 // ruleCount\n\t\t\"true\" => \"Open\"\n\t}\n");
}

// A box writes its state as %f, its volume the one it was set up with.
TEST_F(CActorArchiveTest, AWrittenBoxIsItsStateInABlock) {
    CBox box;
    read("{\nv\n1\ns\n1,2,3\n0.5,0,0\n4,5,6\n7\n0,0,0\n0,0,0\n1\n}\n",
         [&](CActorArchive &archive) { archive.archiveBox(box, "simBox"); });
    EXPECT_EQ(write([&](CActorArchive &archive) { archive.archiveBox(box, "simBox"); }),
              "\t{ // simBox\n\t\tboxVersion\n\t\t1\n\t\tboxStateInfo\n"
              "\t\t1.000000,2.000000,3.000000\n\t\t0.500000,0.000000,0.000000\n"
              "\t\t4.000000,5.000000,6.000000\n\t\t7.000000\n\t\t0.000000,0.000000,0.000000\n"
              "\t\t0.000000,0.000000,0.000000\n\t\t1\n\t}\n");
}

// A model is its file name; a deformable one's motion is named, and its parts are all written.
TEST_F(CActorArchiveTest, WrittenModelsAreTheirNamesMotionsAndParts) {
    CKeyFramedModelInstance keyframed(keyframed_models_);
    CDeformableModelInstance model(models_);
    read("\"ZOMBIE2.DFM\"\n{\n\"run fast\" , 7.5\n}\n", [&](CActorArchive &archive) {
        archive.archiveDeformableModelInstance(model, "modelName");
        archive.archiveMotionState(model, "motion state");
    });
    model.setPartVisibility(1, EPartVisibility::kHidden);
    model.setPartTextureSet(0, 2);
    std::string parts = "\t\t1 0 ";
    std::string sets = "\t\t2 ";
    for (std::size_t part = 2; part < CDeformableModelInstance::kMaxParts; ++part) {
        parts += "1 ";
    }
    for (std::size_t part = 1; part < CDeformableModelInstance::kMaxParts; ++part) {
        sets += std::format("{} ", CDeformableModelInstance::kFirstTextureSet);
    }
    EXPECT_EQ(write([&](CActorArchive &archive) {
                  archive.archiveKeyframedModelInstance(keyframed, "modelName");
                  archive.archiveDeformableModelInstance(model, "modelName");
                  archive.archiveMotionState(model, "motion state");
                  archive.archivePartStatus(model, "partStatus");
              }),
              std::format("\t\"\"\n\t\"ZOMBIE2.DFM\"\n"
                          "\t{{ // motion state\n\t\t\"run fast\",7.5 // current motion name, "
                          "curFrameNumber\n\t}}\n\t{{ // partStatus\n\t\t30\n{}\n{}\n\t}}\n",
                          parts, sets));
}

// Its saved state goes from the save back through the reader as it was.
TEST_F(CActorArchiveTest, AWrittenFieldReadsBackAsItWas) {
    CLocation location{.position = {.x = 1.5F, .y = -2.0F, .z = 0.125F}, .area_id = 3};
    std::string name = "a b";
    const std::string text = write([&](CActorArchive &archive) {
        archive.archiveLocation(location, "location");
        archive.archiveString(name, "");
    });
    CLocation read_location;
    std::string read_name;
    read(text, [&](CActorArchive &archive) {
        archive.archiveLocation(read_location, "location");
        archive.archiveString(read_name, "");
    });
    EXPECT_EQ(read_location.area_id, 3);
    EXPECT_EQ(read_location.position.z, 0.125F);
    EXPECT_EQ(read_name, "a b");
}

// Written, each class's fields are its latest version.
TEST_F(CActorArchiveTest, WrittenEveryClassIsItsLatestVersion) {
    classes_.setSavedVersion(kTestBaseType, 4);
    static_cast<void>(write([&](CActorArchive &archive) {
        EXPECT_TRUE(archive.isWriting());
        EXPECT_EQ(archive.getSavedVersion(kTestBaseType), kTestBaseType.latest_version);
    }));
}

// An actor whose own fields are CDemonActor's.
class CDemonActorArchiveTest : public CActorArchiveTest {
protected:
    CDemonActorArchiveTest() {
        actor_.onArchive([this](CActorArchive &archive) { actor_.CDemonActor::archive(archive); });
    }

    void readAs(int saved_version, std::string_view fields) {
        classes_.setSavedVersion(CDemonActor::kType, saved_version);
        const std::string text =
            std::format("{{ CTestLeaf \"Door\"\n{}}} CTestLeaf \"Door\"\n", fields);
        common::CTextScanner scanner(text);
        actor_.load(scanner, owners_);
    }
};

TEST_F(CDemonActorArchiveTest, AnActorIsWhereItIsAndHowItCameToBe) {
    readAs(7, "2,1,2,3 // location\n0.5,0.25,0.125 // orient\n1 // wasCreated\n"
              "0.75 // createProb\n\"boom\" // createEvent\n");
    EXPECT_EQ(actor_.getLocation().area_id, 2);
    EXPECT_EQ(actor_.getLocation().position.z, 3.0F);
    EXPECT_EQ(actor_.getOrientation().y, 0.125F);
    EXPECT_EQ(actor_.getLifecycleState(), EActorLifecycleState::kCreated);
    EXPECT_EQ(actor_.getCreateProbability(), 0.75F);
    EXPECT_EQ(actor_.getCreateEvent(), "boom");
}

// Version 6 still held a field of view, before the creation fields.
TEST_F(CDemonActorArchiveTest, AVersionSixActorHasAFieldOfViewToPassOver) {
    readAs(6, "2,1,2,3\n0,0,0\n90 // fov\n2\n0.5\n\"none\"\n");
    EXPECT_EQ(actor_.getLifecycleState(), EActorLifecycleState::kDestroyed);
    EXPECT_EQ(actor_.getCreateProbability(), 0.5F);
}

TEST_F(CDemonActorArchiveTest, AnOlderActorKeepsTheCreationDefaults) {
    readAs(5, "2,1,2,3\n0,0,0\n90\n");
    EXPECT_EQ(actor_.getLocation().area_id, 2);
    EXPECT_EQ(actor_.getLifecycleState(), EActorLifecycleState::kNotCreated);
    EXPECT_EQ(actor_.getCreateProbability(), 1.0F);
    EXPECT_EQ(actor_.getCreateEvent(), "none");
}

// Saved, its tags name its class and itself around its fields, which are a level in.
TEST_F(CDemonActorArchiveTest, ASavedActorIsItsFieldsBetweenItsTags) {
    readAs(7, "2,1,2,3\n0.5,0.25,0.125\n1\n0.75\n\"boom\"\n");
    CSaveText save;
    actor_.save(save, owners_);
    EXPECT_EQ(save.getText(),
              "{ CTestLeaf \"Door\"\n\t2,1,2,3\n\t0.5,0.25,0.125\n\t1\n\t0.75\n\t\"boom\"\n"
              "} CTestLeaf \"Door\"\n");
}

TEST_F(CDemonActorArchiveTest, AnActorWithNoNameCantBeSaved) {
    actor_.setActorName("");
    CSaveText save;
    EXPECT_THAT([&] { actor_.save(save, owners_); },
                ThrowsMessage<common::CFatalError>(StrEq(
                    "CDemonActor::save - tried to save actor of class CTestLeaf with no name")));
}

// A save is never indented less than not at all.
TEST(CSaveText, ItsLinesAreIndentedATabALevel) {
    CSaveText save;
    save.indent(2);
    EXPECT_EQ(save.getPrefix(), "\t\t");
    save.indent(-3);
    EXPECT_EQ(save.getPrefix(), "");
    save.write("a");
    save.write("b");
    EXPECT_EQ(save.getText(), "ab");
}

} // namespace
} // namespace nocturne::core
