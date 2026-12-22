#include "core/cloth/clothlist.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "core/stranger/stranger.h"
#include "tests/mocks/core/drawncharacterfixture.h"
#include "tests/mocks/core/kindweapon.h"
#include "tests/mocks/core/strangermotions.h"
#include "tests/mocks/core/testheroarchive.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

// His bones after the root, his parts and his motions, as his setup finds them.
constexpr auto kBones = std::to_array<std::string_view>(
    {"Bip01 Pelvis",     "Bip01 Spine",      "Bip01 Spine1",     "Bip01 Spine2",
     "Bip01 Neck",       "Bip01 head",       "Bip01 L Clavicle", "Bip01 R Clavicle",
     "Bip01 L UpperArm", "Bip01 R UpperArm", "Bip01 L ForeArm",  "Bip01 R ForeArm",
     "Bip01 L Hand",     "Bip01 R Hand",     "Bip01 L Thigh",    "Bip01 R Thigh",
     "Bip01 L Calf",     "Bip01 R Calf",     "Bip01 L Foot",     "Bip01 R Foot"});
constexpr auto kParts = std::to_array<std::string_view>({"body", "head01"});
constexpr auto kMotions =
    std::to_array<std::string_view>({"stand", "pickup", "turnlstart", "turnrstart"});

// His hat: a triangle and a fourth vertex, which only the hat lights, his body having three.
constexpr std::string_view kHat = "/\n5\n;\n4,1,1,0,1\n;\n1\n;\n0,0,0\n256,0,0\n0,256,0\n0,0,256\n"
                                  ";\n0,3, 0,0,0, 1,0,0, 2,0,0\n;\nSKIN.RAW\n";

// The Stranger in view and set up, with a gun that counts its draws.
class CStrangerDrawTest : public CDrawnModelledCharacterFixture<CStranger> {
protected:
    static constexpr int kUnlit = -1;
    static constexpr std::size_t kHatOnlyVertex = 3;

    CStrangerDrawTest() {
        // Without his coat.
        character_.getClothList().setFilenames({});
        givenFile("models\\stranger-hat.kfm", std::string(kHat));
        givenFile("art\\SKIN.RAW", std::string(std::size_t{32} * 32, '\x01'));
        hat_model_.load("stranger-hat.kfm");
        ON_CALL(keyframed_models_, loadModel(::testing::StrEq("stranger-hat.kfm")))
            .WillByDefault(::testing::ReturnRef(hat_model_));
        gun_.setActorName("Gun");
        gun_.on_render_opaque = [this] {
            ++gun_draws_;
            return 1;
        };
        givenDrawableModel("stranger.dfm", kBones, withStrangerLayerMotions(kMotions), kParts);
    }

    // Read as a version 9 Stranger with his weapon, then set up.
    void arm() {
        CTestHeroArchive archive(character_, CStranger::kType, 9,
                                 "\"(none)\"\n1\n\"Gun\"\n0\n0\n0\n");
        archive.addActor(gun_);
        character_.archive(archive.get());
        character_.setup();
        vertex_buffer_[kHatOnlyVertex].r = kUnlit;
    }

    [[nodiscard]] bool hatDrawn() const {
        return vertex_buffer_[kHatOnlyVertex].r != kUnlit;
    }

    void hideHisHead() {
        character_.getModel().setPartVisibility(static_cast<std::size_t>(character_.getHeadPart()),
                                                EPartVisibility::kHidden);
    }

    CKeyFramedModel hat_model_{dosio_};
    CKindWeapon gun_{classes_};
    int gun_draws_ = 0;
};

TEST_F(CStrangerDrawTest, HisBodyIsDrawnWithHisHatOnHisHeadAndTheWeaponHeHasDrawn) {
    arm();
    EXPECT_EQ(character_.renderOpaque(render_owners_), 1);
    EXPECT_TRUE(character_.wasRenderedOpaque());
    EXPECT_TRUE(hatDrawn());
    EXPECT_EQ(gun_draws_, 1);
}

// As the first-person view hides it.
TEST_F(CStrangerDrawTest, WithHisHeadHiddenNeitherHisHatNorHisWeaponIsDrawn) {
    arm();
    hideHisHead();
    EXPECT_EQ(character_.renderOpaque(render_owners_), 1);
    EXPECT_FALSE(hatDrawn());
    EXPECT_EQ(gun_draws_, 0);
}

TEST_F(CStrangerDrawTest, HiddenNothingOfHimIsDrawn) {
    arm();
    hideEverything();
    EXPECT_EQ(character_.renderOpaque(render_owners_), 0);
    EXPECT_FALSE(hatDrawn());
    EXPECT_EQ(gun_draws_, 0);
}

// Read as a version 2 Stranger, carrying it in either hand.
TEST_F(CStrangerDrawTest, AWeaponAHandCarriesIsNotDrawnAsHisWeapon) {
    arm();
    for (const std::string_view carried : {"\"Gun\"\n\"(none)\"\n", "\"(none)\"\n\"Gun\"\n"}) {
        CTestHeroArchive archive(character_, CStranger::kType, 2,
                                 std::string("\"(none)\"\n\"(none)\"\n\"(none)\"\n\"(none)\"\n") +
                                     std::string(carried));
        archive.addActor(gun_);
        character_.archive(archive.get());
        EXPECT_EQ(character_.renderOpaque(render_owners_), 1);
        EXPECT_TRUE(hatDrawn());
    }
    EXPECT_EQ(gun_draws_, 0);
}

TEST_F(CStrangerDrawTest, EmptyHandedHeIsDrawnWithHisHat) {
    character_.setup();
    vertex_buffer_[kHatOnlyVertex].r = kUnlit;
    EXPECT_EQ(character_.renderOpaque(render_owners_), 1);
    EXPECT_TRUE(hatDrawn());
}

} // namespace
} // namespace nocturne::core
