#include "common/error/fatalerror.h"
#include "core/hero/herobones.h"
#include "core/svetlana/svetlana.h"
#include "tests/mocks/core/svetlanafixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace nocturne::core {
namespace {

using ::testing::StrEq;
using ::testing::ThrowsMessage;

class CSvetlanaSetupTest : public CSvetlanaFixture {
protected:
    CSvetlana svetlana_{classes_};
};

TEST_F(CSvetlanaSetupTest, SheFindsHerBonesBladesCapeAndHair) {
    givenSvetlanaModel("svetlana.dfm");
    svetlana_.drawWeapon(1);
    svetlana_.setup();
    EXPECT_EQ(svetlana_.getModel().getModelName(), "svetlana.dfm");
    EXPECT_EQ(svetlana_.getBones().spine, 1);
    EXPECT_EQ(svetlana_.getBones().right_foot, 17);
    EXPECT_EQ(svetlana_.getLeftBladeBone(), 18);
    EXPECT_EQ(svetlana_.getRightBladeBone(), 19);
    EXPECT_EQ(svetlana_.getLeftBladePart(), 1);
    EXPECT_EQ(svetlana_.getRightBladePart(), 2);
    EXPECT_EQ(svetlana_.getCape().getVersion(), 3);
    EXPECT_EQ(svetlana_.getHair().getVersion(), 2);
    EXPECT_EQ(svetlana_.isWeaponDrawn(), 0);
}

TEST_F(CSvetlanaSetupTest, WithNudityOffSheWearsMore) {
    game_parts_.getGame().nudity_flag = 0;
    givenSvetlanaModel("svetlanax.dfm");
    svetlana_.setup();
    EXPECT_EQ(svetlana_.getModel().getModelName(), "svetlanax.dfm");
}

TEST_F(CSvetlanaSetupTest, AModelWithoutHerBladesIsFatal) {
    givenCharacterModel("svetlana.dfm", kBones, kParts, "rblade02");
    EXPECT_THAT([this] { svetlana_.setup(); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("Can't find part rblade02 in model svetlana.dfm")));
}

} // namespace
} // namespace nocturne::core
