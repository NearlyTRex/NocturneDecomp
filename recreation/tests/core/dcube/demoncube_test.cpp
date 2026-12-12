#include "core/dcube/demoncube.h"

#include <gtest/gtest.h>

#include <optional>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CDemonCube, IsConcrete) {
    static_assert(!std::is_abstract_v<CDemonCube>);
}

TEST(CDemonCube, Constructors) {
    static_assert(std::is_constructible_v<CDemonCube>);
}

TEST(CDemonCube, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CDemonCube::allocVoxelMemory), void (CDemonCube::*)()>);
    static_assert(
        std::is_same_v<decltype(&CDemonCube::load), void (CDemonCube::*)(common::CBinaryReader &)>);
    static_assert(std::is_same_v<decltype(&CDemonCube::rotateVertices),
                                 void (CDemonCube::*)(const SCubeDrawOwners &) const>);
    static_assert(
        std::is_same_v<decltype(&CDemonCube::rayIntersectTriangles),
                       float (CDemonCube::*)(const common::CVector3f &, const common::CVector3f &,
                                             common::CVector3f &, std::uint32_t &) const>);
    static_assert(std::is_same_v<decltype(&CDemonCube::testCylinderCollision),
                                 void (CDemonCube::*)(SIntersectXZCylinder &) const>);
    static_assert(std::is_same_v<decltype(&CDemonCube::testCylinderGroundCollision),
                                 bool (CDemonCube::*)(const common::CVector3f &, float, float &,
                                                      common::CVector3f &, std::uint32_t &) const>);
}

TEST(CDemonCube, VoxelMemoryIsTwoEmptyCopies) {
    CDemonCube cube;
    EXPECT_FALSE(cube.getVoxelBuffer1().has_value());
    cube.allocVoxelMemory();
    EXPECT_EQ(cube.getVoxelBuffer1(), std::optional<SVoxelGrid>(SVoxelGrid{}));
    EXPECT_EQ(cube.getVoxelBuffer2(), std::optional<SVoxelGrid>(SVoxelGrid{}));
}

} // namespace
} // namespace nocturne::core
