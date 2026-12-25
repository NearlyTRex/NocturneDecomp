#include "common/error/fatalerror.h"
#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "common/random/watcomrandom.h"
#include "common/text/textscanner.h"
#include "core/actor/actor.h"
#include "core/actor/actor_functions.h"
#include "core/actor/actorarchive.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/actor/groundtype.h"
#include "core/actor/meleeattacktypes.h"
#include "core/box/boundingbox3d.h"
#include "core/flies/flies.h"
#include "core/game/game.h"
#include "core/platfrm/platform.h"
#include "tests/mocks/common/vector3fequal.h"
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
#include "tests/mocks/core/renderownersstandin.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testclasses.h"
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/sound/mocksfxplayer.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <limits>
#include <numbers>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::_;
using ::testing::Return;
using ::testing::StrEq;
using ::testing::ThrowsMessage;

TEST(CDemonActor, HasVirtualDestructor) {
    static_assert(std::has_virtual_destructor_v<CDemonActor>);
}

TEST(CDemonActor, IsAbstract) {
    static_assert(std::is_abstract_v<CDemonActor>);
}

TEST(CDemonActor, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CDemonActor::setup), void (CDemonActor::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonActor::process), void (CDemonActor::*)(float)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::renderOpaque),
                                 int (CDemonActor::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::renderTransparent),
                                 int (CDemonActor::*)(const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::renderBackground),
                                 void (CDemonActor::*)(int, const SActorRenderOwners &)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::getBoundingBox),
                                 CBoundingBox3D *(CDemonActor::*)(CBoundingBox3D *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::processFootstep),
                                 std::uint32_t (CDemonActor::*)(float)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::processFootstepAtOffset),
                                 std::uint32_t (CDemonActor::*)(const common::CVector3f &, float)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::handleFootstep),
                                 std::uint32_t (CDemonActor::*)(const common::CVector3f &,
                                                                EGroundType, float)>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::playSound), std::uint32_t (CDemonActor::*)(char *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::playAmbientSound),
                                 std::uint32_t (CDemonActor::*)(char *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::playSoundWithDelay),
                                 std::uint32_t (CDemonActor::*)(char *, float)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::playAmbientSoundWithDelay),
                                 std::uint32_t (CDemonActor::*)(char *, float)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::getCollisionType),
                                 ECollisionType (CDemonActor::*)(SCollisionInfo *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::cylinderGroundCheck),
                                 float (CDemonActor::*)(float, common::CVector3f *)>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::getGroundType), EGroundType (CDemonActor::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonActor::getBlockVirtualDirectorFlag),
                                 int (CDemonActor::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonActor::allowBulletHoles), int (CDemonActor::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonActor::updateCollisionData),
                                 void (CDemonActor::*)(CDemonSet &)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::getTargetPoints),
                                 int (CDemonActor::*)(common::CVector3f *)>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::renderTargetPoints), void (CDemonActor::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonActor::isInMotion), int (CDemonActor::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonActor::evaluateTriggerCondition),
                                 float (CDemonActor::*)(CDemonActor *, common::CVector3f *)>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::processActionButton), int (CDemonActor::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonActor::setPositionAndOrientation),
                                 void (CDemonActor::*)(common::CVector3f *, common::CVector3f *)>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::onPickup), void (CDemonActor::*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::shouldIgnoreForTargeting), int (CDemonActor::*)()>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::getAllowedMeleeAttackTypes), int (CDemonActor::*)()>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::processMeleeHit), int (CDemonActor::*)(int)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::fillAttackDamageInfo),
                                 void (CDemonActor::*)(int, SDamageInfo *, CDemonActor *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::playAttackHitEffects),
                                 void (CDemonActor::*)(int, SDamageInfo *, CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::canPickup), int (CDemonActor::*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::pickup), void (CDemonActor::*)(CDemonActor *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::onDropped),
                                 void (CDemonActor::*)(common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::drop),
                                 void (CDemonActor::*)(CDemonActor *, common::CVector3f *)>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::getCarrier), CDemonActor *(CDemonActor::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonActor::getInteractionInfo),
                                 void (CDemonActor::*)(SInteractionInfo *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::startInteraction),
                                 int (CDemonActor::*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::updateInteraction),
                       int (CDemonActor::*)(common::UOrientationVector *, SPlayerInput *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::stopInteraction),
                                 void (CDemonActor::*)(CDemonActor *)>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::spawnFlies), void (CDemonActor::*)(int, float)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::testCylinderCollision),
                                 int (CDemonActor::*)(SCollisionReturnInfo *, float)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::testLineIntersection),
                                 int (CDemonActor::*)(common::CVector3f *, common::CVector3f *,
                                                      common::CVector3f *)>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::onLaserHit), void (CDemonActor::*)(SLaserInfo *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::customRayIntersect),
                                 float (CDemonActor::*)(common::CVector3f *, common::CVector3f *,
                                                        common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::customIntersectCylinderXZ),
                                 void (CDemonActor::*)(SIntersectXZCylinder *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::customGetFloorHeight),
                                 int (CDemonActor::*)(common::CVector3f *, float, float *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::getPathMap), CPathMap *(CDemonActor::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonActor::calculateChecksum),
                                 void (CDemonActor::*)(std::uint32_t *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::getActorType),
                                 const CDemonActorType &(CDemonActor::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::archive), void (CDemonActor::*)(CActorArchive &)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::setupRenderState),
                                 void (CDemonActor::*)(engine::CDemonRenderer &) const>);
    static_assert(std::is_same_v<decltype(&CDemonActor::restoreRenderState),
                                 void (*)(engine::CDemonRenderer &)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::getActorClassName),
                                 std::string_view (CDemonActor::*)() const>);
    static_assert(std::is_same_v<decltype(&CDemonActor::getActorName),
                                 const std::string &(CDemonActor::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::updateOrientationMatrix), void (CDemonActor::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonActor::transformVector),
                                 common::CVector3f *(CDemonActor::*)(common::CVector3f *,
                                                                     common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::inverseTransformVector),
                                 common::CVector3f *(CDemonActor::*)(common::CVector3f *,
                                                                     common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::localToWorldPoint),
                                 common::CVector3f *(CDemonActor::*)(common::CVector3f *,
                                                                     common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CDemonActor::worldToLocalPoint),
                                 common::CVector3f *(CDemonActor::*)(common::CVector3f *,
                                                                     common::CVector3f *)>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::getWorldBoundingBox),
                       CBoundingBox3D (CDemonActor::*)(const SCollisionInfo &, ECollisionType)>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::rayIntersect),
                       std::optional<SActorRayHit> (CDemonActor::*)(
                           const common::CVector3f &, const common::CVector3f &,
                           const CBoundingBox3D &, const SCollisionInfo &, ECollisionType, bool)>);
    static_assert(
        std::is_same_v<decltype(&CDemonActor::load),
                       void (CDemonActor::*)(common::CTextScanner &, const SActorArchiveOwners &)>);
}

