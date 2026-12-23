#include "common/math/vector3f.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/boxactor/boxpickuptype.h"
#include "core/charactr/character.h"
#include "core/door/door.h"
#include "core/enemy/enemy.h"
#include "core/game/automap.h"
#include "core/hero/hero.h"
#include "core/location.h"
#include "core/npc/npc.h"
#include "engine/2d/2d.h"
#include "engine/package/gamecontent.h"
#include "tests/mocks/core/geofile.h"
#include "tests/mocks/core/setfilefixture.h"
#include "tests/mocks/core/testactor.h"
#include "tests/mocks/core/testfieldsarchive.h"
#include "tests/mocks/core/testhero.h"
#include "tests/mocks/engine/fontsheet.h"
#include "tests/mocks/engine/memoryscreen.h"
#include "tests/mocks/engine/mockrawinput.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstdint>
#include <format>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

using ::testing::NiceMock;

constexpr std::string_view kGeometry = "set.geo";
// A square screen, its map window 4 pixels in, over a grid 32 wide, so that a unit is a pixel at
// zoom 1 and a world point x, z is on the screen at x + 8, 32 - z.
constexpr int kSize = 40;
constexpr int kOffset = 8;
constexpr int kTop = 32;

// The palette's entries the map's colours are.
enum EColour : std::uint8_t {
    kBlack,
    kPlayer,
    kHalo,
    kCore,
    kWall,
    kDimWall,
    kOpenDoor,
    kFreeDoor,
    kOneWayDoor,
    kLockedDoor,
    kItem,
    kChest,
    kEnemy,
    kFriend,
    kStranger,
    kRemains,
};

// Each entry's 0xRRGGBB, with nothing else close to them.
constexpr std::array<int, 16> kRgb{0x000000, 0xff0000, 0x00ff00, 0xffffff, 0x0000ff, 0x000080,
                                   0xffff00, 0x00ffff, 0xff00ff, 0x800000, 0x008000, 0x808000,
                                   0x008080, 0x800080, 0x808080, 0x4040c0};

constexpr int rgb(EColour colour) {
    return kRgb.at(colour);
}

std::string palette() {
    std::vector<std::uint8_t> levels;
    for (const int colour : kRgb) {
        for (const int shift : {16, 8, 0}) {
            levels.push_back(static_cast<std::uint8_t>(colour >> shift));
        }
    }
    return engine::makePalette(levels);
}

// What remains of something, a pickup with a marker of its own class.
constexpr CDemonActorType kRemainsType = makeActorType("CRemains", nullptr, nullptr, 1);

// A wall across x from x0 to x1 at z, from the floor to y1.
SGeoCube wall(float x0, float x1, float z, float y1) {
    SGeoCube cube;
    cube.vertices = {
        {.x = x0, .y = 0, .z = z}, {.x = x1, .y = 0, .z = z}, {.x = x0, .y = y1, .z = z}};
    cube.vertex_count = 3;
    cube.triangles.push_back({.indices = {0, 1, 2},
                              .normal = {.x = 0, .y = 0, .z = 1},
                              .plane_distance = -z,
                              .dominant_axis = 2,
                              .ground_type = 0});
    cube.triangle_count = 1;
    return cube;
}

// A character of the class given, whose own fields are CCharacter's.
class CMarkedCharacter : public CCharacter {
public:
    CMarkedCharacter(CActor &classes, const CDemonActorType &type)
        : CCharacter(classes), type_(type) {}

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return type_;
    }

private:
    const CDemonActorType &type_;
};

// An actor of the class given that the hero could pick up as the test says.
class CPickup : public CTestActor {
public:
    CPickup(const CDemonActorType &type, EBoxPickupType kind) : CTestActor(type), kind_(kind) {}

    int canPickup(CDemonActor * /*picker*/) override {
        return std::to_underlying(kind_);
    }

private:
    EBoxPickupType kind_;
};

