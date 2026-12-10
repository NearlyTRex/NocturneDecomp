#pragma once

#include "core/fwd.h"

#include <cstddef>
#include <optional>
#include <span>
#include <string_view>

namespace nocturne::core {

// The set an actor is in: the other actors in it and its characters, its geometry, the shadows
// actors cast in its voxels, the characters a blow may reach, and the camera shown.
class IActorSet {
public:
    virtual ~IActorSet() = default;

    [[nodiscard]] virtual std::span<CDemonActor *const> getActors() const = 0;
    [[nodiscard]] virtual std::span<CCharacter *const> getCharacters() const = 0;
    [[nodiscard]] virtual const IRayGeometry &getGeometry() const = 0;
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
};

} // namespace nocturne::core
