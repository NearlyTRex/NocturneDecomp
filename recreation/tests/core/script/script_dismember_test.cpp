#include "common/math/vector3f.h"
#include "core/actor/demonactor.h"
#include "core/bodypart/bodypart.h"
#include "core/charactr/character.h"
#include "core/skeleton/deformablemodel.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "core/skeleton/partvisibility.h"
#include "tests/mocks/core/raymodel.h"
#include "tests/mocks/core/scriptfixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

class CModelledCharacter : public CCharacter {
public:
    using CCharacter::CCharacter;

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kScriptCharacterType;
    }
};

// A character Mob, whose model ray.dfm has the parts Head and Body, and a door.
class CScriptDismemberTest : public CScriptFixture {
protected:
    CScriptDismemberTest() {
        givenFile("data\\RAY.SKL", raySkeletonFile());
        givenFile("models\\ray.dfm", rayModelFile().text());
        givenFile("art\\SKIN.RAW", std::string(std::size_t{32} * 32, '\x01'));
        ON_CALL(models_, getDeformableModel)
            .WillByDefault([this](std::string_view name) -> CDeformableModel & {
                return deformable_models_.getDeformableModel(name);
            });
        auto owned = std::make_unique<CModelledCharacter>(actor_);
        mob_ = owned.get();
        mob_->setActorName("Mob");
        mob_->getModel().init("ray.dfm");
        mob_->getModel().preCache();
        mission_.addActorToList(std::move(owned));
        addActor("Door1", kScriptDoorType);
    }

    // Runs the line as the script's init section.
    void run(const std::string &line) {
        givenFile("world\\m1.scr", ":initSection\n" + line + "\n:initSectionEnd\n");
        ASSERT_TRUE(script_.loadScript("m1.scr", true));
        script_.executeInitSection();
    }

    // What the mission has gained.
    [[nodiscard]] std::vector<const CBodyPart *> getBodyParts() const {
        std::vector<const CBodyPart *> parts;
        for (const std::unique_ptr<CDemonActor> &actor : mission_.getActors()) {
            if (&actor->getActorType() == &CBodyPart::kType) {
                parts.push_back(dynamic_cast<const CBodyPart *>(actor.get()));
            }
        }
        return parts;
    }

    [[nodiscard]] bool isShown(std::size_t part) const {
        return mob_->getModel().getPartVisibility(part) == EPartVisibility::kShown;
    }

    CModelledCharacter *mob_ = nullptr;
};

TEST_F(CScriptDismemberTest, CheckingItCutsNothing) {
    expectPasses("dismember( Mob , head\tBODY )\ndismember(Mob, head, 1, 2,3 ,45 )\n"
                 "dismember($, arm) junk\n");
    EXPECT_TRUE(getBodyParts().empty());
    EXPECT_TRUE(isShown(0));
}

TEST_F(CScriptDismemberTest, ItNeedsACharacterWithTheParts) {
    expectSyntaxError("dismember(Door1, arm)\n", 1,
                      "Actor \"Door1\" is of type CTestDoor, this command requires an actor of "
                      "type CCharacter.");
    expectSyntaxError("dismember(Mob, head tail)\n", 1,
                      "Character Mob model ray.dfm does not have a part 'tail'");
}

// The original's scan had to take five characters.
TEST_F(CScriptDismemberTest, WhatDoesntParseIsAnError) {
    expectSyntaxError("dismember(a,b)\n", 1, "Error parsing dismember command parms");
    expectSyntaxError("dismember(Mob)\n", 1, "Error parsing dismember command parms");
    expectSyntaxError("dismember(Mob, head, 1, 2)\n", 1, "Error parsing dismember command parms");
    expectSyntaxError("dismember(Mob, head, 1, 2, 3, 4 5)\n", 1,
                      "Error parsing dismember command parms near '5)'");
}

TEST_F(CScriptDismemberTest, RunItTakesThePartsOffTogetherAtTheVelocity) {
    run("dismember(Mob, body head, 1, 2, 3, 0)");
    const std::vector<const CBodyPart *> parts = getBodyParts();
    ASSERT_EQ(parts.size(), 1U);
    EXPECT_EQ(parts[0]->getFaces().size(), 3U);
    EXPECT_TRUE(parts[0]->getInitialVelocity().equals({.x = 1.0F, .y = 2.0F, .z = 3.0F}));
    EXPECT_FALSE(isShown(0));
    EXPECT_FALSE(isShown(1));
}

TEST_F(CScriptDismemberTest, WithoutAVelocityTheyFlyAtRandom) {
    run("dismember(Mob, body)");
    const std::vector<const CBodyPart *> parts = getBodyParts();
    ASSERT_EQ(parts.size(), 1U);
    EXPECT_NEAR(parts[0]->getInitialVelocity().length(), 10.0F, 0.001F);
    EXPECT_TRUE(isShown(0));
}

// Turned up to the spread about x and about z, so straight up leans no more than both.
TEST_F(CScriptDismemberTest, ASpreadTurnsTheVelocity) {
    run("dismember(Mob, body, 0, 10, 0, 10)");
    const std::vector<const CBodyPart *> parts = getBodyParts();
    ASSERT_EQ(parts.size(), 1U);
    const common::CVector3f &thrown = parts[0]->getInitialVelocity();
    EXPECT_NEAR(thrown.length(), 10.0F, 0.001F);
    EXPECT_LT(thrown.y, 10.0F);
    EXPECT_GT(thrown.y, 9.6F);
}

} // namespace
} // namespace nocturne::core