TEST(CDemonActor, ItsRecordIsAnAbstractBaseClass) {
    EXPECT_EQ(CDemonActor::kType.class_name, "CDemonActor");
    EXPECT_EQ(CDemonActor::kType.parent_type, nullptr);
    EXPECT_EQ(CDemonActor::kType.factory_func, nullptr);
    EXPECT_EQ(CDemonActor::kType.latest_version, 7);
    EXPECT_EQ(CDemonActor::kType.name_hash, hashClassName("CDemonActor"));
}

TEST(CDemonActor, AnActorIsThereToAimAt) {
    CTestActor actor(kTestBaseType);
    EXPECT_EQ(actor.shouldIgnoreForTargeting(), 0);
}

TEST(CDemonActor, AnActorStartsWithNoName) {
    const CTestActor actor(kTestLeafType);
    EXPECT_EQ(actor.getActorName(), "");
    EXPECT_EQ(actor.getActorClassName(), "CTestLeaf");
}

// The creation fields' defaults, which a file before version 6 leaves.
TEST(CDemonActor, AnActorIsNotCreatedUntilItsEventComes) {
    const CTestActor actor(kTestLeafType);
    EXPECT_EQ(actor.getLifecycleState(), EActorLifecycleState::kNotCreated);
    EXPECT_EQ(actor.getCreateProbability(), 1.0F);
    EXPECT_EQ(actor.getCreateEvent(), "none");
}

TEST(CDemonActor, AnActorIsDrawnAndCollidesUntilToldOtherwise) {
    CTestActor actor(kTestLeafType);
    EXPECT_TRUE(actor.isRenderable());
    EXPECT_FALSE(actor.isCollisionDisabled());
    actor.setRenderable(false);
    actor.setCollisionDisabled(true);
    EXPECT_FALSE(actor.isRenderable());
    EXPECT_TRUE(actor.isCollisionDisabled());
}

class CDemonActorLoadTest : public ::testing::Test {
protected:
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
    ::testing::NiceMock<MockActorLookup> actors_;
    const SActorArchiveOwners owners_{
        .actor_classes = classes_, .actors = actors_, .crt_random = crt_};
};

using CDemonActorSoundTest = CDemonActorLoadTest;

TEST_F(CDemonActorSoundTest, ASoundPlaysWhereTheActorIsAsItStarts) {
    CTestActor actor(kTestLeafType, classes_);
    actor.setLocation({.position = {.x = 1.0F, .y = 2.0F, .z = 3.0F}});
    std::string heard;
    common::CVector3f where;
    EXPECT_CALL(actor_sounds_, playActorSound(&actor, _, _))
        .WillOnce(
            [&](const CDemonActor *, std::string_view name, const common::CVector3f &position) {
                heard = name;
                where = position;
                return 7U;
            });
    std::string name = "creak";
    EXPECT_EQ(actor.playSound(name.data()), 7U);
    EXPECT_EQ(heard, "creak");
    EXPECT_TRUE(common::isSameVector(where, {.x = 1.0F, .y = 2.0F, .z = 3.0F}));
}

TEST_F(CDemonActorSoundTest, AnAmbientSoundFollowsTheActor) {
    CTestActor actor(kTestLeafType, classes_);
    EXPECT_CALL(actor_sounds_,
                playTrackedActorSound(&actor, StrEq("hum"), &actor.getLocation().position))
        .WillOnce(Return(8U));
    std::string name = "hum";
    EXPECT_EQ(actor.playAmbientSound(name.data()), 8U);
}

TEST_F(CDemonActorSoundTest, ADelayedSoundPlaysWhereTheActorIsAsItStarts) {
    CTestActor actor(kTestLeafType, classes_);
    actor.setLocation({.position = {.x = 4.0F}});
    common::CVector3f where;
    EXPECT_CALL(actor_sounds_, playActorPositionalSoundWithDelay(&actor, StrEq("thud"), _, 0.5F))
        .WillOnce(
            [&](const CDemonActor *, std::string_view, const common::CVector3f &position, float) {
                where = position;
                return 9U;
            });
    std::string name = "thud";
    EXPECT_EQ(actor.playSoundWithDelay(name.data(), 0.5F), 9U);
    EXPECT_TRUE(common::isSameVector(where, {.x = 4.0F}));
}

