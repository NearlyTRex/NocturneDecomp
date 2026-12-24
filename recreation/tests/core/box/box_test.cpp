#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "common/text/textscanner.h"
#include "core/box/box.h"
#include "core/dtrace/raygeometry.h"
#include "tests/mocks/core/floorgeometry.h"

#include <gtest/gtest.h>

#include <array>
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <format>
#include <numbers>
#include <string>
#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CBox, IsConcrete) {
    static_assert(!std::is_abstract_v<CBox>);
}

TEST(CBox, Constructors) {
    static_assert(std::is_constructible_v<CBox>);
}

TEST(CBox, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CBox::setupCorners),
                                 void (CBox::*)(common::CVector3f *, common::CVector3f *,
                                                common::CVector3f *, float)>);
    static_assert(
        std::is_same_v<decltype(&CBox::process), void (CBox::*)(float, const IRayGeometry &)>);
    static_assert(
        std::is_same_v<decltype(&CBox::loadFromFile), void (CBox::*)(common::CTextScanner &)>);
    static_assert(
        std::is_same_v<decltype(&CBox::setupVelocities),
                       void (CBox::*)(const common::CVector3f &, const common::CVector3f &)>);
}

void expectVector(const common::CVector3f &actual, const common::CVector3f &expected) {
    EXPECT_FLOAT_EQ(actual.x, expected.x);
    EXPECT_FLOAT_EQ(actual.y, expected.y);
    EXPECT_FLOAT_EQ(actual.z, expected.z);
}

TEST(CBox, StartsAsNoBoxAtTheOriginAtRest) {
    const CBox box;
    expectVector(box.getPosition(), {});
    expectVector(box.getExtents(), {});
    expectVector(box.getAngularVelocity(), {});
    EXPECT_EQ(box.getValidity(), 0);
}

// As a mission file holds one, with Windows line ends.
TEST(CBox, ReadsTheBoxAfterItsVersion) {
    const std::string text = "\t\tboxVersion\r\n\t\t1\r\n\t\tboxStateInfo\r\n"
                             "\t\t1,2,3\r\n\t\t0.1,0.2,0.3\r\n\t\t4,5,6\r\n\t\t7\r\n"
                             "\t\t8,9,10\r\n\t\t11,12,13\r\n\t\t1\r\n\t}\r\nnext";
    common::CTextScanner scanner(text);
    CBox box;
    box.loadFromFile(scanner);
    expectVector(box.getPosition(), {.x = 1.0F, .y = 2.0F, .z = 3.0F});
    expectVector(box.getOrientation(), {.x = 0.1F, .y = 0.3F, .z = 0.2F});
    expectVector(box.getExtents(), {.x = 4.0F, .y = 5.0F, .z = 6.0F});
    expectVector(box.getLocalLinearVelocity(), {.x = 8.0F, .y = 9.0F, .z = 10.0F});
    expectVector(box.getAngularVelocity(), {.x = 11.0F, .y = 12.0F, .z = 13.0F});
    EXPECT_EQ(box.getValidity(), 1);
    EXPECT_EQ(scanner.readLine(), "}\r");
}

// Being set up as its shape is read, a box short of its validity is valid at rest.
TEST(CBox, AShortBoxKeepsWhatItCouldntReadButIsSetUp) {
    const std::string full = "v\n1\ns\n0,0,0\n0.5,0,0\n4,0,0\n1\n1,1,1\n2,2,2\n0\n";
    common::CTextScanner full_scanner(full);
    CBox box;
    box.loadFromFile(full_scanner);
    const std::string text = "boxVersion\n1\nboxStateInfo\n1,2,3\n";
    common::CTextScanner scanner(text);
    box.loadFromFile(scanner);
    expectVector(box.getPosition(), {.x = 1.0F, .y = 2.0F, .z = 3.0F});
    expectVector(box.getOrientation(), {.x = 0.5F});
    expectVector(box.getExtents(), {.x = 4.0F});
    expectVector(box.getLocalLinearVelocity(), {});
    expectVector(box.getAngularVelocity(), {});
    EXPECT_EQ(box.getValidity(), 1);
    EXPECT_TRUE(scanner.atEnd());
}

