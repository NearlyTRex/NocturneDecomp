#pragma once

#include "common/math/vector3f.h"
#include "core/actor/actorset.h"
#include "core/charactr/damageinfo.h"
#include "core/fwd.h"
#include "tests/mocks/core/floorgeometry.h"

#include <algorithm>
#include <cstddef>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {

// A blow the set was told of, along the line it was dealt.
struct SFakeBlow {
    common::CVector3f start;
    common::CVector3f end;
    SDamageInfo damage_info;
};

// A set that holds only the actors, characters and cameras a test gives it, over a floor, and
// keeps which actors cast and cleared shadows, in turn, the blows it was told of, and the camera
// switches asked for.
class CFakeActorSet : public IActorSet {
public:
    // A switch to the camera, held for the time.
    struct SCameraSwitch {
        int camera_index = -1;
        float hold_time = 0.0F;
    };

    [[nodiscard]] std::span<CDemonActor *const> getActors() const override {
        return actors_;
    }

    [[nodiscard]] std::span<CCharacter *const> getCharacters() const override {
        return characters_;
    }

    [[nodiscard]] std::optional<std::size_t>
    findCameraByName(std::string_view name) const override {
        const auto camera = std::ranges::find(camera_names_, name);
        if (camera == camera_names_.end()) {
            return std::nullopt;
        }
        return static_cast<std::size_t>(camera - camera_names_.begin());
    }

    [[nodiscard]] int getSelectedCameraIndex() const override {
        return selected_camera_index_;
    }

    void setPendingCamera(int camera_index, float hold_time) override {
        camera_switches_.push_back({.camera_index = camera_index, .hold_time = hold_time});
    }

    void clearCameraSwitchCooldown() override {
        ++cooldowns_cleared_;
    }

    void setCharacters(std::vector<CCharacter *> characters) {
        characters_ = std::move(characters);
    }

    // Each camera's name, in order, compared exactly.
    void setCameras(std::vector<std::string> names, int selected_camera_index) {
        camera_names_ = std::move(names);
        selected_camera_index_ = selected_camera_index;
    }

    [[nodiscard]] const std::vector<SCameraSwitch> &getCameraSwitches() const {
        return camera_switches_;
    }

    [[nodiscard]] int getCooldownsCleared() const {
        return cooldowns_cleared_;
    }

    [[nodiscard]] const IRayGeometry &getGeometry() const override {
        return floor_;
    }

    void notifyDamageListeners(const common::CVector3f &start, const common::CVector3f &end,
                               const SDamageInfo &damage_info) override {
        blows_.push_back({.start = start, .end = end, .damage_info = damage_info});
    }

    void castVoxelShadow(CDemonActor &actor) override {
        cast_.push_back(&actor);
    }

    void transferVoxelShadow(CDemonActor &actor) override {
        transferred_.push_back(&actor);
    }

    void setActors(std::vector<CDemonActor *> actors) {
        actors_ = std::move(actors);
    }

    [[nodiscard]] CFloorGeometry &getFloor() {
        return floor_;
    }

    [[nodiscard]] const std::vector<CDemonActor *> &getCast() const {
        return cast_;
    }

    [[nodiscard]] const std::vector<CDemonActor *> &getTransferred() const {
        return transferred_;
    }

    [[nodiscard]] const std::vector<SFakeBlow> &getBlows() const {
        return blows_;
    }

private:
    std::vector<CDemonActor *> actors_;
    std::vector<CCharacter *> characters_;
    std::vector<std::string> camera_names_;
    int selected_camera_index_ = -1;
    std::vector<SCameraSwitch> camera_switches_;
    int cooldowns_cleared_ = 0;
    CFloorGeometry floor_;
    std::vector<CDemonActor *> cast_;
    std::vector<CDemonActor *> transferred_;
    std::vector<SFakeBlow> blows_;
};

} // namespace nocturne::core