TEST_F(CDemonActorSoundTest, ADelayedAmbientSoundFollowsTheActor) {
    CTestActor actor(kTestLeafType, classes_);
    EXPECT_CALL(actor_sounds_, playTrackedActorSoundWithDelay(&actor, StrEq("drone"),
                                                              &actor.getLocation().position, 0.25F))
        .WillOnce(Return(10U));
    std::string name = "drone";
    EXPECT_EQ(actor.playAmbientSoundWithDelay(name.data(), 0.25F), 10U);
}

TEST_F(CDemonActorSoundTest, AnActorGoingUnbindsItsSounds) {
    std::optional<CTestActor> actor(std::in_place, kTestLeafType, classes_);
    const CDemonActor *gone = &*actor;
    EXPECT_CALL(actor_sounds_, unbindActorSounds(::testing::Ref(*gone)));
    actor.reset();
}

TEST_F(CDemonActorSoundTest, TheFireEffectsForgetAnActorAsItGoes) {
    std::optional<CTestActor> actor(std::in_place, kTestLeafType, classes_);
    const CDemonActor *gone = &*actor;
    EXPECT_CALL(fire_effects_, forgetActor(::testing::Ref(*gone)));
    actor.reset();
}

TEST(CDemonActor, BulletsLeaveNoHolesInOneUnlessItsClassSaysSo) {
    CTestActor actor(kTestLeafType);
    EXPECT_EQ(actor.allowBulletHoles(), 0);
}

// Its class's constructor isn't ported, so it can't have played any.
TEST_F(CDemonActorSoundTest, AnActorMadeWithoutTheClassesUnbindsNothing) {
    EXPECT_CALL(actor_sounds_, unbindActorSounds).Times(0);
    EXPECT_CALL(fire_effects_, forgetActor).Times(0);
    {
        const CTestActor actor(kTestLeafType);
    }
}

TEST(CDemonActor, AnActorMadeWithoutTheClassesCantPlayASound) {
    CTestActor actor(kTestLeafType);
    actor.setActorName("Crate 1");
    std::string name = "creak";
    EXPECT_THAT([&] { static_cast<void>(actor.playSound(name.data())); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("Crate 1 plays no sounds until its constructor is ported")));
}

// The class's fields come between the tags, read by archive().
TEST_F(CDemonActorLoadTest, LoadingReadsTheNameFromTheStartTagAndTheFieldsBetween) {
    CTestActor actor(kTestLeafType);
    std::optional<int> field;
    actor.onArchive([&](CActorArchive &archive) { field = archive.getScanner().scanInteger(); });
    common::CTextScanner scanner(" { ctestleaf \"Door 1\"\n  42\n } CTestLeaf \"DOOR 1\"\nnext");
    actor.load(scanner, owners_);
    EXPECT_EQ(actor.getActorName(), "Door 1");
    EXPECT_EQ(field, 42);
    EXPECT_EQ(scanner.scanWord(), "next");
}

TEST_F(CDemonActorLoadTest, AStartTagForAnotherClassIsFatal) {
    CTestActor actor(kTestLeafType);
    common::CTextScanner scanner("{ CTestOther \"a\"\n} CTestOther \"a\"\n");
    EXPECT_THAT([&] { actor.load(scanner, owners_); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("Start of actor file tag mismatch for class CTestLeaf")));
}

TEST_F(CDemonActorLoadTest, AMissingStartTagIsFatal) {
    CTestActor actor(kTestLeafType);
    common::CTextScanner scanner("CTestLeaf \"a\"\n");
    EXPECT_THROW(actor.load(scanner, owners_), common::CFatalError);
}

TEST_F(CDemonActorLoadTest, ATagWithoutANameLeavesTheActorUnnamed) {
    CTestActor actor(kTestLeafType);
    common::CTextScanner scanner("{ CTestLeaf\n} CTestLeaf \"\"");
    actor.load(scanner, owners_);
    EXPECT_EQ(actor.getActorName(), "");
}

// fscanf's %[^"] fails on nothing, so the read stops at the closing quote, where the end tag is
// then looked for.
TEST_F(CDemonActorLoadTest, AnEmptyQuotedNameIsFatal) {
    CTestActor actor(kTestLeafType);
    common::CTextScanner scanner("{ CTestLeaf \"\"\n} CTestLeaf \"\"");
    EXPECT_THAT([&] { actor.load(scanner, owners_); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("End of actor file tag mismatch for class CTestLeaf name \"\"")));
}

TEST_F(CDemonActorLoadTest, AnEndTagForAnotherClassOrActorIsFatal) {
    for (const std::string_view end : {"} CTestOther \"a\"", "} CTestLeaf \"b\"", "CTestLeaf"}) {
        CTestActor actor(kTestLeafType);
        const std::string text = "{ CTestLeaf \"a\"\n" + std::string(end);
        common::CTextScanner scanner(text);
        EXPECT_THAT([&] { actor.load(scanner, owners_); },
                    ThrowsMessage<common::CFatalError>(
                        StrEq("End of actor file tag mismatch for class CTestLeaf name \"a\"")));
    }
}

TEST(CDemonActor, AnActorKeepsNoPathMap) {
    CTestActor actor(kTestLeafType);
    EXPECT_EQ(actor.CDemonActor::getPathMap(), nullptr);
}

