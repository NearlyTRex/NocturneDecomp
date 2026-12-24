#pragma once

#include "common/fwd.h"
#include "core/fwd.h"
#include "core/path/path.h"
#include "engine/fwd.h"
#include "sound/fwd.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace nocturne::core {

// actor.cpp's shared state: the actor classes missions can name, and the game's random draws.
// Those come off its sim stream while a sim frame runs and off the CRT's stream outside one; only
// the sim stream is seeded alike on every machine. The actors it makes find their models, the
// events they ask about and run, the set and mission they are in, where they play their sounds and
// show their shots' and flames' effects and bleed, the console they write notes to, and the path
// maps they find their way by, in it.
class CActor {
public:
    // The most actor classes there can be.
    static constexpr std::size_t kMaxActorTypes = 200;

    // Registers the actor classes ported so far.
    CActor(CGame &game, common::CWatcomRandom &crt_random, IDeformableModels &models,
           IKeyFramedModels &keyframed_models, IEventConditions &events, IActorSet &set,
           IActorMission &mission, sound::ISfxPlayer &sfx, IActorSounds &sounds,
           IFireEffects &fire_effects, IGoreEffects &gore_effects, engine::CConsole &console);

    // More than kMaxActorTypes is fatal.
    void registerActorClass(const CDemonActorType &type);
    // The class whose name has the same hash, letters and digits in either case; null when none.
    [[nodiscard]] const CDemonActorType *getActorClassByName(std::string_view class_name) const;
    // A new actor of the named class; fatal when the class is unknown or can't be created.
    [[nodiscard]] std::unique_ptr<CDemonActor> createActorByName(std::string_view class_name);
    [[nodiscard]] std::size_t getActorClassCount() const;
    // In the order they were registered.
    [[nodiscard]] std::span<const CDemonActorType *const> getActorClasses() const;
    // Forgets the versions a file saved its classes' fields in, so each reads as version 1.
    void resetActorTypeInfo();
    void setSavedVersion(const CDemonActorType &type, int saved_version);
    // The version the file being read saved the class's fields in.
    [[nodiscard]] int getSavedVersion(const CDemonActorType &type) const;

    void setRandomSeed(std::uint32_t seed_value);
    [[nodiscard]] float getRandomFloatFromRange(float min_value, float max_value);
    // Off the CRT's stream even in a sim frame, for a value that never reaches the simulation, so
    // drawing it can't put netplay out of step.
    [[nodiscard]] float getCosmeticFloatFromRange(float min_value, float max_value);
    // The CRT's rand, off its stream as the cosmetic float is.
    [[nodiscard]] int getCosmeticRand();
    // As getRandomInt and randomChance draw, off that stream too.
    [[nodiscard]] int getCosmeticInt(int min_value, int max_value);
    [[nodiscard]] bool isCosmeticChance(float probability_threshold);
    // A draw past either end is clamped to it.
    [[nodiscard]] int getRandomInt(int min_value, int max_value);
    // 1 when a draw from 0 to 1 falls below the threshold.
    [[nodiscard]] int randomChance(float probability_threshold);
    // The CRT's rand where the simulation draws it: in a sim frame off the sim stream, within
    // rand's range, so netplay agrees on it; outside one off the CRT's stream.
    [[nodiscard]] int getSimRand();

    [[nodiscard]] IDeformableModels &getModels() const;
    [[nodiscard]] IKeyFramedModels &getKeyFramedModels() const;
    [[nodiscard]] IEventConditions &getEvents() const;
    // The set the actors are in.
    [[nodiscard]] IActorSet &getSet() const;
    // The mission the actors are in.
    [[nodiscard]] IActorMission &getMission() const;
    // Where the actors play their sounds.
    [[nodiscard]] sound::ISfxPlayer &getSfx() const;
    // Where they play sounds by name.
    [[nodiscard]] IActorSounds &getSounds() const;
    // Where they show the effects of their shots and flames.
    [[nodiscard]] IFireEffects &getFireEffects() const;
    // Where they bleed.
    [[nodiscard]] IGoreEffects &getGoreEffects() const;
    // Where they write their notes for the developers.
    [[nodiscard]] engine::CConsole &getConsole() const;
    // Where the game reads its files from.
    [[nodiscard]] const engine::CDosIo &getDosIo() const;
    // Its options, which some actors follow, and its status bars, which characters post.
    [[nodiscard]] CGame &getGame() const;
    // The path maps the actors find their way by.
    [[nodiscard]] CPathMaps &getPathMaps();

private:
    void registerActorClasses();
    // 24 bits.
    std::uint32_t generateRandomValue();
    // 0 to 1 from whichever stream is current.
    float drawUnitFloat();

    CGame &game_;
    common::CWatcomRandom &crt_random_;
    IDeformableModels &models_;
    IKeyFramedModels &keyframed_models_;
    IEventConditions &events_;
    IActorSet &set_;
    IActorMission &mission_;
    sound::ISfxPlayer &sfx_;
    IActorSounds &sounds_;
    IFireEffects &fire_effects_;
    IGoreEffects &gore_effects_;
    engine::CConsole &console_;
    std::uint32_t random_seed_value_ = 0;
    std::vector<const CDemonActorType *> registrations_;
    // Only the classes the file listed; the rest read as version 1.
    std::unordered_map<const CDemonActorType *, int> saved_versions_;
    CPathMaps path_maps_{*this};
};

// From min_value to max_value off the CRT's stream, as getRandomFloatFromRange draws outside a
// sim frame, for what never reaches the simulation.
[[nodiscard]] float drawCosmeticFloatFromRange(common::CWatcomRandom &crt_random, float min_value,
                                               float max_value);

} // namespace nocturne::core