// The map over four cubes along x, 8 wide, the first three seen from x 4. The second holds a wall
// at z 16 that hides z 22 from the hero, and the fourth a wall that leaves the map incomplete. The
// hero stands at 12, 2, 12, the middle of the screen.
class CAutomapMarkersTest : public CSetFileFixture {
protected:
    CAutomapMarkersTest() {
        set_parts_.content.automap = engine::SAutomap{};
        set_parts_.content.automap->reveal_radius = 8.0;
        set_parts_.content.automap->completion_percent = 100;
        set_parts_.content.automap->zoom_max = 2.0;
        engine::SAutomapLook look;
        look.margin = 4;
        look.halo_colour = rgb(kHalo);
        look.halo_radius = 3;
        look.player_colour = rgb(kPlayer);
        look.player_radius = 2;
        look.core_colour = rgb(kCore);
        look.core_radius = 1;
        look.ground_colours.fill(rgb(kWall));
        look.ring_halo = 1;
        look.doors = {.radius = 1,
                      .open_colour = rgb(kOpenDoor),
                      .free_colour = rgb(kFreeDoor),
                      .one_way_colour = rgb(kOneWayDoor),
                      .locked_colour = rgb(kLockedDoor)};
        look.pickups = {.item_colour = rgb(kItem),
                        .item_radius = 1,
                        .chest_colour = rgb(kChest),
                        .chest_radius = 1};
        look.markers = {{.class_name = "CEnemy",
                         .shape = engine::EAutomapShape::kDisc,
                         .colour = rgb(kEnemy),
                         .radius = 1},
                        {.class_name = "CHero",
                         .shape = engine::EAutomapShape::kRing,
                         .colour = rgb(kFriend),
                         .radius = 1},
                        {.class_name = "CNPC",
                         .shape = engine::EAutomapShape::kDisc,
                         .colour = rgb(kStranger),
                         .radius = 1},
                        {.class_name = "CRemains",
                         .shape = engine::EAutomapShape::kCross,
                         .colour = rgb(kRemains),
                         .radius = 1}};
        set_parts_.content.automap_look = look;
        givenFile("art\\map.act", palette());
        two_d_map_.loadPaletteFile("map.act");
        two_d_map_.setupViewportAndClipping(0, 0, kSize - 1, kSize - 1);
        givenFile("data\\set.geo", geoFile(4, {.x = 4, .y = 1, .z = 1},
                                           {{}, wall(4, 20, 16, 20), {}, wall(24, 32, 20, 4)},
                                           {.x = 32.0F, .y = 16.0F, .z = 24.0F}));
        EXPECT_TRUE(set_parts_.raytrace.loadAndSyncWithGeoFile(kGeometry));
        automap_.reset(kGeometry);
        automap_.reveal({.x = 4.0F, .y = 2.0F, .z = 12.0F}, set_);
        place(hero_, 12, 12);
    }

    // At x, z on the ground, or y above it.
    static void place(CDemonActor &actor, float x, float z, float y = 2.0F) {
        actor.setLocation({.position = {.x = x, .y = y, .z = z}, .area_id = 0});
    }

    CDoor &door(float x, float z, int state, int key_mask = 0, int sides = 3) {
        auto made = std::make_unique<CDoor>(set_parts_.classes.get());
        const std::string fields = std::format(
            "\t\"door.kfm\"\n\t2\n\t0\n\t{}\n\t1\n\t\"Open\"\n\t\"Close\"\n\t\"open.wav\"\n"
            "\t\"shut.wav\"\n\t{}\n\t0,0,0\n\t0,0,0\n\t0\n\t2\n\t3\n\t4\n\t7\n\t\"Opened\"\n"
            "\t\"Closed\"\n\t0\n\t{{\n\t\t1\n\t\t\"@unlocked\" => \"OpenIt\"\n\t}}\n\t0\n\t1\n"
            "\t{}\n\t0\n\t\"rattle.wav\"\n",
            state, key_mask, sides);
        CTestFieldsArchive archive(*made, CDoor::kType, 11, fields);
        made->archive(archive.get());
        place(*made, x, z);
        return add(std::move(made));
    }

