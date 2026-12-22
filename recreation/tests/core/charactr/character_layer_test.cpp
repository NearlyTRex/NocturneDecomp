#include "common/error/fatalerror.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/character.h"
#include "tests/mocks/core/charactermodelfixture.h"
#include "tests/mocks/core/testarchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <format>
#include <limits>
#include <span>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

using ::testing::StrEq;
using ::testing::ThrowsMessage;

// A character of no class but its own, on the model the test puts on disk.
class CLayeredCharacter : public CCharacter {
public:
    explicit CLayeredCharacter(CActor &classes) : CCharacter(classes) {
        getModel().init("layered.dfm");
    }

    using CCharacter::archiveLayerAction;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kType;
    }
};

// Each one frame long: half a second, a quarter, and a whole one.
constexpr auto kMotions = std::to_array<std::string_view>({"stand", "half", "quarter", "whole"});

// Pose 0 to 1 either way in half a second, 1 to 2 only forward in a quarter, and 0 to 2 only
// back, from 2, in a second: so 0 reaches 2 in three quarters, and 2 reaches 1 in a second and a
// half, through 0.
class CCharacterLayerTest : public CCharacterModelFixture {
protected:
    CCharacterLayerTest() {
        motion_fps_ = {{"half", 2}, {"quarter", 4}, {"whole", 1}};
        givenCharacterModel("layered.dfm", std::span<const std::string_view>{}, kOnePart, "",
                            kMotions);
    }

    void givenLayerActions() {
        character_.addLayerAction(0, 1, "half", CCharacter::kEitherWayLayerAction);
        character_.addLayerAction(1, 2, "quarter", CCharacter::kForwardLayerAction);
        character_.addLayerAction(0, 2, "whole", CCharacter::kBackLayerAction);
        character_.setup();
    }

    // In the layer action, so far through it, as a save file has it.
    void at(int index, float t) {
        const std::string fields = std::format("{}\n{}\n", index, t);
        CTestArchive archive(character_, fields);
        character_.archiveLayerAction(archive.get());
    }

    // The pose reached, or -1, with the time left after it.
    struct SAdvanced {
        int reached = 0;
        float remaining = 0.0F;
    };
    SAdvanced advance(float remaining, int target_pose) {
        const int reached = character_.advanceLayerAction(remaining, target_pose);
        return {.reached = reached, .remaining = remaining};
    }

    CLayeredCharacter character_{classes_};
};

TEST_F(CCharacterLayerTest, OneLayerActionTooManyIsFatal) {
    for (int action = 0; action < 33; ++action) {
        character_.addLayerAction(0, 1, "half", CCharacter::kEitherWayLayerAction);
    }
    EXPECT_THAT(
        [this] { character_.addLayerAction(0, 1, "half", CCharacter::kEitherWayLayerAction); },
        ThrowsMessage<common::CFatalError>(StrEq("CCharacter::addLayerAction - too many")));
}

TEST_F(CCharacterLayerTest, ALayerActionWhoseMotionIsMissingIsFatal) {
    character_.addLayerAction(0, 1, "sixth", CCharacter::kEitherWayLayerAction);
    EXPECT_THAT([this] { character_.setup(); }, ThrowsMessage<common::CFatalError>(StrEq(
                                                    "Can't find motion \"sixth\" in motion list")));
}

TEST_F(CCharacterLayerTest, WithoutLayerActionsAdvancingOrChoosingOneIsFatal) {
    character_.setup();
    EXPECT_THAT([this] { static_cast<void>(advance(1.0F, 0)); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("CCharacter::advanceLayerAction - invalid layerActionIndex")));
    EXPECT_THAT([this] { character_.chooseNextLayerAction(0); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("CCharacter::chooseNextLayerAction - invalid layerActionIndex")));
}

TEST_F(CCharacterLayerTest, ALayerActionBelowTheFirstIsFatal) {
    givenLayerActions();
    at(-1, 0.0F);
    EXPECT_THAT([this] { static_cast<void>(advance(1.0F, 0)); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("CCharacter::advanceLayerAction - invalid layerActionIndex")));
    EXPECT_THAT([this] { character_.chooseNextLayerAction(0); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("CCharacter::chooseNextLayerAction - invalid layerActionIndex")));
    EXPECT_THAT([this] { static_cast<void>(character_.getLayerActionBlendWeight(0)); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("CCharacter::getLayerActionBlendWeight - invalid layerActionIndex")));
}

TEST_F(CCharacterLayerTest, ALayerActionPastTheLastIsFatalToItsBlend) {
    givenLayerActions();
    at(3, 0.0F);
    EXPECT_THAT([this] { static_cast<void>(character_.getLayerActionBlendWeight(0)); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("CCharacter::getLayerActionBlendWeight - invalid layerActionIndex")));
}

// A quarter of the way from pose 0 to pose 1, the arms are a quarter at 1, three quarters still at
// 0, and nowhere at 2.
TEST_F(CCharacterLayerTest, ItsBlendAtAPoseIsHowFarItIsTowardOrFromIt) {
    givenLayerActions();
    at(0, 0.25F);
    EXPECT_EQ(character_.getLayerActionBlendWeight(1), 0.25F);
    EXPECT_EQ(character_.getLayerActionBlendWeight(0), 0.75F);
    EXPECT_EQ(character_.getLayerActionBlendWeight(2), 0.0F);
}

