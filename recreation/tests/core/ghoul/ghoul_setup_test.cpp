#include "common/error/fatalerror.h"
#include "common/math/vector3f.h"
#include "core/enemy/bipedbones.h"
#include "core/ghoul/ghoul.h"
#include "core/ghoul/ghoulstates.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "tests/mocks/common/vector3fequal.h"
#include "tests/mocks/core/charactermodelfixture.h"
#include "tests/mocks/core/ghoulfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <span>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::ElementsAre;
using ::testing::FloatEq;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

class CGhoulSetupTest : public CCharacterModelFixture {
protected:
    CGhoul ghoul_{classes_};
};

TEST_F(CGhoulSetupTest, AGhoulFindsItsBonesAndParts) {
    givenCharacterModel("guul.dfm", kGhoulBones, kGhoulParts);
    ghoul_.setup();
    EXPECT_EQ(ghoul_.getBones().head, 3);
    EXPECT_EQ(ghoul_.getBones().spine1, -1);
    EXPECT_THAT(ghoul_.getParts(), ElementsAre(3, 4, 5, 6, 7, 8, 9, 10, 2, 1, 0));
}

TEST_F(CGhoulSetupTest, AModelWithoutOneOfItsPartsIsFatal) {
    givenCharacterModel("guul.dfm", kGhoulBones, kGhoulParts, "r lo arm01");
    EXPECT_THAT([this] { ghoul_.setup(); }, ThrowsMessage<common::CFatalError>(StrEq(
                                                "Can't find part r lo arm01 in model guul.dfm")));
}

// A ghoul posed with its spine, upper arms and head standing apart.
class CGhoulTargetTest : public CGhoulSetupTest {
protected:
    CGhoulTargetTest() {
        bone_origins_ = {{"Bip01 Spine", "0,1,0"},
                         {"Bip01 Spine2", "0,2,0"},
                         {"Bip01 Head", "0,3,0"},
                         {"Bip01 L UpperArm", "-1,2,0.5"},
                         {"Bip01 R UpperArm", "1,2,0.5"}};
        givenCharacterModel("guul.dfm", kGhoulBones, kGhoulParts);
        ghoul_.setup();
        ghoul_.getModel().updateAnimation();
    }

    // Each point's x, y and z in turn.
    [[nodiscard]] std::vector<float> targets() {
        std::array<common::CVector3f, kMostPoints> points{};
        const int count = ghoul_.getTargetPoints(points.data());
        std::vector<float> coordinates;
        for (const common::CVector3f &point :
             std::span(points).first(static_cast<std::size_t>(count))) {
            coordinates.insert(coordinates.end(), {point.x, point.y, point.z});
        }
        return coordinates;
    }

    static constexpr std::size_t kMostPoints = 5;
};

// The spine, then each arm drawn halfway across and three tenths of the way down to it, the
// right arm's part aiming at the bone named left, then the head and upper torso.
TEST_F(CGhoulTargetTest, ItsSpineArmsHeadAndUpperTorsoAreAimedAt) {
    EXPECT_THAT(targets(), ElementsAre(0.0F, 1.0F, 0.0F, -0.5F, FloatEq(1.7F), 0.5F, 0.5F,
                                       FloatEq(1.7F), 0.5F, 0.0F, 3.0F, 0.0F, 0.0F, 2.0F, 0.0F));
}

TEST_F(CGhoulTargetTest, TheFirstLookedAtTurnsWithItsPlaceInTheSet) {
    ghoul_.setListIndex(6);
    EXPECT_THAT(targets(), ElementsAre(0.0F, 1.0F, 0.0F, 0.0F, 3.0F, 0.0F, 0.0F, 2.0F, 0.0F, -0.5F,
                                       FloatEq(1.7F), 0.5F, 0.5F, FloatEq(1.7F), 0.5F));
}

TEST_F(CGhoulTargetTest, ItSeesFromItsHead) {
    common::CVector3f point;
    EXPECT_EQ(ghoul_.getTargetPoint(&point), &point);
    EXPECT_FLOAT_EQ(point.y, 3.7F);
    EXPECT_FLOAT_EQ(point.z, 0.3F);
}

class CGhoulAttractTest : public CGhoulFixture {};

// Midway between its hands and forearms.
TEST_F(CGhoulAttractTest, GrabbingItDrawsWhatItHoldsBetweenItsArms) {
    common::CVector3f point;
    EXPECT_EQ(ghoul_.canBeAttracted(&point), 0);
    play(ghoul_, ghoul::kGrabState);
    ghoul_.setLocation({.position = {.x = 5.0F}});
    EXPECT_EQ(ghoul_.canBeAttracted(&point), 1);
    EXPECT_TRUE(common::isSameVector(point, {.x = 5.0F, .y = 2.0F, .z = 1.25F}));
}

// Its head knocked off, and its left arm.
TEST_F(CGhoulTargetTest, APartNoLongerShownIsntAimedAt) {
    ghoul_.getModel().setPartVisibility(0, EPartVisibility::kHidden);
    ghoul_.getModel().setPartVisibility(5, EPartVisibility::kHidden);
    EXPECT_THAT(targets(),
                ElementsAre(0.0F, 1.0F, 0.0F, -0.5F, FloatEq(1.7F), 0.5F, 0.0F, 2.0F, 0.0F));
}

} // namespace
} // namespace nocturne::core
