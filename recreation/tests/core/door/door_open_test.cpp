#include "common/error/fatalerror.h"
#include "core/door/door.h"
#include "core/door/doortype.h"
#include "core/game/game.h"
#include "tests/mocks/core/keyframedactorfixture.h"
#include "tests/mocks/core/mockactorsounds.h"
#include "tests/mocks/core/reachableactors.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/sound/mocksfxplayer.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <string_view>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::Return;

constexpr std::uint32_t kRattle = 7;

// A door at the origin, facing along z, and someone to open it.
class CDoorOpenTest : public CKeyFramedActorFixture {
protected:
    // How it moves for the opener ahead of it, or behind it.
    [[nodiscard]] EDoorMove moveFrom(float z) {
        opener_.setLocation({.position = {.z = z}});
        return door_.getMoveType(&opener_);
    }

    [[nodiscard]] EDoorMove moveFromAhead() {
        return moveFrom(1.0F);
    }

    [[nodiscard]] EDoorMove moveFromBehind() {
        return moveFrom(-1.0F);
    }

    void expectRattles(int times) {
        EXPECT_CALL(classes_.getSounds(), playActorSound(&door_, std::string_view("rattle.wav"), _))
            .Times(times)
            .WillRepeatedly(Return(kRattle));
    }

    [[nodiscard]] std::string_view message() {
        return classes_.getGame().getMessage();
    }

    CDoor door_{classes_.get()};
    CTestActor opener_{kTestBaseType};
};

// Open, it swings back the other way.
TEST_F(CDoorOpenTest, ASwingingDoorSwingsByTheSideItIsOpenedFrom) {
    readDoor(door_, {.type = EDoorType::kSwing});
    EXPECT_EQ(moveFromAhead(), EDoorMove::kSwingForward);
    EXPECT_EQ(moveFromBehind(), EDoorMove::kSwingBack);
    readDoor(door_, {.type = EDoorType::kSwing, .swing = EDoorSwing::kCounterClockwise});
    EXPECT_EQ(moveFromAhead(), EDoorMove::kSwingBack);
    EXPECT_EQ(moveFromBehind(), EDoorMove::kSwingForward);
    readDoor(door_, {.type = EDoorType::kSwing, .state = EDoorState::kOpen});
    EXPECT_EQ(moveFromAhead(), EDoorMove::kSwingBack);
    EXPECT_EQ(moveFromBehind(), EDoorMove::kSwingForward);
}

TEST_F(CDoorOpenTest, ASlidingDoorSlidesByTheSideItIsOpenedFrom) {
    readDoor(door_, {.type = EDoorType::kSlide});
    EXPECT_EQ(moveFromAhead(), EDoorMove::kSlideLeft);
    EXPECT_EQ(moveFromBehind(), EDoorMove::kSlideRight);
    readDoor(door_, {.type = EDoorType::kSlide, .side = EDoorSide::kLeft});
    EXPECT_EQ(moveFromAhead(), EDoorMove::kSlideRight);
    EXPECT_EQ(moveFromBehind(), EDoorMove::kSlideLeft);
}

TEST_F(CDoorOpenTest, AVerticalDoorIsRaisedAndLowered) {
    readDoor(door_, {.type = EDoorType::kVertical});
    EXPECT_EQ(moveFromAhead(), EDoorMove::kRaise);
    readDoor(door_, {.type = EDoorType::kVertical, .state = EDoorState::kOpen});
    EXPECT_EQ(moveFromAhead(), EDoorMove::kLower);
}

TEST_F(CDoorOpenTest, ATiltingDoorOpensByItself) {
    readDoor(door_, {.type = EDoorType::kTilt});
    EXPECT_EQ(moveFromAhead(), EDoorMove::kByItself);
}

TEST_F(CDoorOpenTest, ADoorOfNoKnownTypeIsFatal) {
    readDoor(door_, {.type = static_cast<EDoorType>(9)});
    EXPECT_THAT([&] { static_cast<void>(moveFromAhead()); },
                ::testing::ThrowsMessage<common::CFatalError>(
                    ::testing::StrEq("CDoor::getMoveType - invalid door!")));
}

// Level with it is behind it.
TEST_F(CDoorOpenTest, ADoorOpenedFromOneSideRattlesFromTheOther) {
    readDoor(door_, {.sides = EDoorOpenSides::kPositiveZ});
    expectRattles(0);
    EXPECT_EQ(moveFromAhead(), EDoorMove::kRaise);
    EXPECT_EQ(message(), "");
    expectRattles(1);
    EXPECT_EQ(moveFromBehind(), EDoorMove::kNone);
    EXPECT_EQ(message(), "The door is locked from the other side.");
    readDoor(door_, {.sides = EDoorOpenSides::kNegativeZ});
    EXPECT_EQ(moveFrom(0.0F), EDoorMove::kRaise);
    expectRattles(1);
    EXPECT_EQ(moveFromAhead(), EDoorMove::kNone);
}

TEST_F(CDoorOpenTest, ADoorOpenedFromNeitherSideSaysNothing) {
    readDoor(door_, {.sides = EDoorOpenSides::kNeither});
    expectRattles(0);
    EXPECT_EQ(moveFromAhead(), EDoorMove::kNone);
    EXPECT_EQ(moveFromBehind(), EDoorMove::kNone);
    EXPECT_EQ(message(), "");
}

TEST_F(CDoorOpenTest, ADoorDoesntRattleOverItsOwnRattle) {
    readDoor(door_, {});
    expectRattles(1);
    door_.onLocked();
    EXPECT_CALL(classes_.getSfx(), isSfxPlaying(kRattle)).WillOnce(Return(true));
    door_.onLocked();
    expectRattles(1);
    EXPECT_CALL(classes_.getSfx(), isSfxPlaying(kRattle)).WillOnce(Return(false));
    door_.onLocked();
}

} // namespace
} // namespace nocturne::core