// The velocity along the box's axes is turned into the world's as the box is turned.
TEST(CBox, ALoadedBoxMovesThroughTheWorldAsItIsTurned) {
    const std::string text = "v\n1\ns\n0,0,0\n0,0,0\n4,4,4\n1\n1,2,3\n0,0,0\n1\n";
    common::CTextScanner scanner(text);
    CBox box;
    box.loadFromFile(scanner);
    common::CMatrix3x3f turn;
    turn.buildRotationMatrix(box.getOrientation());
    const common::CVector3f expected = turn.transformVector({.x = 1.0F, .y = 2.0F, .z = 3.0F});
    EXPECT_TRUE(box.getLinearVelocity().equals(expected));
}

// A box of 4 by 4 by 4 at the origin, read with its velocities, unturned and valid.
CBox loadBox(std::string_view velocity, std::string_view spin) {
    const std::string text =
        std::format("v\n1\ns\n0,0,0\n0,0,0\n4,4,4\n64\n{}\n{}\n1\n", velocity, spin);
    common::CTextScanner scanner(text);
    CBox box;
    box.loadFromFile(scanner);
    return box;
}

TEST(CBox, WithNothingBelowItABoxFalls) {
    CBox box = loadBox("0,0,0", "0,0,0");
    box.process(0.01F, CFloorGeometry());
    EXPECT_EQ(box.getLinearVelocity().y, -32.0F * 0.01F);
    EXPECT_EQ(box.getPosition().y, (-32.0F * 0.01F) * 0.01F);
    EXPECT_EQ(box.getValidity(), 1);
}

// Each step is at most an 80th of a second.
TEST(CBox, ALongFrameIsTakenInStepsOfAnEightiethOfASecond) {
    CBox whole = loadBox("1,2,3", "0.5,0.25,1");
    CBox stepped = whole;
    const CFloorGeometry nothing;
    whole.process(0.05F, nothing);
    for (int i = 0; i < 4; ++i) {
        stepped.process(0.0125F, nothing);
    }
    EXPECT_TRUE(whole.getPosition().equals(stepped.getPosition()));
    EXPECT_TRUE(whole.getOrientation().equals(stepped.getOrientation()));
    EXPECT_TRUE(whole.getLinearVelocity().equals(stepped.getLinearVelocity()));
}

TEST(CBox, ItsSpinIsHeldToFourTurnsASecond) {
    CBox box = loadBox("0,0,0", "30,40,0");
    box.process(0.01F, CFloorGeometry());
    const common::CVector3f &spin = box.getAngularVelocity();
    EXPECT_NEAR(spin.length(), 8.0 * std::numbers::pi, 1e-5);
    EXPECT_NEAR(spin.x / spin.y, 0.75, 1e-6);
}

TEST(CBox, ABoxThePhysicsDoesntMoveStaysPut) {
    CBox box = loadBox("5,5,5", "1,1,1");
    box.setValidity(0);
    box.process(0.01F, CFloorGeometry());
    EXPECT_TRUE(box.getPosition().equals({}));
}

// Geometry met where a rule says, facing up: the ground ray from the box's centre misses it.
class CScriptedGeometry : public IRayGeometry {
public:
    using SRule = float (*)(const common::CVector3f &end);

    explicit CScriptedGeometry(SRule rule) : rule_(rule) {}

    [[nodiscard]] float rayVoxelIntersection(const common::CVector3f &ray_start,
                                             const common::CVector3f &ray_end,
                                             common::CVector3f *out_normal,
                                             int * /*out_ground_type*/) const override {
        *out_normal = {.x = 0.0F, .y = 1.0F, .z = 0.0F};
        if (ray_start.x == 0.0F && ray_start.z == 0.0F) {
            return kMissed;
        }
        return rule_(ray_end);
    }

private:
    static constexpr float kMissed = -1.0F;

    SRule rule_;
};

// Met only at the very end of a ray, nothing is met.
TEST(CBox, GeometryMetOnlyAtARaysEndIsNotMet) {
    CBox box = loadBox("0,-10,0", "0,0,0");
    class CAtTheEnd : public IRayGeometry {
    public:
        [[nodiscard]] float rayVoxelIntersection(const common::CVector3f & /*start*/,
                                                 const common::CVector3f & /*end*/,
                                                 common::CVector3f * /*normal*/,
                                                 int * /*ground_type*/) const override {
            return 1.0F;
        }
    };
    box.process(0.01F, CAtTheEnd());
    EXPECT_EQ(box.getPosition().y, (-10.0F - (32.0F * 0.01F)) * 0.01F);
}

