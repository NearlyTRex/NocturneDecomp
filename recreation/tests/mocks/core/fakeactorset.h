#pragma once

#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/actor/actorrayhit.h"
#include "core/actor/actorset.h"
#include "core/actor/collisioninfo.h"
#include "core/charactr/damageinfo.h"
#include "core/dcamera/fog.h"
#include "core/fwd.h"
#include "tests/mocks/core/floorgeometry.h"
#include "tests/mocks/core/voxelfield.h"

#include <algorithm>
#include <cstddef>
#include <deque>
#include <optional>
#include <span>
#include <stdexcept>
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
// switches asked for. Every ground probe finds the ground a test gives it, and is kept, with the
// raytrace states held and the actors ignored.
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

    [[nodiscard]] std::span<CEnemy *const> getEnemies() const override {
        return enemies_;
    }

    [[nodiscard]] std::span<CWayPoint *const> getWaypoints() const override {
        return waypoints_;
    }

    [[nodiscard]] std::span<CDemonActor *const> getThreats() const override {
        return threats_;
    }

    void setThreats(std::vector<CDemonActor *> threats) {
        threats_ = std::move(threats);
    }

    // Blocked only toward an end point given as blocked; each line asked about is kept.
    [[nodiscard]] bool testLineOcclusion(const common::CVector3f &start_pos,
                                         const common::CVector3f &end_pos) override {
        tested_lines_.push_back({start_pos, end_pos});
        tested_ray_types_.push_back(ray_type_);
        return std::ranges::any_of(blocked_ends_, [&end_pos](const common::CVector3f &blocked) {
            return blocked.equals(end_pos);
        });
    }

    // Blocked across the wall given, if any; each line asked about is kept.
    [[nodiscard]] bool testVoxelRaycast(const common::CVector3f &start_pos,
                                        const common::CVector3f &end_pos) const override {
        voxel_lines_.push_back({start_pos, end_pos});
        return voxel_wall_x_ && (start_pos.x < *voxel_wall_x_) != (end_pos.x < *voxel_wall_x_);
    }

    // A wall of voxels with no end, facing along x.
    void setVoxelWall(float x) {
        voxel_wall_x_ = x;
    }

    [[nodiscard]] const std::vector<std::pair<common::CVector3f, common::CVector3f>> &
    getVoxelLines() const {
        return voxel_lines_;
    }

    void setBlockedEnds(std::vector<common::CVector3f> ends) {
        blocked_ends_ = std::move(ends);
    }

    [[nodiscard]] const std::vector<std::pair<common::CVector3f, common::CVector3f>> &
    getTestedLines() const {
        return tested_lines_;
    }

    // What rays were cast for as each line was asked about.
    [[nodiscard]] const std::vector<ERayType> &getTestedRayTypes() const {
        return tested_ray_types_;
    }

    void setRayType(ERayType ray_type) override {
        ray_type_ = ray_type;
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

    void setEnemies(std::vector<CEnemy *> enemies) {
        enemies_ = std::move(enemies);
    }

    void setWaypoints(std::vector<CWayPoint *> waypoints) {
        waypoints_ = std::move(waypoints);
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

    [[nodiscard]] const IVoxelGeometry &getVoxels() const override {
        return voxels_;
    }

    [[nodiscard]] CVoxelField &getVoxelField() {
        return voxels_;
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

    [[nodiscard]] CDemonActor *getProcessingActor() const override {
        return processing_actor_;
    }

    void pushRaytraceState() override {
        ++ray_state_depth_;
    }

    void popRaytraceState() override {
        --ray_state_depth_;
    }

    void ignore(CDemonActor *actor) override {
        ignored_.push_back(actor);
    }

    void enableCollision() override {
        ++collisions_enabled_;
    }

    float processCollisionTypes(const common::CVector3f &position, float radius) override {
        ground_probes_.push_back({.position = position, .radius = radius});
        if (probe_results_.empty()) {
            return ground_height_;
        }
        const SProbeResult result = probe_results_.front();
        probe_results_.pop_front();
        ground_type_ = result.ground_type;
        return result.height;
    }

    [[nodiscard]] int getCollisionGroundType() const override {
        return ground_type_;
    }

    [[nodiscard]] const common::CVector3f &getCameraPosition() const override {
        return camera_position_;
    }

    void setCameraPosition(const common::CVector3f &position) {
        camera_position_ = position;
    }

    [[nodiscard]] bool wasLastSwitchAreaInvalid() const override {
        return last_switch_area_invalid_;
    }

    void setLastSwitchAreaInvalid(bool invalid) {
        last_switch_area_invalid_ = invalid;
    }

    [[nodiscard]] const SFog &getActiveFog() const override {
        return active_fog_;
    }

    // Unless told otherwise, still and not cold.
    void setActiveFog(const SFog &fog) {
        active_fog_ = fog;
    }

    // The level every point takes, noting each point asked about.
    int calculateSpatialLighting(const common::CVector3i &world_position,
                                 const std::optional<common::CVector3i> &surface_normal) override {
        lit_points_.push_back({.world_position = world_position, .surface_normal = surface_normal});
        return spatial_level_;
    }

    void setSpatialLevel(int level) {
        spatial_level_ = level;
    }

    // The light given; without one it is an error.
    [[nodiscard]] CDemonLight &getFlashlight() const override {
        if (flashlight_ == nullptr) {
            throw std::logic_error("CFakeActorSet::getFlashlight - no flashlight given");
        }
        return *flashlight_;
    }

    void setFlashlight(CDemonLight &flashlight) {
        flashlight_ = &flashlight;
    }

    // Each light added in turn, as many times as it was added.
    void addDynamicLight(CDemonLight &light) override {
        dynamic_lights_.push_back(&light);
    }

    [[nodiscard]] const std::vector<CDemonLight *> &getDynamicLights() const {
        return dynamic_lights_;
    }

    // Each globe added in turn, as many times as it was added.
    void addCoronaGlobe(CDemonGlobe &globe) override {
        corona_globes_.push_back(&globe);
    }

    [[nodiscard]] const std::vector<CDemonGlobe *> &getCoronaGlobes() const {
        return corona_globes_;
    }

    // Each globe queued in turn, as many times as it was queued.
    void addQueuedCoronaGlobe(CDemonGlobe &globe) override {
        queued_corona_globes_.push_back(&globe);
    }

    [[nodiscard]] const std::vector<CDemonGlobe *> &getQueuedCoronaGlobes() const {
        return queued_corona_globes_;
    }

    struct SLitPoint {
        common::CVector3i world_position;
        std::optional<common::CVector3i> surface_normal;
    };

    [[nodiscard]] const std::vector<SLitPoint> &getLitPoints() const {
        return lit_points_;
    }

    // A still fog at the temperature.
    [[nodiscard]] static SFog fogAt(float temperature) {
        SFog fog;
        fog.temperature = temperature;
        return fog;
    }

    // What a ground probe finds: the height and what the ground is made of.
    struct SProbeResult {
        float height = 0.0F;
        int ground_type = 0;
    };

    // What each probe in turn finds; those past the last find the ground setGround gave.
    void setProbeResults(std::vector<SProbeResult> results) {
        probe_results_.assign(results.begin(), results.end());
    }

    float testCylinderCollision(float start_x, float start_z, float dir_x, float dir_z,
                                float radius, float bottom_y, float top_y) override {
        sweeps_.push_back({.start_x = start_x,
                           .start_z = start_z,
                           .dir_x = dir_x,
                           .dir_z = dir_z,
                           .radius = radius,
                           .bottom_y = bottom_y,
                           .top_y = top_y,
                           .ignored = ignored_});
        if (sweeps_.size() > sweep_results_.size()) {
            return kNothingSwept;
        }
        const SSweepResult &result = sweep_results_[sweeps_.size() - 1];
        collision_actor_ = result.actor;
        collision_normal_ = result.normal;
        return result.along;
    }

    // What a raycast finds: how far along it something is met, and what is met there.
    struct SRayResult {
        float along = 0.0F;
        CDemonActor *actor = nullptr;
        common::CVector3f impact{};
        common::CVector3f normal{};
        int ground_type = 0;
        int part = SActorRayHit::kNone;
        int bone = SActorRayHit::kNone;
    };

    // A raycast asked of the set, what it was cast for and the actors it passed by.
    struct SRaycast {
        common::CVector3f start;
        common::CVector3f end;
        ERayType ray_type = ERayType::kBody;
        std::vector<CDemonActor *> ignored;
    };

    // What each raycast in turn finds; those past the last meet nothing.
    void setRayResults(std::vector<SRayResult> results) {
        ray_results_ = std::move(results);
    }

    [[nodiscard]] const std::vector<SRaycast> &getRaycasts() const {
        return raycasts_;
    }

    float raycast(const common::CVector3f &start_pos, const common::CVector3f &end_pos) override {
        raycasts_.push_back(
            {.start = start_pos, .end = end_pos, .ray_type = ray_type_, .ignored = ignored_});
        if (raycasts_.size() > ray_results_.size()) {
            return kNothingSwept;
        }
        const SRayResult &result = ray_results_[raycasts_.size() - 1];
        collision_actor_ = result.actor;
        collision_normal_ = result.normal;
        ground_type_ = result.ground_type;
        impact_position_ = result.impact;
        collision_part_ = result.part;
        collision_bone_ = result.bone;
        return result.along;
    }

    [[nodiscard]] const common::CVector3f &getRayOrigin() const override {
        return raycasts_.back().start;
    }

    [[nodiscard]] const common::CVector3f &getRayTarget() const override {
        return raycasts_.back().end;
    }

    [[nodiscard]] const common::CVector3f &getImpactPosition() const override {
        return impact_position_;
    }

    [[nodiscard]] int getCollisionPart() const override {
        return collision_part_;
    }

    [[nodiscard]] int getCollisionBone() const override {
        return collision_bone_;
    }

    void init() override {
        ++inits_;
        ignored_.clear();
        ray_type_ = ERayType::kBody;
    }

    [[nodiscard]] CDemonActor *getCollisionActor() const override {
        return collision_actor_;
    }

    [[nodiscard]] const common::CVector3f &getCollisionNormal() const override {
        return collision_normal_;
    }

    // A ground probe asked of the set.
    struct SGroundProbe {
        common::CVector3f position;
        float radius = 0.0F;
    };

    // A sweep asked of the set, and the actors it passed by.
    struct SSweep {
        float start_x = 0.0F;
        float start_z = 0.0F;
        float dir_x = 0.0F;
        float dir_z = 0.0F;
        float radius = 0.0F;
        float bottom_y = 0.0F;
        float top_y = 0.0F;
        std::vector<CDemonActor *> ignored;
    };

    // What a sweep finds: how far along it something is met, the actor met and the push back.
    struct SSweepResult {
        float along = 0.0F;
        CDemonActor *actor = nullptr;
        common::CVector3f normal;
    };

    // How far along a sweep that meets nothing meets it.
    static constexpr float kNothingSwept = 1.01F;

    // What each sweep in turn finds; those past the last meet nothing.
    void setSweepResults(std::vector<SSweepResult> results) {
        sweep_results_ = std::move(results);
    }

    [[nodiscard]] const std::vector<SSweep> &getSweeps() const {
        return sweeps_;
    }

    [[nodiscard]] int getInits() const {
        return inits_;
    }

    void setProcessingActor(CDemonActor *actor) {
        processing_actor_ = actor;
    }

    // What every ground probe finds: the height, the actor met there and the ground's normal.
    void setGround(float height, CDemonActor *actor, const common::CVector3f &normal) {
        ground_height_ = height;
        collision_actor_ = actor;
        collision_normal_ = normal;
    }

    // Pushes less pops: zero once every push is popped.
    [[nodiscard]] int getRaytraceStateDepth() const {
        return ray_state_depth_;
    }

    [[nodiscard]] const std::vector<CDemonActor *> &getIgnored() const {
        return ignored_;
    }

    [[nodiscard]] int getCollisionsEnabled() const {
        return collisions_enabled_;
    }

    [[nodiscard]] const std::vector<SGroundProbe> &getGroundProbes() const {
        return ground_probes_;
    }

private:
    std::vector<CDemonActor *> actors_;
    std::vector<CCharacter *> characters_;
    std::vector<CEnemy *> enemies_;
    std::vector<CWayPoint *> waypoints_;
    std::vector<CDemonActor *> threats_;
    std::vector<common::CVector3f> blocked_ends_;
    std::vector<std::pair<common::CVector3f, common::CVector3f>> tested_lines_;
    std::vector<ERayType> tested_ray_types_;
    std::optional<float> voxel_wall_x_;
    mutable std::vector<std::pair<common::CVector3f, common::CVector3f>> voxel_lines_;
    ERayType ray_type_ = ERayType::kBody;
    std::vector<std::string> camera_names_;
    int selected_camera_index_ = -1;
    bool last_switch_area_invalid_ = false;
    std::vector<SCameraSwitch> camera_switches_;
    int cooldowns_cleared_ = 0;
    CFloorGeometry floor_;
    CVoxelField voxels_;
    std::vector<CDemonActor *> cast_;
    std::vector<CDemonActor *> transferred_;
    std::vector<SFakeBlow> blows_;
    CDemonActor *processing_actor_ = nullptr;
    std::deque<SProbeResult> probe_results_;
    int ground_type_ = 0;
    common::CVector3f camera_position_;
    SFog active_fog_ = fogAt(SFog::kDefaultTemperature);
    int spatial_level_ = 0;
    std::vector<SLitPoint> lit_points_;
    CDemonLight *flashlight_ = nullptr;
    std::vector<CDemonLight *> dynamic_lights_;
    std::vector<CDemonGlobe *> corona_globes_;
    std::vector<CDemonGlobe *> queued_corona_globes_;
    int ray_state_depth_ = 0;
    std::vector<CDemonActor *> ignored_;
    int collisions_enabled_ = 0;
    std::vector<SGroundProbe> ground_probes_;
    std::vector<SSweep> sweeps_;
    std::vector<SSweepResult> sweep_results_;
    std::vector<SRaycast> raycasts_;
    std::vector<SRayResult> ray_results_;
    common::CVector3f impact_position_;
    int collision_part_ = SActorRayHit::kNone;
    int collision_bone_ = SActorRayHit::kNone;
    int inits_ = 0;
    float ground_height_ = 0.0F;
    CDemonActor *collision_actor_ = nullptr;
    common::CVector3f collision_normal_;
};

} // namespace nocturne::core
