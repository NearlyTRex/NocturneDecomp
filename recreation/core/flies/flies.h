#pragma once

#include "common/math/vector3f.h"
#include "core/actor/demonactor.h"
#include "core/fwd.h"
#include "platform/mrgltexturebasic.h"

#include <array>
#include <cstddef>
#include <memory>
#include <vector>

namespace nocturne::core {

// A swarm of flies about a place, or about an actor it follows.
class CFlies : public CDemonActor {
public:
    static const CDemonActorType kType;
    // The most in a swarm.
    static constexpr std::size_t kMaxFlies = 200;

    // Twenty flies, following nothing.
    explicit CFlies(CActor &classes);
    ~CFlies() override;
    CFlies(const CFlies &) = delete;
    CFlies &operator=(const CFlies &) = delete;
    CFlies(CFlies &&) = delete;
    CFlies &operator=(CFlies &&) = delete;

    // Each fly somewhere in the swarm's box.
    void setup() override;
    // Only while it was last drawn in view.
    void process(float delta_time) override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override;
    ECollisionType getCollisionType(SCollisionInfo *collision_info) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;

    // From none, so many more gathering about the actor, so many a minute.
    void gatherAbout(CDemonActor &actor, int gather_count, float flies_per_minute);
    // Following nothing, if it followed the actor.
    void forgetActor(const CDemonActor &actor);

    [[nodiscard]] const CDemonActor *getFollowedActor() const;
    [[nodiscard]] std::size_t getFlyCount() const;
    // Where the fly of that number is, in the swarm's own space.
    [[nodiscard]] common::CVector3f getFlyPosition(std::size_t fly) const;

private:
    static constexpr std::size_t kDefaultFlies = 20;
    static constexpr float kDefaultBoxSize = 5.0F;

    // On its way from the second point to the third, t of the way there.
    struct SFly {
        std::array<common::CVector3f, 4> control_points;
        float t = 0.0F;
    };

    static std::unique_ptr<CDemonActor> create(CActor &classes);

    [[nodiscard]] SFly makeFly();
    // Somewhere in the box, low more often than high; from a point, 1 to 4 away from it.
    [[nodiscard]] common::CVector3f generateRandomPoint(const common::CVector3f *from);
    // To where the actor it follows is, the flies trailing half the way behind.
    void follow();
    void gather(float delta_time);
    void drawFlies(const SActorRenderOwners &owners);

    CActor &classes_;
    platform::SMRGLTextureBasic texture_{.texture_name = "BBWHITE.RAW"};
    std::vector<SFly> flies_;
    CDemonActor *followed_actor_ = nullptr;
    // How many are still to come, the seconds between them and until the next.
    int gather_count_ = 0;
    float gather_time_ = 0.0F;
    float gather_timer_ = 0.0F;
    // The box's width, height and depth, its foot at the swarm's place.
    common::CVector3f box_size_{.x = kDefaultBoxSize, .y = kDefaultBoxSize, .z = kDefaultBoxSize};
    bool visible_ = true;
};

} // namespace nocturne::core