// Its four bottom corners meet the geometry halfway along their moves; it is pushed back out
// past where they met it.
TEST(CBox, CornersMeetingTheGeometryAlongTheirMovesPushItBackOut) {
    CBox box = loadBox("0,-10,0", "0,0,0");
    const CScriptedGeometry halfway(
        [](const common::CVector3f &end) { return end.y < 0.0F ? 0.5F : -1.0F; });
    box.process(0.01F, halfway);
    const float moved = (-10.0F - (32.0F * 0.01F)) * 0.01F;
    EXPECT_NEAR(box.getPosition().y, moved * (1.0F - (0.5F * 1.01F)), 1e-5);
}

// Of two corners, the box is pushed out by the one further past where it met the geometry.
TEST(CBox, OfTwoCornersTheFirstFurtherInPushesTheBoxOut) {
    CBox box = loadBox("0,-10,0", "0,0,0");
    const CScriptedGeometry right_edge([](const common::CVector3f &end) {
        if (end.x > 0.0F && end.y < 0.0F) {
            return end.z > 0.0F ? 0.2F : 0.6F;
        }
        return -1.0F;
    });
    box.process(0.01F, right_edge);
    const float moved = (-10.0F - (32.0F * 0.01F)) * 0.01F;
    EXPECT_NEAR(box.getPosition().y, moved * (1.0F - (0.8F * 1.01F)), 1e-5);
}

// Dropped on the floor, it comes to rest on it, half its height above.
TEST(CBox, ADroppedBoxComesToRestOnTheFloor) {
    CBox box = loadBox("0,0,0", "0,0,0");
    const CFloorGeometry floor(-20.0F);
    for (int frame = 0; frame < 1000 && box.getValidity() != 0; ++frame) {
        box.process(0.01F, floor);
    }
    EXPECT_EQ(box.getValidity(), 0);
    EXPECT_NEAR(box.getPosition().y, -18.0F, 0.6F);
}

// A box, its velocities, the floor if any, and the frames it is moved by; then where it is, how
// it is turned and how fast it moves and spins, and whether the physics still moves it.
struct SPhysicsCase {
    const char *position;
    const char *orientation;
    const char *extents;
    const char *volume;
    const char *velocity;
    const char *spin;
    int has_floor;
    const char *floor;
    const char *delta_time;
    int frames;
    std::array<std::uint32_t, 3> position_after;
    std::array<std::uint32_t, 3> orientation_after;
    std::array<std::uint32_t, 3> velocity_after;
    std::array<std::uint32_t, 3> local_velocity_after;
    std::array<std::uint32_t, 3> spin_after;
    int validity_after;
};