    CMarkedCharacter &character(const CDemonActorType &type, float x, float z) {
        auto made = std::make_unique<CMarkedCharacter>(set_parts_.classes.get(), type);
        // Facing +z, up the screen.
        made->updateOrientationMatrix();
        place(*made, x, z);
        return add(std::move(made));
    }

    // Read with no hit points, where it stood.
    static void kill(CCharacter &character) {
        const CLocation location = character.getLocation();
        CTestFieldsArchive archive(character, CCharacter::kType, 1, "0\n");
        character.archive(archive.get());
        character.setLocation(location);
    }

    CPickup &pickup(EBoxPickupType kind, float x, float z,
                    const CDemonActorType &type = kTestBaseType) {
        auto made = std::make_unique<CPickup>(type, kind);
        place(*made, x, z);
        return add(std::move(made));
    }

    CTestHero &mate(float x, float z) {
        auto made = std::make_unique<CTestHero>(set_parts_.classes.get());
        place(*made, x, z);
        CTestHero &hero = *made;
        owned_.push_back(std::move(made));
        party_.push_back(&hero);
        return hero;
    }

    template <typename T>
    T &add(std::unique_ptr<T> made) {
        T &actor = *made;
        actors_.push_back(&actor);
        owned_.push_back(std::move(made));
        return actor;
    }

    // The screen opened at the zoom and drawn.
    void render(int zoom_percent = 100) {
        int zoom = zoom_percent;
        automap_.process({.map = true}, false, hero_.getLocation().position, 0.0F, zoom);
        two_d_map_.fillRectColor(0, 0, kSize - 1, kSize - 1, kBlack);
        std::vector<CHero *> party = party_;
        party.insert(party.begin(), &hero_);
        automap_.render(two_d_map_, SAutomapView{.set = set_,
                                                 .width = kSize,
                                                 .height = kSize,
                                                 .position = hero_.getLocation().position,
                                                 .forward = {.x = 0, .y = 0, .z = 1},
                                                 .hero = &hero_,
                                                 .actors = actors_,
                                                 .party = std::move(party)});
    }

    // What the screen shows at world x, z at zoom 1.
    [[nodiscard]] int at(float x, float z) const {
        return static_cast<int>(
            screen_map_.pixel(static_cast<int>(x) + kOffset, kTop - static_cast<int>(z)));
    }

    engine::CMemoryScreen screen_map_{kSize, kSize, 8};
    NiceMock<engine::MockRawInput> raw_input_map_;
    engine::C2d two_d_map_{dosio_, screen_map_, raw_input_map_};
    CAutomap &automap_ = set_parts_.automap;
    CTestHero hero_{set_parts_.classes.get()};
    std::vector<std::unique_ptr<CDemonActor>> owned_;
    std::vector<CDemonActor *> actors_;
    std::vector<CHero *> party_;
};

// A door locked from both sides, or by a key the hero hasn't, is red.
TEST_F(CAutomapMarkersTest, ADoorSeenIsABoxColouredByWhetherTheHeroMayOpenIt) {
    door(2, 4, 2);
    door(6, 4, 0);
    door(10, 4, 0, 0, 1);
    door(14, 4, 0, 0, 0);
    door(18, 4, 0, 4);
    render();
    EXPECT_EQ(at(2, 4), kOpenDoor);
    EXPECT_EQ(at(1, 3), kOpenDoor);
    EXPECT_EQ(at(6, 4), kFreeDoor);
    EXPECT_EQ(at(10, 4), kOneWayDoor);
    EXPECT_EQ(at(14, 4), kLockedDoor);
    EXPECT_EQ(at(18, 4), kLockedDoor);
}

TEST_F(CAutomapMarkersTest, OnlyTheDoorsSeenAndOnTheHerosStoreyShow) {
    door(26, 4, 2);
    CDoor &upstairs = door(6, 4, 2);
    place(upstairs, 6, 4, 20.0F);
    CDoor &downstairs = door(10, 4, 2);
    place(downstairs, 10, 4, -1.0F);
    render();
    EXPECT_EQ(at(26, 4), kBlack);
    EXPECT_EQ(at(6, 4), kBlack);
    EXPECT_EQ(at(10, 4), kBlack);
}

