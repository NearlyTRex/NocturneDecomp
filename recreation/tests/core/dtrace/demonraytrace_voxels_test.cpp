#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/dtrace/demonraytrace.h"
#include "core/dtrace/voxelgeometry.h"
#include "tests/mocks/core/geofile.h"
#include "tests/mocks/engine/podfixture.h"

#include <gtest/gtest.h>

namespace nocturne::core {
namespace {

// A grid of two cubes up y: the lower with a triangle and voxels counting up from 0, each z's
// row of 8 layers z * 8 to z * 8 + 7, the upper empty.
class CDemonRaytraceVoxelsTest : public engine::CPodFixture {
protected:
    CDemonRaytraceVoxelsTest() {
        SGeoCube solid;
        solid.vertex_count = 3;
        solid.vertices = {{}, {.x = 1.0F}, {.z = 1.0F}};
        solid.triangle_count = 1;
        solid.triangles.resize(1);
        solid.triangles[0].indices = {0, 1, 2};
        givenFile("data\\set.geo", geoFile(4, {.x = 1, .y = 2, .z = 1}, {solid, {}}));
        EXPECT_TRUE(raytrace_.loadAndSyncWithGeoFile("set.geo"));
    }

    [[nodiscard]] int heightAt(int x, int y, int z) const {
        return raytrace_.getVoxelHeightAtVoxelCoords({.x = x, .y = y, .z = z});
    }

    [[nodiscard]] bool isSolid(int x, int y, int z) const {
        return raytrace_.testVoxelAtCoords({.x = x, .y = y, .z = z});
    }

    // Whether the line along x, in the first row of z, crosses a solid voxel.
    [[nodiscard]] bool crosses(float from_x, float to_x, float y) const {
        return raytrace_.voxelRaycast3D({.x = from_x, .y = y, .z = 1.5F},
                                        {.x = to_x, .y = y, .z = 1.5F});
    }

    CDemonRaytrace raytrace_{dosio_};
};

// Layer 5 of the first row holds 5, columns 0 and 2.
TEST_F(CDemonRaytraceVoxelsTest, AVoxelIsSolidWhereItsLayersByteHasTheColumnsBit) {
    EXPECT_TRUE(isSolid(0, 5, 0));
    EXPECT_FALSE(isSolid(1, 5, 0));
    EXPECT_TRUE(isSolid(2, 5, 0));
    EXPECT_TRUE(isSolid(3, 0, 1));
}

// Along the first row, voxels of 1 by 2 by 3: layer 5, at 11 up, is solid in columns 0 and 2.
TEST_F(CDemonRaytraceVoxelsTest, ALineIsBlockedByASolidVoxelAnywhereAlongIt) {
    EXPECT_TRUE(crosses(1.5F, 2.5F, 11.0F));
    EXPECT_TRUE(crosses(2.5F, 3.5F, 11.0F));
    EXPECT_TRUE(crosses(1.5F, 6.5F, 11.0F));
    EXPECT_TRUE(crosses(6.5F, 1.5F, 11.0F));
}

TEST_F(CDemonRaytraceVoxelsTest, ALineThroughClearVoxelsIsClear) {
    EXPECT_FALSE(crosses(1.2F, 1.8F, 11.0F));
    EXPECT_FALSE(crosses(3.5F, 7.5F, 11.0F));
    EXPECT_FALSE(crosses(0.5F, 7.5F, 1.0F));
    EXPECT_FALSE(crosses(20.0F, 30.0F, 11.0F));
}

// In a grid of voxels so small, a line across them is too short to measure.
TEST_F(CDemonRaytraceVoxelsTest, ALineTooShortToMeasureIsClear) {
    constexpr float kTiny = 1e-30F;
    constexpr common::CVector3f kTinyCube{.x = kTiny, .y = kTiny, .z = kTiny};
    givenFile("data\\tiny.geo", geoFile(4, {.x = 1, .y = 1, .z = 1}, {{}}, kTinyCube, kTinyCube));
    ASSERT_TRUE(raytrace_.loadAndSyncWithGeoFile("tiny.geo"));
    EXPECT_FALSE(raytrace_.voxelRaycast3D({}, {.x = kTiny}));
}

TEST_F(CDemonRaytraceVoxelsTest, NothingIsSolidInAnEmptyCubeOrOutsideTheGrid) {
    EXPECT_FALSE(isSolid(0, 13, 0));
    EXPECT_FALSE(isSolid(8, 5, 0));
    EXPECT_FALSE(isSolid(-1, 5, 0));
    EXPECT_FALSE(isSolid(0, -1, 0));
    EXPECT_FALSE(isSolid(0, 5, -1));
}

// Down from the voxel, the first layer whose byte has the column's bit.
TEST_F(CDemonRaytraceVoxelsTest, ItFindsTheHighestSolidLayerAtOrBelow) {
    EXPECT_EQ(heightAt(0, 5, 0), 5);
    EXPECT_EQ(heightAt(1, 5, 0), 3);
    EXPECT_EQ(heightAt(0, 4, 1), 3);
}

// The empty cube above holds nothing; the lower one's top layer is found.
TEST_F(CDemonRaytraceVoxelsTest, ItLooksThroughEmptyCubesToTheOnesBelow) {
    EXPECT_EQ(heightAt(0, 12, 0), 7);
}

TEST_F(CDemonRaytraceVoxelsTest, AColumnWithNothingSolidHasNoHeight) {
    EXPECT_EQ(heightAt(3, 7, 0), IVoxelGeometry::kNoVoxelHeight);
}

TEST_F(CDemonRaytraceVoxelsTest, AVoxelOutsideTheGridHasNoHeight) {
    EXPECT_EQ(heightAt(8, 0, 0), IVoxelGeometry::kNoVoxelHeight);
    EXPECT_EQ(heightAt(-8, 0, 0), IVoxelGeometry::kNoVoxelHeight);
    EXPECT_EQ(heightAt(0, 16, 0), IVoxelGeometry::kNoVoxelHeight);
    EXPECT_EQ(heightAt(0, 0, 8), IVoxelGeometry::kNoVoxelHeight);
    EXPECT_EQ(heightAt(0, -8, 0), IVoxelGeometry::kNoVoxelHeight);
    EXPECT_EQ(heightAt(0, 0, -8), IVoxelGeometry::kNoVoxelHeight);
}

// The cube is the voxel over 8 rounded toward zero, so a voxel just below the grid reads the
// lowest cube from its top layer.
TEST_F(CDemonRaytraceVoxelsTest, AVoxelJustBelowTheGridReadsTheLowestCube) {
    EXPECT_EQ(heightAt(1, -1, 0), 7);
}

// 65536 * 65536 * 1 wraps to no cubes, though the voxel is in the grid.
TEST_F(CDemonRaytraceVoxelsTest, AGridWithoutTheCubeHasNoHeight) {
    givenFile("data\\wrapped.geo", geoFile(4, {.x = 65536, .y = 65536, .z = 1}, {}));
    ASSERT_TRUE(raytrace_.loadAndSyncWithGeoFile("wrapped.geo"));
    EXPECT_EQ(heightAt(0, 0, 0), IVoxelGeometry::kNoVoxelHeight);
}

} // namespace
} // namespace nocturne::core
