#include "core/dtrace/demonraytrace.h"

#include <gtest/gtest.h>

#include <span>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CDemonRaytrace, IsConcrete) {
    static_assert(!std::is_abstract_v<CDemonRaytrace>);
}

TEST(CDemonRaytrace, Constructors) {
    static_assert(std::is_constructible_v<CDemonRaytrace, const engine::CDosIo &>);
}

TEST(CDemonRaytrace, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::loadAndSyncWithGeoFile),
                                 bool (CDemonRaytrace::*)(std::string_view)>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::getCubeAt),
                                 const CDemonCube *(CDemonRaytrace::*)(int, int, int) const>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::getCubes),
                                 std::span<const CDemonCube> (CDemonRaytrace::*)() const>);
    static_assert(
        std::is_same_v<decltype(&CDemonRaytrace::rayIntersection),
                       common::CVector3f *(CDemonRaytrace::*)(
                           common::CVector3f *, common::CVector3f *, common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::rayVoxelIntersection),
                                 float (CDemonRaytrace::*)(const common::CVector3f &,
                                                           const common::CVector3f &,
                                                           common::CVector3f *, int *) const>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::rayVoxelGridTest),
                                 bool (CDemonRaytrace::*)(const common::CVector3f &,
                                                          const common::CVector3f &) const>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::getGroundHeight),
                                 CDemonRaytrace::SGround (CDemonRaytrace::*)(
                                     const common::CVector3f &) const>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::cylinderGroundCheck),
                                 CDemonRaytrace::SGround (CDemonRaytrace::*)(
                                     const common::CVector3f &, float) const>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::testCylinderCollision),
                                 void (CDemonRaytrace::*)(SIntersectXZCylinder &) const>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::renderFrustumCubes),
                                 void (CDemonRaytrace::*)(float, bool, const SCubeDrawOwners &)>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::setPVS),
                                 void (CDemonRaytrace::*)(std::span<const int>)>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::savePVS),
                                 std::vector<int> (CDemonRaytrace::*)() const>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::getVoxelHeightAtPosition),
                                 float (CDemonRaytrace::*)(common::CVector3f *)>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::voxelRaycast3D),
                                 bool (CDemonRaytrace::*)(const common::CVector3f &,
                                                          const common::CVector3f &) const>);
    static_assert(
        std::is_same_v<decltype(&CDemonRaytrace::worldPositionToVoxelCoords),
                       common::CVector3i (CDemonRaytrace::*)(const common::CVector3f &) const>);
    static_assert(
        std::is_same_v<decltype(&CDemonRaytrace::worldPositionToGridCoords),
                       common::CVector3i (CDemonRaytrace::*)(const common::CVector3f &) const>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::getVoxelHeightAtVoxelCoords),
                                 int (CDemonRaytrace::*)(const common::CVector3i &) const>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::getBBoxMin),
                                 common::CVector3f (CDemonRaytrace::*)() const>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::getBBoxMax),
                                 common::CVector3f (CDemonRaytrace::*)() const>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::markShadowVoxels),
                                 void (CDemonRaytrace::*)(
                                     const common::CVector3f &, const common::CVector3f &,
                                     const common::CVector3f &, const common::CVector3f &)>);
    static_assert(
        std::is_same_v<decltype(&CDemonRaytrace::commitShadowBuffer), void (CDemonRaytrace::*)()>);
    static_assert(std::is_same_v<decltype(&CDemonRaytrace::transferShadowVoxels),
                                 void (CDemonRaytrace::*)(
                                     const common::CVector3f &, const common::CVector3f &,
                                     const common::CVector3f &, const common::CVector3f &)>);
}

} // namespace
} // namespace nocturne::core
