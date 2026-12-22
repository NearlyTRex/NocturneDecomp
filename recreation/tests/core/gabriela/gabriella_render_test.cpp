#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/demonactortype.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/gabriela/gabriella.h"
#include "core/hero/herocontroltype.h"
#include "core/inv/inventory.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/weapon/weapon.h"
#include "tests/mocks/core/drawncharacterfixture.h"
#include "tests/mocks/core/mockactorlookup.h"
#include "tests/mocks/core/testactor.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <format>
#include <memory>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

std::unique_ptr<CDemonActor> makeGun(CActor & /*classes*/);

// A weapon's class, by its record.
const CDemonActorType kGunType = makeActorType("CTestGun", &CWeapon::kType, &makeGun, 1);

std::unique_ptr<CDemonActor> makeGun(CActor & /*classes*/) {
    return std::make_unique<CTestActor>(kGunType);
}

// Gabriella in view, on a model with a face, empty-handed or holding a gun that counts its draws.
class CGabriellaDrawTest : public CDrawnModelledCharacterFixture<CGabriella> {
protected:
    CGabriellaDrawTest() {
        ON_CALL(keyframed_models_, loadModel(::testing::_))
            .WillByDefault(::testing::ReturnRef(ammo_model_));
        // Every actor named is none, its line read.
        ON_CALL(actors_, loadActor)
            .WillByDefault([](common::CTextScanner &scanner, const CDemonActor &,
                              std::string_view) -> CDemonActor * {
                static_cast<void>(scanner.readLine());
                return nullptr;
            });
        givenDrawableModel("gabriela.dfm", {});
        character_.getModel().preCache();
    }

    // Read as a version 6 hero, her inventory holding what the lists give.
    void readInventory(std::string_view count_and_held, std::string_view names,
                       std::string_view bodies) {
        classes_.setSavedVersion(CHero::kType, 6);
        classes_.setSavedVersion(CGabriella::kType, 1);
        const std::string text = std::format(
            "3,0,0,0\n0,0,0\n0\n100\n{{\n0,0\n}}\n{{\n0\n}}\n\"(none)\"\n0\n{{ // Inventory\n"
            "// fileVersion\n2\n{}// battery strength\n40\n// actor name list\n{}"
            "// actor data list\n{}}}\n",
            count_and_held, names, bodies);
        common::CTextScanner scanner(text);
        CActorArchive archive(scanner, character_,
                              {.actor_classes = classes_, .actors = actors_, .crt_random = crt_});
        character_.archive(archive);
        ASSERT_TRUE(scanner.atEnd());
    }

    // Holding nothing at all.
    void disarm() {
        readInventory("// itemCount\n0\n// currentWeapon\n-1\n", "", "");
    }

    // Holding the gun.
    void arm() {
        classes_.registerActorClass(kGunType);
        readInventory("// itemCount\n1\n// currentWeapon\n0\n", "CTestGun \"Gun\"\n",
                      "{ CTestGun \"Gun\"\n} CTestGun \"Gun\"\n");
        auto *gun = dynamic_cast<CTestActor *>(character_.getInventory().getSelectedWeapon());
        ASSERT_NE(gun, nullptr);
        gun->onRenderOpaque([this] {
            ++opaque_draws_;
            return 1;
        });
        gun->onRenderTransparent([this] {
            ++transparent_draws_;
            return 1;
        });
    }

    // The inventory's ammunition counter's.
    CKeyFramedModel ammo_model_{dosio_};
    ::testing::NiceMock<MockActorLookup> actors_;
    int opaque_draws_ = 0;
    int transparent_draws_ = 0;
};

// Her coat, never loaded, is clear.
TEST_F(CGabriellaDrawTest, HerBodyIsDrawnThenTheWeaponSheHolds) {
    arm();
    EXPECT_EQ(character_.renderOpaque(render_owners_), 1);
    EXPECT_TRUE(character_.wasRenderedOpaque());
    EXPECT_EQ(opaque_draws_, 1);
}

TEST_F(CGabriellaDrawTest, EmptyHandedOnlyHerBodyIsDrawn) {
    disarm();
    EXPECT_EQ(character_.renderOpaque(render_owners_), 1);
    EXPECT_TRUE(character_.wasRenderedOpaque());
}

TEST_F(CGabriellaDrawTest, HiddenNeitherSheNorHerWeaponIsDrawn) {
    arm();
    hideEverything();
    EXPECT_EQ(character_.renderOpaque(render_owners_), 0);
    EXPECT_EQ(opaque_draws_, 0);
}

TEST_F(CGabriellaDrawTest, HerWeaponIsDrawnWithTheTransparentActors) {
    arm();
    EXPECT_EQ(character_.renderTransparent(render_owners_), 1);
    EXPECT_EQ(transparent_draws_, 1);
}

TEST_F(CGabriellaDrawTest, EmptyHandedSheIsStillDrawnWithTheTransparentActors) {
    disarm();
    EXPECT_EQ(character_.renderTransparent(render_owners_), 1);
}

} // namespace
} // namespace nocturne::core
