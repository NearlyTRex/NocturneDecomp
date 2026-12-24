#pragma once

#include "common/fwd.h"
#include "core/fwd.h"
#include "core/weapon/weapon.h"

#include <cstdint>
#include <memory>

namespace nocturne::core {

// The heroes' gun.
class CGun : public CWeapon {
public:
    static const CDemonActorType kType;

    explicit CGun(CActor &classes);
    ~CGun() override;
    CGun(const CGun &) = delete;
    CGun &operator=(const CGun &) = delete;
    CGun(CGun &&) = delete;
    CGun &operator=(CGun &&) = delete;

    [[nodiscard]] const CDemonActorType &getActorType() const override;
    // A shot along the gun, through up to four of what it meets, with its flash, sound and shell.
    // Nothing, the round kept, with someone it can't hurt in the way.
    int fire() override;
    // Drawn anew for each hit.
    float getDamage() override;

private:
    // What a shot did to what it met.
    enum class EShotResult : std::uint8_t { GoesOn, Stops, Refused };

    static std::unique_ptr<CDemonActor> create(CActor &classes);

    // From behind the muzzle, so a target closer than it is met; whether it was let off.
    bool shoot(const common::CVector3f &muzzle);
    EShotResult strike(CDemonActor *target, bool first);
    EShotResult strikeCharacter(CCharacter &character, bool first);
    void strikeTrigger(CTrigger &trigger);
    void throwShell();
};

} // namespace nocturne::core
