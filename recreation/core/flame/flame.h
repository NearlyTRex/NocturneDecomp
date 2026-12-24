#pragma once

#include "common/math/vector3f.h"
#include "core/actor/demonactor.h"
#include "core/dglobe/demonglobe.h"
#include "core/fwd.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>

namespace nocturne::core {

// A torch, candle or blue flame that events light and put out, and that can set heroes and
// enemies alight.
class CFlame : public CDemonActor {
public:
    static const CDemonActorType kType;
    // Of its animation.
    static constexpr float kAnimationFrames = 8.0F;

    explicit CFlame(CActor &classes);
    ~CFlame() override;
    CFlame(const CFlame &) = delete;
    CFlame &operator=(const CFlame &) = delete;
    CFlame(CFlame &&) = delete;
    CFlame &operator=(CFlame &&) = delete;

    void setup() override;
    void process(float delta_time) override;
    int renderTransparent(const SActorRenderOwners &owners) override;
    void renderBackground(int layer_flag, const SActorRenderOwners &owners) override;
    // From the flame's base, a tenth of a unit below it to a tenth above its height.
    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override;
    ECollisionType getCollisionType(SCollisionInfo *collision_info) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;

    void hide();

    // Width, height and depth.
    [[nodiscard]] const common::CVector3f &getFlameSize() const;
    [[nodiscard]] EFlameType getFlameType() const;
    [[nodiscard]] float getGlobeScalar() const;
    void setFlameSize(const common::CVector3f &flame_size);
    // None, for a flame that lights nothing around it.
    void setGlobeScalar(float globe_scalar);
    // The conditions that light it and put it out; empty for none.
    [[nodiscard]] const std::string &getOnEvent() const;
    [[nodiscard]] const std::string &getOffEvent() const;
    [[nodiscard]] bool isFlameOn() const;
    [[nodiscard]] float getIntensity() const;
    [[nodiscard]] float getRandomness() const;
    [[nodiscard]] bool burnsHero() const;
    [[nodiscard]] bool burnsEnemies() const;
    [[nodiscard]] bool isVisible() const;
    // Frames of its eight-frame animation, from 0 to 8.
    [[nodiscard]] float getAnimationTime() const;
    // Whether its frames are drawn mirrored, chosen as it is set up.
    [[nodiscard]] bool isTextureFlipped() const;
    // Whether it drew its corona in the last backdrop, which keeps its torch sound playing.
    [[nodiscard]] bool hasCorona() const;
    // Its light, set up each frame it burns.
    [[nodiscard]] const CDemonGlobe &getGlobe() const;

private:
    static std::unique_ptr<CDemonActor> create(CActor &classes);

    void lightOrPutOut();
    void throwSparks();
    void keepTorchSoundPlaying();
    // Whether the character's cylinder stands within the flame's reach.
    [[nodiscard]] bool reaches(CDemonActor &character) const;
    void burnNextEnemy();
    // A lit torch of more than unit size, unless a flame within 5 already draws one.
    [[nodiscard]] bool drawsCorona() const;
    // Whether its size by its globe scalar passes one, for its globe's corona.
    [[nodiscard]] bool queuesGlobe() const;
    void updateGlobe();

    CActor &classes_;
    bool texture_flipped_ = false;
    common::CVector3f flame_size_{.x = 1.0F, .y = 2.0F, .z = 1.0F};
    float animation_time_;
    EFlameType which_flame_;
    float globe_scalar_ = 1.0F;
    CDemonGlobe globe_;
    bool flame_state_ = true;
    std::string on_event_;
    std::string off_event_;
    float intensity_ = 0.5F;
    float randomness_ = 0.05F;
    bool burn_hero_ = false;
    bool burn_enemy_ = false;
    bool is_visible_ = true;
    // Until a backdrop has tested it.
    bool tests_visibility_ = true;
    bool corona_ = false;
    std::uint32_t sfx_handle_ = 0;
    // Each frame tests one enemy, in the set's order.
    std::size_t enemy_burn_index_ = 0;
};

} // namespace nocturne::core