// nocedit's own results, from running its machine code over the same floor.
constexpr std::array<SPhysicsCase, 10> kNoceditCases{{
    {.position = "-197.653656,61.7235641,-170.5\n",
     .orientation = "-0.174696445,-0.875513792,1.90545249\n",
     .extents = "27.1967125,20.7176838,32.1761856\n",
     .volume = "1613.42761\n",
     .velocity = "-48.3331566,50.454567,-5.90150833\n",
     .spin = "9.11000824,2.96889782,1.96917152\n",
     .has_floor = 1,
     .floor = "58.8012161",
     .delta_time = "0.0333333351",
     .frames = 100,
     .position_after = {0xc34931c6U, 0x4297a6f0U, 0xc32a6462U},
     .orientation_after = {0xb9cbf710U, 0x3fed7791U, 0xbf534fadU},
     .velocity_after = {0x382a39e0U, 0xbeb60b08U, 0x36959449U},
     .local_velocity_after = {0x3e85c643U, 0xbe76efdfU, 0x375258ffU},
     .spin_after = {0x00000000U, 0x00000000U, 0x00000000U},
     .validity_after = 1},
    {.position = "24.8836823,-13.3435745,123.583313\n",
     .orientation = "0,0,-2.82721472\n",
     .extents = "26.7372284,13.0994511,24.11059\n",
     .volume = "173.588654\n",
     .velocity = "-25.5651436,22.6856766,5.59522247\n",
     .spin = "8.94889641,-7.21341705,-0.614915848\n",
     .has_floor = 1,
     .floor = "-60.0431938",
     .delta_time = "0.0125000002",
     .frames = 1,
     .position_after = {0x41c953e2U, 0xc1510523U, 0x42f6d602U},
     .orientation_after = {0x3de49e41U, 0xc03abd67U, 0xbc27b3e5U},
     .velocity_after = {0x41b4a7e9U, 0x41b24910U, 0xc1539f3cU},
     .local_velocity_after = {0xc1cafd7fU, 0x41b43e28U, 0x40af8839U},
     .spin_after = {0x410f2eaeU, 0xc0e6d450U, 0xbf1d6b20U},
     .validity_after = 1},
    {.position = "-161.617081,99.0707092,-5.52815247\n",
     .orientation = "-2.14601517,-0.816054583,-1.86971462\n",
     .extents = "9.98803329,37.978302,38.9347801\n",
     .volume = "667.622559\n",
     .velocity = "-12.3995934,57.4112244,-24.4332237\n",
     .spin = "9.74636841,7.95916939,-6.94796944\n",
     .has_floor = 1,
     .floor = "65.5001984",
     .delta_time = "0.0719868317",
     .frames = 95,
     .position_after = {0xc3116750U, 0x428ffaecU, 0x42109b62U},
     .orientation_after = {0x3cc6ecf3U, 0x40324d99U, 0xbfc542d1U},
     .velocity_after = {0x3b83d34fU, 0xc0549facU, 0x3cf300cdU},
     .local_velocity_after = {0x4054813fU, 0xbdd78c84U, 0x3d405990U},
     .spin_after = {0x3a012ab9U, 0x3e7a642fU, 0x3e8011e8U},
     .validity_after = 1},
    {.position = "39.2000427,6.69325638,9.58499146\n",
     .orientation = "0.41211915,-2.99822807,2.61301398\n",
     .extents = "30.7834435,2.93620253,8.86856461\n",
     .volume = "183.517838\n",
     .velocity = "57.5787659,21.7497787,25.5591888\n",
     .spin = "-2.98047972,-8.53781319,0.273161888\n",
     .has_floor = 1,
     .floor = "-36.8023186",
     .delta_time = "0.00999999978",
     .frames = 79,
     .position_after = {0x429e86e6U, 0xc1dac286U, 0x41b7121fU},
     .orientation_after = {0x3e8b92e8U, 0x403eb0a9U, 0xc039949bU},
     .velocity_after = {0x41d6928eU, 0x4200e1ecU, 0x412d16e8U},
     .local_velocity_after = {0x419e87b0U, 0xc20b9df5U, 0xc181e324U},
     .spin_after = {0x4077e199U, 0x3ed5db41U, 0xbfb00d0eU},
     .validity_after = 1},
    {.position = "-171.632904,-46.7694511,8.17205811\n",
     .orientation = "2.27492356,-1.56879508,0.875275373\n",
     .extents = "8.56307602,23.3718929,31.0571308\n",
     .volume = "901.042542\n",
     .velocity = "0,0,0\n",
     .spin = "0,0,0\n",
     .has_floor = 1,
     .floor = "-97.2001648",
     .delta_time = "0.0540186875",
     .frames = 42,
     .position_after = {0xc32ba206U, 0xc2a5d093U, 0x4102c0c0U},
     .orientation_after = {0x3e040fbbU, 0xc01110ccU, 0x3fc96e62U},
     .velocity_after = {0x353269e4U, 0xc14a3f18U, 0xb5ec15c5U},
     .local_velocity_after = {0xc14864d4U, 0x3d139658U, 0x3fda76ebU},
     .spin_after = {0x3affb17bU, 0x3f75561aU, 0x3aabe96aU},
     .validity_after = 1},
    {.position = "26.4799347,-22.745657,161.471497\n",
     .orientation = "-2.74622822,1.02849984,1.17016006\n",
     .extents = "29.9057693,36.8768692,38.5455284\n",
     .volume = "387.882172\n",
     .velocity = "0,0,0\n",
     .spin = "0,0,0\n",
     .has_floor = 1,
     .floor = "-53.7466736",
     .delta_time = "0.0333333351",
     .frames = 10,
     .position_after = {0x41d3d6e8U, 0xc1c48b04U, 0x432178b4U},
     .orientation_after = {0xbeca6d35U, 0xbffc57e7U, 0xc0073ceaU},
     .velocity_after = {0x33e73b46U, 0xc12aaaa4U, 0x348fa1eeU},
     .local_velocity_after = {0x4106e745U, 0x40a292d8U, 0xc083766dU},
     .spin_after = {0x00000000U, 0x00000000U, 0x00000000U},
     .validity_after = 1},
    {.position = "101.530762,90.7216034,-53.2654114\n",
     .orientation = "0,0,-1.01337981\n",
     .extents = "13.1548233,35.491684,38.1889839\n",
     .volume = "100.777046\n",
     .velocity = "0,0,0\n",
     .spin = "0,0,0\n",
     .has_floor = 1,
     .floor = "72.9747086",
     .delta_time = "0.0257467907",
     .frames = 1,
     .position_after = {0x42cb0fc0U, 0x42b570ecU, 0xc2550fc8U},
     .orientation_after = {0x80000000U, 0xbf81b66eU, 0x00000000U},
     .velocity_after = {0x00000000U, 0xbe52eaefU, 0x00000000U},
     .local_velocity_after = {0x00000000U, 0xbe52eaefU, 0x00000000U},
     .spin_after = {0x00000000U, 0x00000000U, 0x00000000U},
     .validity_after = 0},
    {.position = "81.20224,45.3420029,59.0157776\n",
     .orientation = "-2.01675367,-2.24881744,2.36159635\n",
     .extents = "22.204052,18.6998615,5.71687412\n",
     .volume = "1981.15576\n",
     .velocity = "-26.7518349,13.4169388,-44.9612427\n",
     .spin = "-6.5935173,-2.46991444,-1.8230238\n",
     .has_floor = 0,
     .floor = "26.4476604",
     .delta_time = "0.0166666675",
     .frames = 1,
     .position_after = {0x42a1f380U, 0x423247adU, 0x426a65fcU},
     .orientation_after = {0xbf930a5aU, 0xbf86e8fdU, 0x3f8e182dU},
     .velocity_after = {0xc1599620U, 0xc239d0baU, 0xc1c7c4eeU},
     .local_velocity_after = {0xc1e0c4ceU, 0x4174acefU, 0xc23053d7U},
     .spin_after = {0xc0d2fe18U, 0xc01e1314U, 0xbfe958d8U},
     .validity_after = 1},
    {.position = "-41.1762695,122.182922,-56.6430969\n",
     .orientation = "0,0,1.35282159\n",
     .extents = "4.85933638,20.1965847,36.003109\n",
     .volume = "635.10614\n",
     .velocity = "0,0,0\n",
     .spin = "0,0,0\n",
     .has_floor = 1,
     .floor = "117.563095",
     .delta_time = "0.0333333351",
     .frames = 119,
     .position_after = {0xc224b480U, 0x42ff52a2U, 0xc2629288U},
     .orientation_after = {0x80000000U, 0x3fad2942U, 0x00000000U},
     .velocity_after = {0x00000000U, 0xbe2ec34aU, 0x00000000U},
     .local_velocity_after = {0x00000000U, 0xbe2ec34aU, 0x00000000U},
     .spin_after = {0x00000000U, 0x00000000U, 0x00000000U},
     .validity_after = 0},
    {.position = "-109.311852,14.692749,123.555176\n",
     .orientation = "0,0,0.104033947\n",
     .extents = "23.7656746,26.697403,6.24491358\n",
     .volume = "1001.10468\n",
     .velocity = "24.1472015,49.9294205,-28.224453\n",
     .spin = "3.8862648,-2.65664768,9.79500389\n",
     .has_floor = 0,
     .floor = "-10.1463451",
     .delta_time = "0.0500000007",
     .frames = 10,
     .position_after = {0xc2c589dbU, 0x420e6e06U, 0x42d887d0U},
     .orientation_after = {0xbe3cba92U, 0x3ecfd856U, 0xbf4a0c4fU},
     .velocity_after = {0x41a8af63U, 0x4207b7aaU, 0xc1f4a2b8U},
     .local_velocity_after = {0xc0db1b83U, 0x424155ceU, 0xc1428ef5U},
     .spin_after = {0x4078b890U, 0xc02a0684U, 0x411cb856U},
     .validity_after = 1},
}};

