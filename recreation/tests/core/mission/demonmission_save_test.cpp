#include "common/error/fatalerror.h"
#include "common/text/textscanner.h"
#include "core/actor/actorarchive.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/actor/savetext.h"
#include "core/charactr/deathstate.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/enemy/enemy.h"
#include "core/gore/gore.h"
#include "core/hero/hero.h"
#include "core/inv/inventory.h"
#include "core/mission/demonmission.h"
#include "tests/mocks/core/missionfixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testhero.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <format>
#include <memory>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

using ::testing::EndsWith;
using ::testing::HasSubstr;
using ::testing::StartsWith;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

std::unique_ptr<CDemonActor> makeDoor(CActor &classes);

const CDemonActorType kDoorType = makeActorType("CTestDoor", &kTestBaseType, &makeDoor, 2);

std::unique_ptr<CDemonActor> makeDoor(CActor & /*classes*/) {
    return std::make_unique<CTestActor>(kDoorType);
}

// Missions of doors with empty bodies, read and written with the game's classes and the door's.
class CDemonMissionSaveTest : public CMissionFixture {
protected:
    CDemonMissionSaveTest() {
        actor_.registerActorClass(kDoorType);
        ON_CALL(keyframed_models_, loadModel(::testing::_))
            .WillByDefault(::testing::ReturnRef(item_model_));
    }

    void read(const std::string &text) {
        common::CTextScanner scanner(text);
        mission_.readMissionFile(scanner, true);
    }

    [[nodiscard]] std::string write() {
        CSaveText save;
        mission_.writeFile(save);
        return save.getText();
    }

    // The heading and the classes' lines a mission named Test of one set starts with.
    [[nodiscard]] std::string heading() const {
        std::string text =
            "// mission version, actor version\n7,4\n// Root name of mission\nTest\n// setList\n1\n"
            "SET1\n";
        const auto classes = actor_.getActorClasses();
        text += std::format("// actorTypeList\n{}\n", classes.size());
        for (const CDemonActorType *type : classes) {
            text += std::format("{} {}\n", type->class_name, type->latest_version);
        }
        return text;
    }

    CKeyFramedModel item_model_{dosio_};
};

// A door's tags with nothing between.
std::string doorBody(std::string_view name) {
    return std::format("{{ CTestDoor \"{}\"\n}} CTestDoor \"{}\"\n", name, name);
}

std::string doorMission() {
    return std::format("; mission\n7,4\n; name\nTest\n; sets\n1\nSET1\n; types\n0\n; actors\n2\n"
                       "; carried\n0\n; list\nCTestDoor \"Door 1\"\nCTestDoor \"Door 2\"\n"
                       "; bodies\n{}{}",
                       doorBody("Door 1"), doorBody("Door 2"));
}

// Its name, sets and classes, the actors listed then each saved, and the gore; written again, a
// mission read from it is the same.
TEST_F(CDemonMissionSaveTest, AWrittenMissionReadsBackAsItWas) {
    read(doorMission());
    const std::string written = write();
    EXPECT_EQ(written,
              std::format("{}// actor count\n2\n// inventory actor count\n0\n"
                          "// actor name list\nCTestDoor \"Door 1\"\nCTestDoor \"Door 2\"\n"
                          "// actor data list\n{}{}--- Gore ---\n0\n0\n",
                          heading(), doorBody("Door 1"), doorBody("Door 2")));
    EXPECT_EQ(mission_.getMissionVersionNum(), 7);
    read(written);
    EXPECT_EQ(write(), written);
}

TEST_F(CDemonMissionSaveTest, TheBloodThereIsReadsBackAsItWas) {
    showACamera();
    read(doorMission());
    gore_.createBloodPool({}, EBloodType::kIchor);
    gore_.createGroundBloodSplat({}, EBloodType::kRed);
    const std::string written = write();
    EXPECT_THAT(written, HasSubstr("--- Gore ---\n1\n"));
    read(written);
    EXPECT_EQ(gore_.getPools().size(), 1U);
    EXPECT_EQ(gore_.getSplats().size(), 1U);
    EXPECT_EQ(write(), written);
}