// An action from a pose back to itself has the arms wholly there throughout.
TEST_F(CCharacterLayerTest, AnActionFromAPoseToItselfIsWhollyThere) {
    character_.addLayerAction(1, 1, "half", CCharacter::kEitherWayLayerAction);
    character_.setup();
    at(0, 0.25F);
    EXPECT_EQ(character_.getLayerActionBlendWeight(1), 1.0F);
}

// Even both ways, it goes forward, the pose it starts from being the slower.
TEST_F(CCharacterLayerTest, TimeEnoughReachesTheEndOfTheLayerAction) {
    givenLayerActions();
    const SAdvanced advanced = advance(1.0F, 1);
    EXPECT_EQ(advanced.reached, 1);
    EXPECT_EQ(advanced.remaining, 0.5F);
    EXPECT_EQ(character_.getLayerActionT(), 1.0F);
}

TEST_F(CCharacterLayerTest, ItGoesBackWhenItsStartIsTheSoonerWay) {
    givenLayerActions();
    at(0, 0.5F);
    const SAdvanced advanced = advance(0.125F, 0);
    EXPECT_EQ(advanced.reached, -1);
    EXPECT_EQ(advanced.remaining, 0.0F);
    EXPECT_EQ(character_.getLayerActionT(), 0.25F);
}

TEST_F(CCharacterLayerTest, ItGoesForwardWhenItsEndIsTheSoonerWay) {
    givenLayerActions();
    at(0, 0.5F);
    const SAdvanced advanced = advance(1.0F, 2);
    EXPECT_EQ(advanced.reached, 1);
    EXPECT_EQ(advanced.remaining, 0.75F);
    EXPECT_EQ(character_.getLayerActionT(), 1.0F);
}

// At its end, back to the target at its start takes as long as on from its end.
TEST_F(CCharacterLayerTest, EvenWaysGoBackWhenItsStartIsTheQuickerFromTheTarget) {
    givenLayerActions();
    at(0, 1.0F);
    const SAdvanced advanced = advance(1.0F, 0);
    EXPECT_EQ(advanced.reached, 0);
    EXPECT_EQ(advanced.remaining, 0.5F);
    EXPECT_EQ(character_.getLayerActionT(), 0.0F);
}

TEST_F(CCharacterLayerTest, ALayerActionOneWayPlaysOnlyThatWay) {
    givenLayerActions();
    at(1, 0.0F);
    EXPECT_EQ(advance(0.125F, 0).reached, -1);
    EXPECT_EQ(character_.getLayerActionT(), 0.5F);
    at(2, 1.0F);
    const SAdvanced advanced = advance(2.0F, 2);
    EXPECT_EQ(advanced.reached, 0);
    EXPECT_EQ(advanced.remaining, 1.0F);
    EXPECT_EQ(character_.getLayerActionT(), 0.0F);
}

TEST_F(CCharacterLayerTest, ItsPlaceIsKeptWithinItsEnds) {
    givenLayerActions();
    at(0, -1.0F);
    EXPECT_EQ(advance(0.0F, 2).reached, -1);
    EXPECT_EQ(character_.getLayerActionT(), 0.0F);
    at(0, 2.0F);
    EXPECT_EQ(advance(0.0F, 0).reached, -1);
    EXPECT_EQ(character_.getLayerActionT(), 1.0F);
    at(0, 0.5F);
    EXPECT_EQ(advance(-1.0F, 2).reached, -1);
    EXPECT_EQ(character_.getLayerActionT(), 0.0F);
    at(0, 0.5F);
    EXPECT_EQ(advance(std::numeric_limits<float>::quiet_NaN(), 2).reached, -1);
    EXPECT_EQ(character_.getLayerActionT(), 1.0F);
}

TEST_F(CCharacterLayerTest, BetweenItsEndsOrAtThePoseItKeepsOn) {
    givenLayerActions();
    at(1, 0.5F);
    character_.chooseNextLayerAction(0);
    EXPECT_EQ(character_.getLayerActionIndex(), 1);
    EXPECT_EQ(character_.getLayerActionT(), 0.5F);
    at(1, 0.0F);
    character_.chooseNextLayerAction(1);
    EXPECT_EQ(character_.getLayerActionIndex(), 1);
    EXPECT_EQ(character_.getLayerActionT(), 0.0F);
}

// From pose 1 to 0 the half second back beats the quarter on to 2 and the second back from it.
TEST_F(CCharacterLayerTest, ThePoseAtItsEndsLeadsToTheQuickestActionOnward) {
    givenLayerActions();
    at(1, 0.0F);
    character_.chooseNextLayerAction(0);
    EXPECT_EQ(character_.getLayerActionIndex(), 0);
    EXPECT_EQ(character_.getLayerActionT(), 1.0F);
    at(0, 0.0F);
    character_.chooseNextLayerAction(2);
    EXPECT_EQ(character_.getLayerActionIndex(), 0);
    EXPECT_EQ(character_.getLayerActionT(), 0.0F);
}

TEST_F(CCharacterLayerTest, AtItsEndAnActionBackIsTakenFromItsEnd) {
    givenLayerActions();
    at(1, 1.0F);
    character_.chooseNextLayerAction(0);
    EXPECT_EQ(character_.getLayerActionIndex(), 2);
    EXPECT_EQ(character_.getLayerActionT(), 1.0F);
}

} // namespace
} // namespace nocturne::core
