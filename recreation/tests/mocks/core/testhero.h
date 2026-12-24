#pragma once

#include "common/math/vector3f.h"
#include "core/actor/demonactortype.h"
#include "core/charactr/deathstate.h"
#include "core/hero/hero.h"

#include <memory>
#include <utility>

namespace nocturne::core {

// A new CTestHero, for a mission or save that lists one by class.
inline std::unique_ptr<CDemonActor> makeTestHero(CActor &classes);

inline const CDemonActorType kTestHeroType =
    makeActorType("CTestHero", &CHero::kType, &makeTestHero, 1);

// A hero from the last mission, its items set up there, which counts how often it is set up, is
// as dead and as armed as the test says, draws nothing, and does nothing else of its own but set
// up its items.
class CTestHero : public CHero {
public:
    explicit CTestHero(CActor &classes) : CHero(classes) {
        getInventory().setupItems();
        // His pistol's panel, shown as he took it, long faded.
        getInventory().updateInventory(CInventory::kDisplaySeconds);
    }

    [[nodiscard]] const CDemonActorType &getActorType() const override {
        return kTestHeroType;
    }

    int renderOpaque(const SActorRenderOwners & /*owners*/) override {
        return 0;
    }

    int renderTransparent(const SActorRenderOwners & /*owners*/) override {
        return 0;
    }

    // Only its items, read again from a save, are set up.
    void setup() override {
        ++setups;
        getInventory().setupItems();
    }

    void updateCollisionData(CDemonSet & /*set*/) override {}

    void drawWeapon(int /*drawn*/) override {}

    int isWeaponDrawn() override {
        return weapon_drawn;
    }

    void setWalkTarget(CDemonActor *target, float min_distance, float max_distance) override {
        walk_target = target;
        walk_distances = {min_distance, max_distance};
    }

    EDeathState getDeathState() override {
        return death_state;
    }

    [[nodiscard]] bool isFlashlightOn() const override {
        return flashlight_on;
    }

    int setups = 0;
    CDemonActor *walk_target = nullptr;
    std::pair<float, float> walk_distances;
    EDeathState death_state = EDeathState::DEATH_STATE_ALIVE;
    int weapon_drawn = 0;
    bool flashlight_on = false;
};

inline std::unique_ptr<CDemonActor> makeTestHero(CActor &classes) {
    return std::make_unique<CTestHero>(classes);
}

} // namespace nocturne::core