// A hero's carried items are counted and listed after the actors, and saved in its inventory.
TEST_F(CDemonMissionSaveTest, AHerosCarriedItemsAreListedAfterTheActors) {
    read(doorMission());
    auto hero = std::make_unique<CTestHero>(actor_);
    hero->setActorName("Gabriel");
    common::CTextScanner motion("\"walk\",0\n");
    hero->getModel().load(motion);
    const std::string inventory =
        "{\n// fileVersion\n2\n// itemCount\n1\n// currentWeapon\n-1\n// battery strength\n50\n"
        "// actor name list\nCTestDoor \"Key\"\n// actor data list\n" +
        doorBody("Key") + "}\n";
    common::CTextScanner items(inventory);
    CActorArchive archive(items, *hero,
                          {.actor_classes = actor_, .actors = mission_, .crt_random = crt_random_});
    hero->getInventory().load(archive);
    mission_.addActorToList(std::move(hero));
    const std::string written = write();
    EXPECT_THAT(written, StartsWith(heading() + "// actor count\n3\n// inventory actor count\n1\n"
                                                "// actor name list\nCTestDoor \"Door 1\"\n"
                                                "CTestDoor \"Door 2\"\nCTestHero \"Gabriel\"\n"
                                                "CTestDoor \"Key\"\n// actor data list\n"));
    EXPECT_THAT(written, HasSubstr("\t\t// actor name list\n\t\tCTestDoor \"Key\"\n"
                                   "\t\t// actor data list\n\t\t{ CTestDoor \"Key\"\n"
                                   "\t\t} CTestDoor \"Key\"\n\t} // End inventory\n"));
    EXPECT_THAT(written, EndsWith("} CTestHero \"Gabriel\"\n--- Gore ---\n0\n0\n"));
}

// Actors not yet set up are set up first, once.
TEST_F(CDemonMissionSaveTest, TheActorsAreSetUpBeforeTheyAreWritten) {
    read(doorMission());
    static_cast<void>(write());
    static_cast<void>(write());
    const auto &door = static_cast<const CTestActor &>(*mission_.getActors()[0]);
    EXPECT_EQ(door.getSetupCount(), 1);
}

const CDemonActorType kTestEnemyType = makeActorType("CTestEnemy", &CEnemy::kType, nullptr, 1);

// An enemy as dead as the test makes it.
class CTestEnemy : public CEnemy {
public:
    CTestEnemy(CActor &classes, EDeathState death_state)
        : CEnemy(classes), death_state_(death_state) {}
    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kTestEnemyType;
    }
    EDeathState getDeathState() override {
        return death_state_;
    }

private:
    EDeathState death_state_;
};

// The enemies no longer alive are counted, dying or dead; the rest of the actors aren't.
TEST_F(CDemonMissionSaveTest, TheEnemiesNoLongerAliveAreCounted) {
    read(doorMission());
    for (const EDeathState state : {EDeathState::DEATH_STATE_ALIVE, EDeathState::DEATH_STATE_DYING,
                                    EDeathState::DEATH_STATE_DEAD}) {
        mission_.addActorToList(std::make_unique<CTestEnemy>(actor_, state));
    }
    EXPECT_EQ(mission_.countDamageableEnemies(), 2);
}

TEST_F(CDemonMissionSaveTest, MoreThanTwoThousandActorsIsFatal) {
    read(doorMission());
    for (int i = 0; i < 1999; ++i) {
        mission_.addActorToList(std::make_unique<CTestActor>(kDoorType));
    }
    EXPECT_THAT([this] { static_cast<void>(write()); },
                ThrowsMessage<common::CFatalError>(StrEq("Too many actors")));
}

} // namespace
} // namespace nocturne::core