TEST(CDemonActor, SettingUpBringsItsAnglesToWithinPi) {
    CTestActor actor(kTestLeafType);
    actor.setOrientation({.x = 4.0F, .y = -1.0F, .z = -7.0F});
    actor.CDemonActor::setup();
    EXPECT_EQ(actor.getOrientation().x, normalizeAngleToPi(4.0F));
    EXPECT_EQ(actor.getOrientation().y, -1.0F);
    EXPECT_EQ(actor.getOrientation().z, normalizeAngleToPi(-7.0F));
    EXPECT_LT(actor.getOrientation().x, 0.0F);
}

// Turned a quarter about z, x becomes y; a turn after the update isn't taken until the next.
TEST(CDemonActor, ALocalPointIsTurnedAsLastUpdatedThenMovedToTheActor) {
    CTestActor actor(kTestLeafType);
    actor.setLocation({.position = {.x = 1.0F, .y = 2.0F, .z = 3.0F}});
    actor.setOrientation({.z = std::numbers::pi_v<float> / 2.0F});
    actor.updateOrientationMatrix();
    actor.setOrientation({});
    common::CVector3f local{.x = 1.0F};
    common::CVector3f world;
    EXPECT_EQ(actor.localToWorldPoint(&world, &local), &world);
    common::CMatrix3x3f turn;
    turn.buildRotationMatrix({.z = std::numbers::pi_v<float> / 2.0F});
    const common::CVector3f turned = turn.transformVector(local);
    EXPECT_EQ(world.x, turned.x + 1.0F);
    EXPECT_EQ(world.y, turned.y + 2.0F);
    EXPECT_EQ(world.z, turned.z + 3.0F);
    EXPECT_NEAR(std::abs(turned.y), 1.0F, 1e-6F);
}

// An actor met as a cylinder 2 across, from 1 to 3 up, unless the test says otherwise.
class CCylinderActor : public CTestActor {
public:
    CCylinderActor() : CTestActor(kTestLeafType) {
        collision_type = ECollisionType::kCylinder;
    }

    ECollisionType getCollisionType(SCollisionInfo *collision_info) override {
        collision_info->cylinder_bottom_y = 1.0F;
        collision_info->cylinder_top_y = 3.0F;
        collision_info->cylinder_radius = 2.0F;
        return collision_type;
    }

    int test(common::CVector3f point, float tolerance) {
        SCollisionReturnInfo info{.position = point};
        return testCylinderCollision(&info, tolerance);
    }
};

// Tolerance widens the cylinder each way, and its edges are inside.
TEST(CDemonActor, APointWithinReachOfItsCylinderIsInside) {
    CCylinderActor actor;
    EXPECT_EQ(actor.test({.x = 2.5F, .y = 0.5F}, 0.5F), 1);
    EXPECT_EQ(actor.test({.y = 3.5F, .z = -2.5F}, 0.5F), 1);
    EXPECT_EQ(actor.test({.x = 1.5F, .y = 2.0F, .z = 1.5F}, 0.5F), 1);
}

TEST(CDemonActor, APointBelowAboveOrBesideItsCylinderIsOutside) {
    CCylinderActor actor;
    EXPECT_EQ(actor.test({.y = 0.4F}, 0.5F), 0);
    EXPECT_EQ(actor.test({.y = 3.6F}, 0.5F), 0);
    EXPECT_EQ(actor.test({.x = 2.0F, .y = 2.0F, .z = 1.6F}, 0.5F), 0);
    EXPECT_EQ(actor.test({.y = std::numeric_limits<float>::quiet_NaN()}, 0.5F), 0);
}

TEST(CDemonActor, AnActorNotMetAsACylinderHasNoInside) {
    CCylinderActor actor;
    actor.collision_type = ECollisionType::kMesh;
    EXPECT_EQ(actor.test({.y = 2.0F}, 0.5F), 0);
}

TEST(CDemonActor, ALineMeetsAnActorsCylinderWhereItEntersIt) {
    CCylinderActor actor;
    common::CVector3f outside{.x = 6.0F, .y = 2.0F};
    common::CVector3f within{.x = -2.0F, .y = 2.0F};
    common::CVector3f met;
    EXPECT_EQ(actor.testLineIntersection(&outside, &within, &met), 1);
    EXPECT_TRUE(common::isSameVector(met, {.x = 2.0F, .y = 2.0F}));
    EXPECT_EQ(actor.testLineIntersection(&outside, &within, nullptr), 1);
}

TEST(CDemonActor, ALineMissesAnActorBesideItOrNotMetAsACylinder) {
    CCylinderActor actor;
    common::CVector3f outside{.x = 6.0F, .y = 2.0F};
    common::CVector3f beside{.x = 6.0F, .y = 2.0F, .z = 4.0F};
    common::CVector3f within{.y = 2.0F};
    common::CVector3f met;
    EXPECT_EQ(actor.testLineIntersection(&outside, &beside, &met), 0);
    actor.collision_type = ECollisionType::kMesh;
    EXPECT_EQ(actor.testLineIntersection(&outside, &within, &met), 0);
    EXPECT_TRUE(common::isSameVector(met, {}));
}

TEST(CDemonActor, AWorldPointIsMovedFromTheActorThenTurnedBack) {
    CTestActor actor(kTestLeafType);
    actor.setLocation({.position = {.x = 1.0F, .y = 2.0F, .z = 3.0F}});
    actor.setOrientation({.z = std::numbers::pi_v<float> / 2.0F});
    actor.updateOrientationMatrix();
    common::CVector3f world{.x = 1.0F, .y = 3.0F, .z = 3.0F};
    common::CVector3f local;
    EXPECT_EQ(actor.worldToLocalPoint(&local, &world), &local);
    common::CMatrix3x3f turn;
    turn.buildRotationMatrix({.z = std::numbers::pi_v<float> / 2.0F});
    const common::CVector3f expected = turn.transformVectorTranspose({.y = 1.0F});
    EXPECT_TRUE(local.equals(expected));
    EXPECT_NEAR(std::abs(local.x), 1.0F, 1e-6F);
}

