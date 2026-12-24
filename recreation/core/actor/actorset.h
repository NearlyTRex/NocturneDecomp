#pragma once

#include "common/fwd.h"
#include "common/math/vector3i.h"
#include "core/fwd.h"

#include <cstddef>
#include <optional>
#include <span>
#include <string_view>

namespace nocturne::core {

// The set an actor is in: the other actors in it and its characters, its geometry and the ground
// on it, the shadows actors cast in its voxels, the characters a blow may reach, and the camera
// shown.
class IActorSet {
public:
    virtual ~IActorSet() = default;

    [[nodiscard]] virtual std::span<CDemonActor *const> getActors() const = 0;
    [[nodiscard]] virtual std::span<CCharacter *const> getCharacters() const = 0;
    [[nodiscard]] virtual std::span<CEnemy *const> getEnemies() const = 0;
    [[nodiscard]] virtual std::span<CWayPoint *const> getWaypoints() const = 0;
    // The actors heroes aim at.
    [[nodiscard]] virtual std::span<CDemonActor *const> getThreats() const = 0;
    // Whether something stands between the two points: the geometry, or an actor the set's rays
    // meet, which is kept as the last collision's.
    [[nodiscard]] virtual bool testLineOcclusion(const common::CVector3f &start_pos,
                                                 const common::CVector3f &end_pos) = 0;
    // Whether the line between the two points crosses a solid voxel, or one an actor's box has
    // filled.
    [[nodiscard]] virtual bool testVoxelRaycast(const common::CVector3f &start_pos,
                                                const common::CVector3f &end_pos) const = 0;
    // What rays are cast for from now on, until init; a laser is fatal.
    virtual void setRayType(ERayType ray_type) = 0;
    [[nodiscard]] virtual const IRayGeometry &getGeometry() const = 0;
    // Its voxels, which the path maps read the ground from.
    [[nodiscard]] virtual const IVoxelGeometry &getVoxels() const = 0;
    // Each character takes the blow if it lies on the line from start to end.
    virtual void notifyDamageListeners(const common::CVector3f &start, const common::CVector3f &end,
                                       const SDamageInfo &damage_info) = 0;
    // Marks the voxels the actor's box fills, as it is placed and turned.
    virtual void castVoxelShadow(CDemonActor &actor) = 0;
    // Clears the shadow the actor's box cast, as it is placed and turned.
    virtual void transferVoxelShadow(CDemonActor &actor) = 0;
    // The camera of that name, ignoring case, if the set has one.
    [[nodiscard]] virtual std::optional<std::size_t>
    findCameraByName(std::string_view name) const = 0;
    // The camera shown, or -1 for none since the scene began.
    [[nodiscard]] virtual int getSelectedCameraIndex() const = 0;
    // Switches to the camera, holding it for the time unless a script lets go first.
    virtual void setPendingCamera(int camera_index, float hold_time) = 0;
    // Lets the next frame end a hold.
    virtual void clearCameraSwitchCooldown() = 0;
    // The actor whose process is running; null between them.
    [[nodiscard]] virtual CDemonActor *getProcessingActor() const = 0;
    // The collision state kept aside, then put back as it was.
    virtual void pushRaytraceState() = 0;
    virtual void popRaytraceState() = 0;
    // Collisions pass the actor by from now on.
    virtual void ignore(CDemonActor *actor) = 0;
    // Collisions pass every character by from now on.
    virtual void enableCollision() = 0;
    // How high the ground stands under the cylinder of the radius at the position, the
    // geometry's or an actor's, which is kept with the way the ground faces.
    virtual float processCollisionTypes(const common::CVector3f &position, float radius) = 0;
    // How far along its sweep, 0 to 1, the standing cylinder first meets the geometry or an
    // actor; past 1 for nothing, below 0 when it starts within an actor's cylinder. The actor
    // met and the way the cylinder is pushed back are kept.
    virtual float testCylinderCollision(float start_x, float start_z, float dir_x, float dir_z,
                                        float radius, float bottom_y, float top_y) = 0;
    // How far along the ray, 0 to 1, it first meets the geometry or an actor, past 1 for nothing.
    // The ray, where it met and what it met are kept.
    virtual float raycast(const common::CVector3f &start_pos, const common::CVector3f &end_pos) = 0;
    // The last raycast's ends, and where the last to meet something met it.
    [[nodiscard]] virtual const common::CVector3f &getRayOrigin() const = 0;
    [[nodiscard]] virtual const common::CVector3f &getRayTarget() const = 0;
    [[nodiscard]] virtual const common::CVector3f &getImpactPosition() const = 0;
    // The part and bone of the actor's skinned model the last collision met, SActorRayHit::kNone
    // for none.
    [[nodiscard]] virtual int getCollisionPart() const = 0;
    [[nodiscard]] virtual int getCollisionBone() const = 0;
    // Collisions meet every actor again, none passed by.
    virtual void init() = 0;
    // The actor the last collision met; null for none.
    [[nodiscard]] virtual CDemonActor *getCollisionActor() const = 0;
    // The way what the last collision met faces.
    [[nodiscard]] virtual const common::CVector3f &getCollisionNormal() const = 0;
    // What the ground the last collision stood on is made of, an EGroundType's number.
    [[nodiscard]] virtual int getCollisionGroundType() const = 0;
    // Whether the actor stood outside every virtual director box at the last switch.
    [[nodiscard]] virtual bool wasLastSwitchAreaInvalid() const = 0;
    // Where the scene's camera is, which hears the actors' footsteps.
    [[nodiscard]] virtual const common::CVector3f &getCameraPosition() const = 0;
    // The fog the scene shows now, whose drift is the wind and whose cold shows breath.
    [[nodiscard]] virtual const SFog &getActiveFog() const = 0;
    // The spatial lights' level at the world point in 24.8, 0xffff full: by how squarely the
    // surface's normal faces each light, or two thirds of each light without one.
    virtual int
    calculateSpatialLighting(const common::CVector3i &world_position,
                             const std::optional<common::CVector3i> &surface_normal) = 0;
    // The flashlight's light, which the local hero's lit weapon aims each frame.
    [[nodiscard]] virtual CDemonLight &getFlashlight() const = 0;
    // The light lights this frame's scene along with the spotlights, if it is on: each light
    // once, no more than four.
    virtual void addDynamicLight(CDemonLight &light) = 0;
    // The globe lights this frame's scene and draws its corona, if its radius is enough.
    virtual void addCoronaGlobe(CDemonGlobe &globe) = 0;
    // The globe of what was drawn this frame draws its corona, and lights the scene, next frame.
    virtual void addQueuedCoronaGlobe(CDemonGlobe &globe) = 0;
};

} // namespace nocturne::core
