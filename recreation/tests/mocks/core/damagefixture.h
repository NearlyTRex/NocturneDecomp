#pragma once

#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/charactr/damagetype.h"
#include "core/skeleton/deformablemodelinstance.h"
#include "tests/mocks/core/charactermodelfixture.h"

#include <gmock/gmock.h>

#include <array>
#include <cstddef>
#include <format>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// Characters struck blows, their models on the fixture's disk with a motion in each state.
class CDamageFixture : public CCharacterModelFixture {
protected:
    static constexpr std::array<std::string_view, 1> kHead = {"Bip01 Head"};

    // The character's model loaded, with a state for each name: motion n in state n.
    void givenStates(CCharacter &character, const std::vector<std::string> &names) {
        first_motion_in_state_zero_ = true;
        motion_names_.clear();
        for (std::size_t state = 0; state < names.size(); ++state) {
            motion_names_.push_back(std::format("motion{}", state));
        }
        for (std::size_t state = 0; state < names.size(); ++state) {
            state_names_[motion_names_[state]] = names[state];
        }
        const std::vector<std::string_view> motions(motion_names_.begin(), motion_names_.end());
        givenCharacterModel(character.getModel().getModelName(), kHead, kOnePart, "", motions);
        character.getModel().preCache();
        play(character, 0);
        // The views don't outlive the names.
        state_names_.clear();
    }

    // That many states, of names that say nothing.
    void givenStates(CCharacter &character, int count) {
        std::vector<std::string> names;
        for (int state = 0; state < count; ++state) {
            names.push_back(std::format("STATE{}", state));
        }
        givenStates(character, names);
    }

    // In the state, and sent to no other.
    static void play(CCharacter &character, int state) {
        character.getModel().jumpToMotion(state, 0.0F);
        character.getModel().setDesiredState(-1, false);
    }

    // The state it was last sent to, or -1.
    [[nodiscard]] static int wanted(CCharacter &character) {
        return character.getModel().getStateIndex();
    }

    // What it did is in the blow.
    SDamageInfo strike(CCharacter &character, float amount,
                       EDamageType damage_type = EDamageType::kAttackGeneric) {
        SDamageInfo damage;
        damage.damage_amount = amount;
        damage.damage_type = damage_type;
        character.processDamage(&damage);
        return damage;
    }

    void expectSound(const CCharacter &character, std::string_view sound, int times = 1) {
        EXPECT_CALL(actor_sounds_, playActorSound(&character, ::testing::Eq(sound), ::testing::_))
            .Times(times)
            .WillRepeatedly(::testing::Return(kCry));
    }

    void expectFlies(CCharacter &character, int count, float per_minute, int times = 1) {
        EXPECT_CALL(gore_effects_, spawnFliesOnActor(::testing::Ref(character), count, per_minute))
            .Times(times);
    }

    // The handle of the sounds expectSound expects.
    static constexpr std::uint32_t kCry = 7;

private:
    std::vector<std::string> motion_names_;
};

} // namespace nocturne::core