// The area is kept; the turn is brought within pi and taken at once.
TEST(CDemonActor, PlacingAnActorMovesAndTurnsIt) {
    CTestActor actor(kTestLeafType);
    actor.setLocation({.position = {}, .area_id = 3});
    common::CVector3f place{.x = 1.0F, .y = 2.0F, .z = 3.0F};
    common::CVector3f turn{.x = 0.5F, .y = 4.0F, .z = -0.25F};
    actor.setPositionAndOrientation(&place, &turn);
    EXPECT_TRUE(common::isSameVector(actor.getLocation().position, place));
    EXPECT_EQ(actor.getLocation().area_id, 3);
    EXPECT_EQ(actor.getOrientation().x, 0.5F);
    EXPECT_EQ(actor.getOrientation().y, normalizeAngleToPi(4.0F));
    EXPECT_EQ(actor.getOrientation().z, -0.25F);
    common::CVector3f local{.x = 1.0F};
    common::CVector3f world;
    actor.localToWorldPoint(&world, &local);
    common::CMatrix3x3f matrix;
    matrix.buildRotationMatrix(actor.getOrientation());
    const common::CVector3f turned = matrix.transformVector(local);
    EXPECT_EQ(world.x, turned.x + 1.0F);
    EXPECT_EQ(world.y, turned.y + 2.0F);
    EXPECT_EQ(world.z, turned.z + 3.0F);
}

TEST(CDemonActor, AnActorWithNoShapeIsAnEightUnitBoxOnItsFeet) {
    CTestActor actor(kTestLeafType);
    CBoundingBox3D box;
    EXPECT_EQ(actor.getBoundingBox(&box), &box);
    EXPECT_THAT(box.min, ::testing::FieldsAre(-4.0F, 0.0F, -4.0F));
    EXPECT_THAT(box.max, ::testing::FieldsAre(4.0F, 8.0F, 4.0F));
}

TEST(CDemonActor, AnActorOfItsOwnIsMetAsItsBoxOnDefaultGround) {
    CTestActor actor(kTestLeafType);
    SCollisionInfo collision_info;
    EXPECT_EQ(actor.CDemonActor::getCollisionType(&collision_info), ECollisionType::kMesh);
    EXPECT_EQ(actor.CDemonActor::getGroundType(), EGroundType::kDefault);
}

TEST(CDemonActor, ACylindersBoxIsItsRadiusAcrossFromItsBottomToItsTop) {
    CTestActor actor(kTestLeafType);
    actor.setLocation({.position = {.x = 1.0F, .y = 2.0F, .z = 3.0F}});
    const SCollisionInfo collision_info{
        .cylinder_bottom_y = 0.5F, .cylinder_top_y = 3.0F, .cylinder_radius = 1.0F};
    const CBoundingBox3D box = actor.getWorldBoundingBox(collision_info, ECollisionType::kCylinder);
    EXPECT_THAT(box.min, ::testing::FieldsAre(0.0F, 2.5F, 2.0F));
    EXPECT_THAT(box.max, ::testing::FieldsAre(2.0F, 5.0F, 4.0F));
}

TEST(CDemonActor, AMeshOrCustomShapesBoxIsItsOwnAboutTheActor) {
    CTestActor actor(kTestLeafType);
    actor.setLocation({.position = {.x = 1.0F, .y = 2.0F, .z = 3.0F}});
    actor.updateOrientationMatrix();
    for (const ECollisionType type : {ECollisionType::kMesh, ECollisionType::kCustom}) {
        const CBoundingBox3D box = actor.getWorldBoundingBox({}, type);
        EXPECT_THAT(box.min, ::testing::FieldsAre(-3.0F, 2.0F, -1.0F));
        EXPECT_THAT(box.max, ::testing::FieldsAre(5.0F, 10.0F, 7.0F));
    }
}

// A quarter turn about z lays the eight-unit box on its side, its height across x.
TEST(CDemonActor, AMeshsBoxIsTurnedWithTheActor) {
    CTestActor actor(kTestLeafType);
    actor.setOrientation({.z = std::numbers::pi_v<float> / 2.0F});
    actor.updateOrientationMatrix();
    const CBoundingBox3D box = actor.getWorldBoundingBox({}, ECollisionType::kMesh);
    EXPECT_NEAR(box.max.x - box.min.x, 8.0F, 1e-5F);
    EXPECT_NEAR(box.max.y - box.min.y, 8.0F, 1e-5F);
    EXPECT_NEAR(std::abs(box.min.y + box.max.y), 0.0F, 1e-5F);
}

TEST(CDemonActor, AnActorMetAsNothingIsPutFarOutOfTheWay) {
    CTestActor actor(kTestLeafType);
    const CBoundingBox3D box = actor.getWorldBoundingBox({}, ECollisionType::kNone);
    EXPECT_THAT(box.min, ::testing::FieldsAre(1e8F, 1e8F, 1e8F));
    EXPECT_THAT(box.max, ::testing::FieldsAre(1e8F, 1e8F, 1e8F));
}

