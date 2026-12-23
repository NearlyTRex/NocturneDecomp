#pragma once

#include "common/math/vector3f.h"
#include "core/actor/actorrayhit.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/collisioninfo.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/box/boundingbox3d.h"

#include <functional>
#include <optional>
#include <utility>

namespace nocturne::core {

// An actor of whatever class record the test gives it, whose archive() and render functions do
// what the test says, and which counts how often it is set up and its collision data updated.
class CTestActor : public CDemonActor {
public:
    explicit CTestActor(const CDemonActorType &type) : type_(type) {}
    // One that plays its sounds, and looks for its ground, where the classes do.
    CTestActor(const CDemonActorType &type, const CActor &classes)
        : CDemonActor(classes), type_(type) {}

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return type_;
    }

    void setup() override {
        ++setup_count_;
    }

    void updateCollisionData(CDemonSet & /*set*/) override {
        ++collision_updates_;
    }

    // As the test sets it: none unless told otherwise, with the collision given for any ray.
    ECollisionType getCollisionType(SCollisionInfo *collision_info) override {
        asked_ray_type = collision_info->ray_type;
        const ERayType ray_type = collision_info->ray_type;
        *collision_info = collision;
        collision_info->ray_type = ray_type;
        return collision_type;
    }

    ECollisionType collision_type = ECollisionType::kNone;
    SCollisionInfo collision;
    // What the ray last asked about was cast for; none before the first.
    std::optional<ERayType> asked_ray_type;

    // Where its own shape is met, as the test says, else as every actor is.
    float customRayIntersect(common::CVector3f *ray_origin, common::CVector3f *ray_direction,
                             common::CVector3f *out_normal) override {
        if (!custom_hit.has_value()) {
            return CDemonActor::customRayIntersect(ray_origin, ray_direction, out_normal);
        }
        *out_normal = custom_hit->normal;
        return custom_hit->along;
    }

    std::optional<SActorRayHit> custom_hit;

    // Without one, the actor processes as every actor does.
    void process(float delta_time) override {
        if (on_process_) {
            on_process_(delta_time);
            return;
        }
        CDemonActor::process(delta_time);
    }

    void onProcess(std::function<void(float)> on_process) {
        on_process_ = std::move(on_process);
    }

    // The path map kept at it, none unless a test gives it one.
    [[nodiscard]] CPathMap *getPathMap() override {
        return path_map;
    }

    CPathMap *path_map = nullptr;

    // The bounds the test gives it, else those every actor has.
    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override {
        if (!bounds.has_value()) {
            return CDemonActor::getBoundingBox(out_box);
        }
        *out_box = *bounds;
        return out_box;
    }

    std::optional<CBoundingBox3D> bounds;

    using CDemonActor::setProcessDisabled;
    using CDemonActor::setProcessOrder;

    [[nodiscard]] int getSetupCount() const {
        return setup_count_;
    }

    [[nodiscard]] int getCollisionUpdates() const {
        return collision_updates_;
    }

    void archive(CActorArchive &actor_archive) override {
        if (on_archive_) {
            on_archive_(actor_archive);
        }
    }

    void onArchive(std::function<void(CActorArchive &)> on_archive) {
        on_archive_ = std::move(on_archive);
    }

    // Without one, the actor draws its background as every actor does.
    void renderBackground(int layer_flag, const SActorRenderOwners &owners) override {
        render_owners_.emplace(owners);
        if (on_render_background_) {
            on_render_background_(layer_flag);
            return;
        }
        CDemonActor::renderBackground(layer_flag, owners);
    }

    // What its background was last drawn with; none before the first.
    [[nodiscard]] const std::optional<SActorRenderOwners> &getRenderOwners() const {
        return render_owners_;
    }

    void onRenderBackground(std::function<void(int)> on_render_background) {
        on_render_background_ = std::move(on_render_background);
    }

    // Without one, the actor draws nothing opaque or tinted, as every actor does.
    int renderOpaque(const SActorRenderOwners &owners) override {
        return on_render_opaque_ ? on_render_opaque_() : CDemonActor::renderOpaque(owners);
    }

    int renderTransparent(const SActorRenderOwners &owners) override {
        return on_render_transparent_ ? on_render_transparent_()
                                      : CDemonActor::renderTransparent(owners);
    }

    void onRenderOpaque(std::function<int()> on_render_opaque) {
        on_render_opaque_ = std::move(on_render_opaque);
    }

    void onRenderTransparent(std::function<int()> on_render_transparent) {
        on_render_transparent_ = std::move(on_render_transparent);
    }

private:
    const CDemonActorType &type_;
    std::function<void(CActorArchive &)> on_archive_;
    std::function<void(float)> on_process_;
    std::function<void(int)> on_render_background_;
    std::function<int()> on_render_opaque_;
    std::function<int()> on_render_transparent_;
    std::optional<SActorRenderOwners> render_owners_;
    int setup_count_ = 0;
    int collision_updates_ = 0;
};

// A base class, one derived from it, one derived from that, and an unrelated one.
inline constexpr CDemonActorType kTestBaseType = makeActorType("CTestBase", nullptr, nullptr, 1);
inline constexpr CDemonActorType kTestMiddleType =
    makeActorType("CTestMiddle", &kTestBaseType, nullptr, 1);
inline constexpr CDemonActorType kTestLeafType =
    makeActorType("CTestLeaf", &kTestMiddleType, nullptr, 1);
inline constexpr CDemonActorType kTestOtherType = makeActorType("CTestOther", nullptr, nullptr, 1);

} // namespace nocturne::core