// Zoomed in twice, the window shows x and z from 4 to 20, at 2x - 4, 44 - 2z; a marker's centre
// past its edge leaves the edge untouched.
TEST_F(CAutomapMarkersTest, AMarkerCentredPastTheWindowsEdgeIsntDrawn) {
    door(3.5F, 12, 2);
    door(20, 12, 2);
    door(12, 20.5F, 2);
    door(12, 4, 2);
    render(200);
    EXPECT_EQ(screen_map_.pixel(4, 20), kBlack);
    EXPECT_EQ(screen_map_.pixel(35, 20), kBlack);
    EXPECT_EQ(screen_map_.pixel(20, 4), kBlack);
    EXPECT_EQ(screen_map_.pixel(20, 35), kBlack);
}

// Something to search is a chest, its middle row dark; to take, a diamond, its corners left out.
TEST_F(CAutomapMarkersTest, WhatTheHeroCouldTakeIsAChestOrADiamond) {
    pickup(EBoxPickupType::kRummage, 2, 4);
    pickup(EBoxPickupType::kInventory, 6, 4);
    pickup(EBoxPickupType::kCarry, 10, 4);
    pickup(EBoxPickupType::kHeavy, 14, 4);
    pickup(EBoxPickupType::kCant, 18, 4);
    pickup(EBoxPickupType::kInventory, 26, 4);
    render();
    EXPECT_EQ(at(2, 4), kHalo);
    EXPECT_EQ(at(2, 5), kChest);
    EXPECT_EQ(at(6, 4), kItem);
    EXPECT_EQ(at(5, 5), kBlack);
    EXPECT_EQ(at(10, 5), kItem);
    EXPECT_EQ(at(14, 4), kBlack);
    EXPECT_EQ(at(18, 4), kBlack);
    EXPECT_EQ(at(26, 4), kBlack);
}

TEST_F(CAutomapMarkersTest, APickupOfAClassWithAMarkerDrawsWithIt) {
    pickup(EBoxPickupType::kCarry, 6, 4, kRemainsType);
    pickup(EBoxPickupType::kCarry, 10, 4, kRemainsType);
    place(*actors_.back(), 10, 4, 20.0F);
    render();
    EXPECT_EQ(at(5, 5), kRemains);
    EXPECT_EQ(at(6, 5), kBlack);
    EXPECT_EQ(at(10, 4), kBlack);
}

// Its pointer, the way it faces, reaches past it.
TEST_F(CAutomapMarkersTest, ALivingCharacterSeenIsItsClasssMarkerPointingTheWayItFaces) {
    character(CNPC::kType, 6, 4);
    render();
    EXPECT_EQ(at(6, 4), kStranger);
    EXPECT_EQ(at(6, 5), kStranger);
    EXPECT_EQ(at(6, 3), kBlack);
}

TEST_F(CAutomapMarkersTest, TheDeadUnseenAndThoseOfClassesWithoutAMarkerDontShow) {
    kill(character(CNPC::kType, 6, 4));
    character(CNPC::kType, 26, 4);
    character(CCharacter::kType, 10, 4);
    CMarkedCharacter &upstairs = character(CNPC::kType, 14, 4);
    place(upstairs, 14, 4, 20.0F);
    render();
    EXPECT_EQ(at(6, 4), kBlack);
    EXPECT_EQ(at(26, 4), kBlack);
    EXPECT_EQ(at(10, 4), kBlack);
    EXPECT_EQ(at(14, 4), kBlack);
}

