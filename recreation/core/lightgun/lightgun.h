#pragma once

#include "core/fwd.h"
#include "core/weapon/weapon.h"
#include "sound/fwd.h"

#include <cstdint>
#include <memory>

namespace nocturne::core {

// The heroes' light gun, whose beam burns the creatures light hurts. The virtual functions not
// ported yet quit when called.
class CLightGun : public CWeapon {
public:
    static const CDemonActorType kType;

    explicit CLightGun(CActor &classes);
    ~CLightGun() override;
    CLightGun(const CLightGun &) = delete;
    CLightGun &operator=(const CLightGun &) = delete;
    CLightGun(CLightGun &&) = delete;
    CLightGun &operator=(CLightGun &&) = delete;

    void process(float delta_time) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    int fire() override;
    float getDamage() override;
    void renderAimBeam() override;

    // From 0, drained, to 1, full.
    [[nodiscard]] float getChargeRatio() const;
    // From 0, drained, to kFullCharge.
    [[nodiscard]] float getChargeLevel() const;

    static constexpr float kFullCharge = 30.0F;

private:
    static std::unique_ptr<CDemonActor> create(CActor &classes);

    sound::ISfxPlayer &sfx_;
    // The hum it charges with while in hand.
    std::uint32_t sfx_handle_ = 0;
    float charge_ratio_ = 1.0F;
    float charge_level_ = kFullCharge;
};

} // namespace nocturne::core