void expectBits(const common::CVector3f &actual, const std::array<std::uint32_t, 3> &expected) {
    EXPECT_EQ(std::bit_cast<std::uint32_t>(actual.x), expected[0]);
    EXPECT_EQ(std::bit_cast<std::uint32_t>(actual.y), expected[1]);
    EXPECT_EQ(std::bit_cast<std::uint32_t>(actual.z), expected[2]);
}

// Tumbling, bouncing off one, two and more corners, coming to rest, and falling with nothing
// below, to the bit.
TEST(CBox, ItMovesAsNoceditsPhysicsDid) {
    for (const SPhysicsCase &each : kNoceditCases) {
        SCOPED_TRACE(each.position);
        const std::string text = std::string("v\n1\ns\n") + each.position + each.orientation +
                                 each.extents + each.volume + each.velocity + each.spin + "1\n";
        common::CTextScanner scanner(text);
        CBox box;
        box.loadFromFile(scanner);
        const CFloorGeometry floor(each.has_floor != 0 ? std::strtof(each.floor, nullptr)
                                                       : CFloorGeometry::kNoFloor);
        const float delta_time = std::strtof(each.delta_time, nullptr);
        for (int frame = 0; frame < each.frames; ++frame) {
            box.process(delta_time, floor);
        }
        expectBits(box.getPosition(), each.position_after);
        expectBits(box.getOrientation(), each.orientation_after);
        expectBits(box.getLinearVelocity(), each.velocity_after);
        expectBits(box.getLocalLinearVelocity(), each.local_velocity_after);
        expectBits(box.getAngularVelocity(), each.spin_after);
        EXPECT_EQ(box.getValidity(), each.validity_after);
    }
}

