#include "common/math/matrix3x4f.h"
#include "common/math/vector3f.h"
#include "core/bodypart/bodypart.h"
#include "core/box/boundingbox3d.h"
#include "core/xform/xform.h"
#include "core/zombie/zombiestates.h"
#include "tests/mocks/core/zombiefixture.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <deque>
#include <format>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {
namespace {

using namespace zombie;
using ::testing::ElementsAre;
using ::testing::IsEmpty;

constexpr std::string_view kGoes = "Zombie is going to try to pick up Thing";
constexpr std::string_view kGivesUp = "Zombie can't pick up Thing, giving up";

// A zombie chasing a victim far off.
class CZombiePickupTest : public CZombieFixture {
protected:
    void chaseFarVictim() {
        givenVictim({.z = 60.0F});
    }

    static CBoundingBox3D boxOf(float x, float y, float z) {
        return {.min = {}, .max = {.x = x, .y = y, .z = z}};
    }

    // Whether it goes for the thing there, of the box, which it is then rid of.
    bool goesFor(const CBoundingBox3D &bounds, const common::CVector3f &place = {.z = 10.0F}) {
        givenThing(bounds);
        thing_.setLocation({.position = place});
        standAtOrigin();
        frame(kChaseState);
        const std::vector<std::string> lines = consoleLines();
        const bool goes = !lines.empty() && lines.front() == kGoes;
        if (goes) {
            thing_.carrier = &hero_;
            frame(kChaseState);
            thing_.carrier = nullptr;
            static_cast<void>(consoleLines());
        }
        return goes;
    }
};

TEST_F(CZombiePickupTest, ItGoesForThingsLongerThanTheyAreThick) {
    givenZombie();
    chaseFarVictim();
    EXPECT_TRUE(goesFor(boxOf(0.5F, 0.5F, 4.0F))) << "a club";
    EXPECT_TRUE(goesFor(boxOf(0.5F, 0.5F, 1.5F))) << "a brick";
    EXPECT_TRUE(goesFor(boxOf(0.8F, 0.6F, 1.5F))) << "a thick brick";
    EXPECT_FALSE(goesFor(boxOf(0.8F, 0.8F, 1.5F))) << "a lump";
    EXPECT_FALSE(goesFor(boxOf(1.0F, 0.5F, 4.0F))) << "too wide";
    EXPECT_FALSE(goesFor(boxOf(0.5F, 1.0F, 4.0F))) << "too high";
    EXPECT_FALSE(goesFor(boxOf(0.5F, 0.5F, 1.0F))) << "too short";
    EXPECT_FALSE(goesFor(boxOf(0.5F, 0.5F, 2.0F))) << "neither";
    EXPECT_FALSE(goesFor(boxOf(0.5F, 0.5F, 6.0F))) << "too long";
    EXPECT_FALSE(goesFor(boxOf(0.5F, 0.5F, 0.5F))) << "no longer than thick";
}

// From five units off to as far as it reaches; a little height counts for much.
TEST_F(CZombiePickupTest, ItGoesForThingsAboutIt) {
    givenZombie();
    chaseFarVictim();
    const float reach = zombie_.getPickupRangeFactor() * 15.0F;
    EXPECT_FALSE(goesFor(kClub, {.z = 4.9F}));
    EXPECT_TRUE(goesFor(kClub, {.z = 5.1F}));
    EXPECT_TRUE(goesFor(kClub, {.z = reach - 0.1F}));
    EXPECT_FALSE(goesFor(kClub, {.z = reach + 0.1F}));
    EXPECT_TRUE(goesFor(kClub, {.y = 1.5F, .z = 6.0F}));
    EXPECT_FALSE(goesFor(kClub, {.y = 2.0F, .z = 6.0F}));
}

TEST_F(CZombiePickupTest, ItGoesOnlyForWhatMayBeCarried) {
    givenZombie();
    chaseFarVictim();
    thing_.pickup_type = 2;
    EXPECT_FALSE(goesFor(kClub));
    thing_.pickup_type = 3;
    thing_.carrier = &hero_;
    EXPECT_FALSE(goesFor(kClub));
}

// It needs a waist, a free hand to do it with and a model that holds things.
TEST_F(CZombiePickupTest, ItGoesForNothingItCantTakeUp) {
    givenZombie();
    chaseFarVictim();
    lose(kRightForearm);
    EXPECT_FALSE(goesFor(kClub));
    givenZombie({.model = "zombie2.dfm"}, "waist01");
    EXPECT_FALSE(goesFor(kClub));
    givenZombie({.model = "jeff.dfm"});
    EXPECT_FALSE(goesFor(kClub));
}

// By its place in the set's list and the zombie's seed.
TEST_F(CZombiePickupTest, ItGoesForOneBodyPartInFour) {
    givenZombie();
    chaseFarVictim();
    CTestThing part{CBodyPart::kType};
    part.setActorName("Arm");
    part.bounds = kClub;
    part.setLocation({.position = {.z = 10.0F}});
    actor_set_.setActors({&part});
    const int seed = zombie_.getPickupSeed();
    for (int i = 0; i < 4; ++i) {
        standAtOrigin();
        part.setListIndex(i);
        frame(kChaseState);
        const bool goes = !consoleLines().empty();
        EXPECT_EQ(goes, i == seed % 4) << i;
        if (goes) {
            break;
        }
    }
    EXPECT_EQ(zombie_.getPickupSeed(), seed + 1);
}

// Any of the first ten.
TEST_F(CZombiePickupTest, ItGoesForOneOfTheFirstTen) {
    constexpr int kThings = 12;
    constexpr int kFrames = 200;
    givenZombie();
    chaseFarVictim();
    std::deque<CTestThing> things;
    std::vector<CDemonActor *> actors;
    for (int i = 0; i < kThings; ++i) {
        CTestThing &thing = things.emplace_back(kTestBaseType);
        thing.bounds = kClub;
        thing.setLocation({.position = {.z = 10.0F}});
        actors.push_back(&thing);
    }
    actor_set_.setActors(actors);
    std::vector<int> chosen(kThings);
    for (int i = 0; i < kFrames; ++i) {
        standAtOrigin();
        frame(kChaseState);
        // Beaten to whichever it goes for, it is the one left free that isn't.
        for (int one = 0; one < kThings; ++one) {
            things.at(static_cast<std::size_t>(one)).setActorName(std::format("T{}", one));
        }
        for (CTestThing &thing : things) {
            thing.carrier = &hero_;
        }
        static_cast<void>(consoleLines());
        frame(kChaseState);
        const std::string line = consoleLines().front();
        for (int one = 0; one < kThings; ++one) {
            chosen.at(static_cast<std::size_t>(one)) +=
                line.starts_with(std::format("Zombie can't pick up T{},", one)) ? 1 : 0;
            things.at(static_cast<std::size_t>(one)).carrier = nullptr;
        }
    }
    for (int one = 0; one < 10; ++one) {
        EXPECT_GT(chosen.at(static_cast<std::size_t>(one)), 0) << one;
    }
    EXPECT_EQ(chosen.at(10) + chosen.at(11), 0);
}

// Its hand is a unit and a half to its side, over the thing's end.
TEST_F(CZombiePickupTest, BesideItItBendsToPickItUp) {
    givenZombie();
    givenThing(kClub);
    chaseFarVictim();
    frame(kChaseState);
    static_cast<void>(consoleLines());
    EXPECT_EQ(frame(kChaseState), -1) << "still on its way";
    EXPECT_THAT(consoleLines(), IsEmpty());
    bringThing();
    EXPECT_EQ(frame(kChaseState), kPickUpState);
    EXPECT_THAT(consoleLines(), ElementsAre("Zombie beginning to pickup Thing"));
}

TEST_F(CZombiePickupTest, BeatenToItItLooksForAnotherAtOnce) {
    givenZombie();
    givenThing(kClub);
    chaseFarVictim();
    frame(kChaseState);
    static_cast<void>(consoleLines());
    thing_.carrier = &hero_;
    EXPECT_EQ(frame(kChaseState), kChaseState);
    EXPECT_THAT(consoleLines(),
                ElementsAre("Zombie can't pick up Thing, sombody else beat me to it!"));
    thing_.carrier = nullptr;
    frame(kChaseState);
    EXPECT_THAT(consoleLines(), ElementsAre(kGoes));
}

// Forty seconds far off, five times as fast beside it; then none for twenty.
TEST_F(CZombiePickupTest, ItGivesUpInTime) {
    givenZombie();
    const auto gives_up = [this](float distance, float seconds) {
        givenThing(kClub);
        chaseFarVictim();
        standAtOrigin();
        frame(kChaseState);
        static_cast<void>(consoleLines());
        standAtOrigin();
        thing_.setLocation({.position = {.z = distance}});
        frame(kChaseState, 0.0F, seconds);
        const bool gave_up = !consoleLines().empty();
        if (gave_up) {
            frame(kChaseState, 0.0F, 19.0F);
            EXPECT_THAT(consoleLines(), IsEmpty());
            frame(kChaseState, 0.0F, 1.1F);
        }
        return gave_up;
    };
    EXPECT_TRUE(gives_up(30.0F, 41.0F));
    EXPECT_FALSE(gives_up(30.0F, 39.0F));
    thing_.carrier = &hero_;
    frame(kChaseState);
    thing_.carrier = nullptr;
    static_cast<void>(consoleLines());
    EXPECT_TRUE(gives_up(3.0F, 10.5F));
    EXPECT_FALSE(gives_up(3.0F, 9.5F));
}

TEST_F(CZombiePickupTest, ItGivesUpOnWhatItCanNoLongerTakeUp) {
    givenZombie();
    givenThing(kClub);
    chaseFarVictim();
    frame(kChaseState);
    static_cast<void>(consoleLines());
    lose(kRightForearm);
    EXPECT_EQ(frame(kChaseState), kChaseState);
    EXPECT_THAT(consoleLines(), ElementsAre(kGivesUp));
    zombie_.getModel().showAllParts();
    frame(kChaseState, 0.0F, 21.0F);
    standAtOrigin();
    frame(kChaseState);
    static_cast<void>(consoleLines());
    thing_.pickup_type = 0;
    EXPECT_EQ(frame(kChaseState), kChaseState);
    EXPECT_THAT(consoleLines(), ElementsAre(kGivesUp));
}

TEST_F(CZombiePickupTest, HoldingSomethingItLooksForNothing) {
    givenZombie();
    givenHolding(kClub);
    CTestThing other{kTestBaseType};
    other.bounds = kClub;
    other.setLocation({.position = {.z = 10.0F}});
    actor_set_.setActors({&other});
    frame(kChaseState);
    EXPECT_THAT(consoleLines(), IsEmpty());
}

class CZombieHoldTest : public CZombiePickupTest {
protected:
    // Where the point in the thing's own space is in the zombie's, in the hand.
    [[nodiscard]] common::CVector3f hold(int hand, const common::CVector3f &point) {
        common::CMatrix3x4f held;
        EXPECT_EQ(zombie_.getCarryObjToBodyXForm(hand, &held), &held);
        return transformVector3x4(point, held);
    }
};

// Four tenths from its end, in the palm, four tenths outward of the hand.
TEST_F(CZombieHoldTest, ItHoldsAThingByItsEnd) {
    constexpr common::CVector3f kGrip{.z = 0.4F};
    constexpr common::CVector3f kOtherEnd{.z = 1.4F};
    givenZombie();
    givenHolding(kClub);
    EXPECT_THAT(hold(1, kGrip), isAt({.x = 1.4F, .y = 2.0F, .z = 1.5F}));
    const common::CVector3f old_end = hold(1, kOtherEnd);
    zombie_.dropCarriedObject(1, nullptr);
    givenZombie({.model = "newzomb3.dfm"});
    givenHolding(kClub);
    EXPECT_THAT(hold(1, kGrip), isAt({.x = 1.4F, .y = 2.0F, .z = 1.5F}));
    EXPECT_THAT(hold(1, kOtherEnd), ::testing::Not(isAt(old_end)));
}

// Given to it by a script, or as saved, by its middle and as it was turned.
TEST_F(CZombieHoldTest, ItHoldsWhatItDidntPickUpByItsMiddle) {
    givenZombie();
    thing_.bounds = kClub;
    zombie_.pickupObjectNow(0, &thing_, 0.0F);
    zombie_.pickupObjectNow(1, &thing_, 0.0F);
    EXPECT_THAT(hold(0, {.z = 2.0F}), isAt({.x = -1.4F, .y = 2.0F, .z = 1.5F}));
    EXPECT_THAT(hold(0, {.z = 3.0F}), isAt({.x = -1.4F, .y = 2.0F, .z = 2.5F}));
    EXPECT_THAT(hold(1, {.z = 2.0F}), isAt({.x = 1.4F, .y = 2.0F, .z = 1.5F}));
}

} // namespace
} // namespace nocturne::core