// Behind the wall, an enemy is hidden where anyone else shows, as its room was seen.
TEST_F(CAutomapMarkersTest, AnEnemyShowsOnlyWhileInSight) {
    character(CEnemy::kType, 8, 4);
    character(CEnemy::kType, 8, 22);
    character(CNPC::kType, 16, 22);
    kill(character(CEnemy::kType, 16, 4));
    render();
    EXPECT_EQ(at(8, 4), kEnemy);
    EXPECT_EQ(at(8, 22), kBlack);
    EXPECT_EQ(at(16, 22), kStranger);
    EXPECT_EQ(at(16, 4), kBlack);
}

// Another hero is a ring; the hero's own marker is drawn apart, over everything.
TEST_F(CAutomapMarkersTest, APartyHeroOutsideTheSetsActorsIsDrawnAfterThem) {
    mate(6, 4);
    party_.push_back(nullptr);
    actors_.push_back(nullptr);
    actors_.push_back(&hero_);
    render();
    EXPECT_EQ(at(6, 4), kFriend);
    EXPECT_EQ(at(8, 4), kHalo);
}

// Drawn among the set's actors, a party hero is under those after it, and isn't drawn again.
TEST_F(CAutomapMarkersTest, APartyHeroAmongTheSetsActorsIsDrawnInItsPlace) {
    actors_.push_back(&mate(6, 4));
    character(CNPC::kType, 7, 4);
    render();
    EXPECT_EQ(at(6, 4), kStranger);
}

TEST_F(CAutomapMarkersTest, APlaceIsSeenInACubeSeenAndNowhereOutsideTheGrid) {
    EXPECT_TRUE(automap_.isSeen({.x = 20, .y = 2, .z = 12}));
    EXPECT_FALSE(automap_.isSeen({.x = 28, .y = 2, .z = 12}));
    for (const common::CVector3f &outside :
         {common::CVector3f{.x = -9, .y = 2, .z = 12}, common::CVector3f{.x = 33, .y = 2, .z = 12},
          common::CVector3f{.x = 4, .y = -17, .z = 12}, common::CVector3f{.x = 4, .y = 17, .z = 12},
          common::CVector3f{.x = 4, .y = 2, .z = -25},
          common::CVector3f{.x = 4, .y = 2, .z = 25}}) {
        EXPECT_FALSE(automap_.isSeen(outside));
    }
}

TEST_F(CAutomapMarkersTest, CompleteTheMapShowsEverywhere) {
    automap_.reveal({.x = 28.0F, .y = 2.0F, .z = 12.0F}, set_);
    EXPECT_TRUE(automap_.isSeen({.x = -100, .y = 2, .z = 12}));
}

// The wall at z 16 hides a character's chest from the eye, unless it stands within the pullback.
TEST_F(CAutomapMarkersTest, ACharacterIsInSightUnlessTheGeometryHidesIt) {
    const common::CVector3f eye{.x = 12, .y = 7, .z = 12};
    EXPECT_TRUE(automap_.isInSight(eye, {.x = 12, .y = 2, .z = 4}, set_));
    EXPECT_FALSE(automap_.isInSight(eye, {.x = 12, .y = 2, .z = 22}, set_));
    EXPECT_TRUE(automap_.isInSight({.x = 12, .y = 7, .z = 15}, {.x = 12, .y = 2, .z = 17}, set_));
}

// A shut door stands between as a wall does.
TEST_F(CAutomapMarkersTest, ACharacterBehindAnotherActorIsntInSight) {
    CTestActor between(kTestBaseType);
    between.collision_type = ECollisionType::kMesh;
    between.bounds = {.min = {.x = -4, .y = 0, .z = -0.25F}, .max = {.x = 4, .y = 10, .z = 0.25F}};
    between.updateOrientationMatrix();
    place(between, 12, 10);
    set_.setActors({&between});
    set_.buildCollidableActorList();
    const common::CVector3f eye{.x = 12, .y = 7, .z = 12};
    EXPECT_FALSE(automap_.isInSight(eye, {.x = 12, .y = 2, .z = 4}, set_));
    EXPECT_TRUE(automap_.isInSight(eye, {.x = 4, .y = 2, .z = 12}, set_));
}

} // namespace
} // namespace nocturne::core