TEST(CDemonActor, AnActorStandsOnNoPlatformAndIsCarriedByNone) {
    CTestActor actor(kTestLeafType);
    EXPECT_EQ(actor.getStandingPlatform(), nullptr);
    EXPECT_THAT(actor.getPlatformPositionDelta(), ::testing::FieldsAre(0.0F, 0.0F, 0.0F));
    actor.setPlatformDeltas({.x = 1.0F, .y = 2.0F, .z = 3.0F}, {.y = 0.5F});
    EXPECT_THAT(actor.getPlatformPositionDelta(), ::testing::FieldsAre(1.0F, 2.0F, 3.0F));
    EXPECT_THAT(actor.getPlatformOrientationDelta(), ::testing::FieldsAre(0.0F, 0.5F, 0.0F));
}

TEST(CDemonActor, AnActorMadeWithoutTheClassesCantLookForItsGround) {
    CTestActor actor(kTestLeafType);
    actor.setActorName("Crate 1");
    EXPECT_THAT([&] { static_cast<void>(actor.cylinderGroundCheck(1.0F, nullptr)); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("Crate 1 is in no set until its constructor is ported")));
}

using CDemonActorGroundTest = CDemonActorLoadTest;

TEST_F(CDemonActorGroundTest, TheGroundIsLookedForUnderTheActorPassingItByAndTheSetIsPutBack) {
    CTestActor actor(kTestLeafType, classes_);
    actor.setLocation({.position = {.x = 1.0F, .y = 2.0F, .z = 3.0F}});
    actor_set_.setGround(-4.0F, nullptr, {.y = 1.0F});
    common::CVector3f normal;
    EXPECT_EQ(actor.cylinderGroundCheck(0.75F, &normal), -4.0F);
    EXPECT_THAT(normal, ::testing::FieldsAre(0.0F, 1.0F, 0.0F));
    ASSERT_EQ(actor_set_.getGroundProbes().size(), 1U);
    EXPECT_THAT(actor_set_.getGroundProbes()[0].position, ::testing::FieldsAre(1.0F, 2.0F, 3.0F));
    EXPECT_EQ(actor_set_.getGroundProbes()[0].radius, 0.75F);
    EXPECT_THAT(actor_set_.getIgnored(), ::testing::ElementsAre(&actor));
    EXPECT_EQ(actor_set_.getCollisionsEnabled(), 1);
    EXPECT_EQ(actor_set_.getRaytraceStateDepth(), 0);
    EXPECT_EQ(actor.getStandingPlatform(), nullptr);
}

TEST_F(CDemonActorGroundTest, AnActorOnAPlatformStandsOnIt) {
    CTestActor actor(kTestLeafType, classes_);
    CPlatform platform{classes_};
    actor_set_.setGround(1.0F, &platform, {.y = 1.0F});
    static_cast<void>(actor.cylinderGroundCheck(0.75F, nullptr));
    EXPECT_EQ(actor.getStandingPlatform(), &platform);
}

TEST_F(CDemonActorGroundTest, AnActorOnAnotherActorStandsOnNoPlatform) {
    CTestActor actor(kTestLeafType, classes_);
    CTestActor crate(kTestLeafType, classes_);
    actor_set_.setGround(1.0F, &crate, {.y = 1.0F});
    static_cast<void>(actor.cylinderGroundCheck(0.75F, nullptr));
    EXPECT_EQ(actor.getStandingPlatform(), nullptr);
}

using CDemonActorFootstepTest = CDemonActorLoadTest;

// A step's sound, as its name and where it plays.
struct SHeardStep {
    std::string name;
    common::CVector3f position;
};

// The set's ground under the actor is wood; the step is heard and played as handle 9.
TEST_F(CDemonActorFootstepTest, AStepSoundsOnTheGroundUnderTheActor) {
    CTestActor actor(kTestLeafType, classes_);
    actor.setLocation({.position = {.x = 1.0F, .y = 2.0F, .z = 3.0F}});
    actor_set_.setProbeResults({{.height = 0.0F, .ground_type = 7}});
    SHeardStep heard;
    EXPECT_CALL(actor_sounds_, playActorSound(&actor, _, _))
        .WillOnce([&](const CDemonActor *, std::string_view name, const common::CVector3f &at) {
            heard = {.name = std::string(name), .position = at};
            return 9U;
        });
    EXPECT_EQ(actor.processFootstep(1.7F), 9U);
    EXPECT_EQ(heard.name, "footstep-str-!-wd-?.wav @ 1.700000");
    EXPECT_THAT(heard.position, ::testing::FieldsAre(1.0F, 2.0F, 3.0F));
    ASSERT_EQ(actor_set_.getGroundProbes().size(), 1U);
    EXPECT_EQ(actor_set_.getGroundProbes()[0].radius, 0.0F);
    EXPECT_THAT(actor_set_.getIgnored(), ::testing::IsEmpty());
    EXPECT_EQ(actor_set_.getInits(), 1);
}

// Within 100 of the camera it is heard; past that it isn't looked for.
TEST_F(CDemonActorFootstepTest, AStepFurtherThanAHundredFromTheCameraIsntHeard) {
    CTestActor actor(kTestLeafType, classes_);
    EXPECT_CALL(actor_sounds_, playActorSound).WillOnce(Return(4U));
    actor_set_.setCameraPosition({.x = 100.0F});
    EXPECT_EQ(actor.processFootstep(1.0F), 4U);
    actor_set_.setCameraPosition({.y = 100.5F});
    EXPECT_EQ(actor.processFootstep(1.0F), 0U);
    EXPECT_EQ(actor.processFootstepAtOffset({}, 1.0F), 0U);
    EXPECT_EQ(actor.handleFootstep({}, EGroundType::kDirt, 1.0F), 0U);
    EXPECT_EQ(actor_set_.getGroundProbes().size(), 1U);
}