TEST(CBox, SettingItsCornersPutsItAtRestWhereItIsPut) {
    CBox box;
    common::CVector3f position{.x = 1.0F, .y = 2.0F, .z = 3.0F};
    common::CVector3f orientation{.z = 0.25F};
    common::CVector3f extents{.x = 4.0F, .y = 5.0F, .z = 6.0F};
    box.setupCorners(&position, &orientation, &extents, 7.0F);
    expectVector(box.getPosition(), position);
    expectVector(box.getOrientation(), orientation);
    expectVector(box.getExtents(), extents);
    EXPECT_EQ(box.getValidity(), 1);
}

// Turned a quarter about z, a velocity along x is along its own -y.
TEST(CBox, AVelocityGivenIsKeptAlongItsOwnAxesToo) {
    CBox box;
    common::CVector3f position;
    common::CVector3f orientation{.z = std::numbers::pi_v<float> / 2.0F};
    common::CVector3f extents{.x = 1.0F, .y = 1.0F, .z = 1.0F};
    box.setupCorners(&position, &orientation, &extents, 1.0F);
    box.setLinearVelocity({.x = 2.0F});
    expectVector(box.getLinearVelocity(), {.x = 2.0F});
    EXPECT_NEAR(box.getLocalLinearVelocity().x, 0.0F, 1e-6F);
    EXPECT_NEAR(box.getLocalLinearVelocity().y, -2.0F, 1e-6F);
    EXPECT_NEAR(box.getLocalLinearVelocity().z, 0.0F, 1e-6F);
}

TEST(CBox, ABoxIsGivenItsSpeedAndItsSpinTogether) {
    CBox box;
    common::CVector3f position;
    common::CVector3f orientation{.z = std::numbers::pi_v<float> / 2.0F};
    common::CVector3f extents{.x = 1.0F, .y = 1.0F, .z = 1.0F};
    box.setupCorners(&position, &orientation, &extents, 1.0F);
    box.setupVelocities({.x = 2.0F}, {.y = 3.0F});
    expectVector(box.getLinearVelocity(), {.x = 2.0F});
    EXPECT_NEAR(box.getLocalLinearVelocity().y, -2.0F, 1e-6F);
    expectVector(box.getAngularVelocity(), {.y = 3.0F});
}

} // namespace
} // namespace nocturne::core