// The point is in the actor's frame; its ground counts unless it is more than a unit below the
// actor's, when the actor's does.
TEST_F(CDemonActorFootstepTest, AStepAtAPointSoundsOnItsGroundUnlessThatIsFarBelow) {
    CTestActor actor(kTestLeafType, classes_);
    actor.setLocation({.position = {.x = 10.0F}});
    actor.setOrientation({.y = std::numbers::pi_v<float>});
    actor.updateOrientationMatrix();
    std::vector<SHeardStep> heard;
    EXPECT_CALL(actor_sounds_, playActorSound(&actor, _, _))
        .Times(2)
        .WillRepeatedly(
            [&](const CDemonActor *, std::string_view name, const common::CVector3f &at) {
                heard.push_back({.name = std::string(name), .position = at});
                return 1U;
            });
    actor_set_.setProbeResults({{.height = -1.0F, .ground_type = 3},
                                {.height = 0.0F, .ground_type = 7},
                                {.height = -1.5F, .ground_type = 3},
                                {.height = 0.0F, .ground_type = 7}});
    EXPECT_EQ(actor.processFootstepAtOffset({.x = 1.0F, .z = 2.0F}, 1.0F), 1U);
    EXPECT_EQ(actor.processFootstepAtOffset({.x = 1.0F, .z = 2.0F}, 1.0F), 1U);
    ASSERT_EQ(heard.size(), 2U);
    EXPECT_EQ(heard[0].name, "footstep-str-!-dt-?.wav @ 1.000000");
    EXPECT_EQ(heard[1].name, "footstep-str-!-wd-?.wav @ 1.000000");
    EXPECT_NEAR(heard[0].position.x, 9.0F, 1e-5F);
    EXPECT_NEAR(heard[0].position.z, -2.0F, 1e-5F);
    ASSERT_EQ(actor_set_.getGroundProbes().size(), 4U);
    EXPECT_NEAR(actor_set_.getGroundProbes()[0].position.x, 9.0F, 1e-5F);
    EXPECT_THAT(actor_set_.getGroundProbes()[1].position, ::testing::FieldsAre(10.0F, 0.0F, 0.0F));
    EXPECT_EQ(actor_set_.getInits(), 2);
}

TEST(CDemonActor, AnActorOfItsOwnDrawsNothingOpaqueOrTinted) {
    CTestActor actor(kTestLeafType);
    const CRenderOwnersStandIn owners;
    EXPECT_EQ(actor.renderOpaque(owners.get()), 0);
    EXPECT_EQ(actor.renderTransparent(owners.get()), 0);
}

TEST(CDemonActor, AnActorOfItsOwnStaysPutThroughAFrame) {
    CTestActor actor(kTestLeafType);
    actor.setOrientation({.x = 0.5F, .y = 1.0F, .z = 1.5F});
    actor.process(0.1F);
    EXPECT_THAT(actor.getOrientation(), ::testing::FieldsAre(0.5F, 1.0F, 1.5F));
    EXPECT_THAT(actor.getLocation().position, ::testing::FieldsAre(0.0F, 0.0F, 0.0F));
}

TEST(CDemonActor, AnActorOfItsOwnCantBePickedUp) {
    CTestActor actor(kTestLeafType);
    CTestActor picker(kTestLeafType);
    EXPECT_EQ(actor.canPickup(&picker), 0);
}

TEST(CDemonActor, AnActorOfItsOwnIsNeverInMotion) {
    CTestActor actor(kTestLeafType);
    EXPECT_EQ(actor.isInMotion(), 0);
}

// The attacks a hero can make with an actor of the given size, its box's corner at the origin.
int attacksWithActorOfSize(float width, float height, float length) {
    CTestActor actor(kTestLeafType);
    actor.bounds = CBoundingBox3D{.min = {}, .max = {.x = width, .y = height, .z = length}};
    return actor.getAllowedMeleeAttackTypes();
}

TEST(CDemonActor, AnActorTwoToSixUnitsLongAndUnderAUnitAcrossIsSwung) {
    EXPECT_EQ(attacksWithActorOfSize(0.5F, 0.5F, 4.0F), kSwingAttack);
    EXPECT_EQ(attacksWithActorOfSize(0.9F, 0.9F, 5.9F), kSwingAttack);
}

TEST(CDemonActor, AnActorOneToTwoUnitsLongAndUnderAUnitAcrossIsHeldOut) {
    EXPECT_EQ(attacksWithActorOfSize(0.5F, 0.5F, 1.5F), kHeldOutAttack);
    EXPECT_EQ(attacksWithActorOfSize(0.5F, 0.8F, 1.1F), kHeldOutAttack);
}

// Exactly 2 is neither swung nor held out; 1 and 6 likewise fall outside.
TEST(CDemonActor, AnActorAtTheEdgeOfALengthIsNeither) {
    EXPECT_EQ(attacksWithActorOfSize(0.5F, 0.5F, 2.0F), 0);
    EXPECT_EQ(attacksWithActorOfSize(0.5F, 0.5F, 1.0F), 0);
    EXPECT_EQ(attacksWithActorOfSize(0.5F, 0.5F, 6.0F), 0);
}

TEST(CDemonActor, AnActorAUnitAcrossOrNotLongestAlongZCantBeAttackedWith) {
    EXPECT_EQ(attacksWithActorOfSize(1.0F, 0.5F, 4.0F), 0);
    EXPECT_EQ(attacksWithActorOfSize(0.5F, 1.0F, 4.0F), 0);
    EXPECT_EQ(attacksWithActorOfSize(0.5F, 0.5F, 0.5F), 0);
    EXPECT_EQ(attacksWithActorOfSize(0.8F, 0.5F, 0.6F), 0);
    EXPECT_EQ(attacksWithActorOfSize(0.5F, 0.8F, 0.6F), 0);
}

// The original's comparisons all fail for a NaN extent.
TEST(CDemonActor, AnActorOfNoSizeAtAllCantBeAttackedWith) {
    const float nan = std::numeric_limits<float>::quiet_NaN();
    EXPECT_EQ(attacksWithActorOfSize(nan, 0.5F, 4.0F), 0);
    EXPECT_EQ(attacksWithActorOfSize(0.5F, nan, 4.0F), 0);
    EXPECT_EQ(attacksWithActorOfSize(0.5F, 0.5F, nan), 0);
}

TEST(CDemonActor, AnActorWithNoShapeIsTooBigToAttackWith) {
    CTestActor actor(kTestLeafType);
    EXPECT_EQ(actor.getAllowedMeleeAttackTypes(), 0);
}

// Picked up, dropped and picked up again, an actor of its own is carried by no one throughout.
TEST(CDemonActor, AnActorOfItsOwnIsNeverCarried) {
    CTestActor actor(kTestLeafType);
    CTestActor carrier(kTestLeafType);
    common::CVector3f velocity{.x = 1.0F, .y = 2.0F, .z = 3.0F};
    const common::CVector3f was = actor.getLocation().position;
    actor.pickup(&carrier);
    actor.onPickup(&carrier);
    EXPECT_EQ(actor.getCarrier(), nullptr);
    actor.onDropped(&velocity);
    EXPECT_EQ(actor.getCarrier(), nullptr);
    EXPECT_TRUE(common::isSameVector(actor.getLocation().position, was));
}

TEST(CDemonActor, AnActorHasNoPointsToAimAtOfItsOwn) {
    CTestActor actor(kTestLeafType);
    std::array<common::CVector3f, 10> points{};
    EXPECT_EQ(actor.getTargetPoints(points.data()), 0);
}

TEST(CDemonActor, FliesComeToAnActorThatHasNone) {
    CTestClasses classes;
    CTestActor actor(kTestLeafType, classes.get());
    EXPECT_CALL(classes.getGoreEffects(), spawnFliesOnActor(::testing::Ref(actor), 50, 25.0F));
    actor.spawnFlies(50, 25.0F);
    CFlies flies(classes.get());
    flies.gatherAbout(actor, 50, 25.0F);
    classes.getSet().setActors({&actor, &flies});
    actor.spawnFlies(50, 25.0F);
}

TEST(CDemonActor, ABlowWithAnActorCutsForFive) {
    CTestActor actor(kTestLeafType);
    SDamageInfo blow;
    actor.fillAttackDamageInfo(0, &blow, nullptr);
    EXPECT_EQ(blow.damage_amount, 5.0F);
    EXPECT_EQ(blow.damage_type, EDamageType::kAttackBlade);
    EXPECT_EQ(blow.dismember_prob, 0.2F);
    EXPECT_EQ(blow.gore_multiplier, 0.4F);
    EXPECT_EQ(blow.attacker, &actor);
    EXPECT_EQ(blow.wielder, nullptr);
}

// So the action button is never given to one.
TEST(CDemonActor, AnActorDoesntAnswerTheActionButton) {
    CTestActor actor(kTestLeafType);
    common::CVector3f at;
    EXPECT_EQ(actor.evaluateTriggerCondition(&actor, &at), -1.0F);
    EXPECT_THAT([&] { static_cast<void>(actor.processActionButton()); },
                ThrowsMessage<common::CFatalError>(
                    StrEq("CDemonActor::processActionButton - should never be called for this base "
                          "class!")));
}

// Each quits, naming itself, until its function is ported.
TEST(CDemonActor, TheFunctionsNotPortedYetQuit) {
    CTestActor actor(kTestLeafType);
    const std::vector<std::pair<std::string_view, std::function<void()>>> calls = {
        {"getBlockVirtualDirectorFlag",
         [&] { static_cast<void>(actor.getBlockVirtualDirectorFlag()); }},
        {"renderTargetPoints", [&] { actor.renderTargetPoints(); }},
        {"processMeleeHit", [&] { static_cast<void>(actor.processMeleeHit(0)); }},
        {"playAttackHitEffects", [&] { actor.playAttackHitEffects(0, nullptr, nullptr); }},
        {"drop", [&] { actor.drop(nullptr, nullptr); }},
        {"getInteractionInfo", [&] { actor.getInteractionInfo(nullptr); }},
        {"startInteraction", [&] { static_cast<void>(actor.startInteraction(nullptr)); }},
        {"updateInteraction",
         [&] { static_cast<void>(actor.updateInteraction(nullptr, nullptr)); }},
        {"stopInteraction", [&] { actor.stopInteraction(nullptr); }},
        {"onLaserHit", [&] { actor.onLaserHit(nullptr); }},
        {"customIntersectCylinderXZ", [&] { actor.customIntersectCylinderXZ(nullptr); }},
        {"customGetFloorHeight",
         [&] { static_cast<void>(actor.customGetFloorHeight(nullptr, 0.0F, nullptr)); }},
        {"calculateChecksum", [&] { actor.calculateChecksum(nullptr); }},
    };
    EXPECT_EQ(calls.size(), 13U);
    for (const auto &[name, call] : calls) {
        EXPECT_THAT(call, ThrowsMessage<common::CFatalError>(
                              StrEq("CDemonActor::" + std::string(name) + " is not ported yet")));
    }
}

} // namespace
} // namespace nocturne::core
