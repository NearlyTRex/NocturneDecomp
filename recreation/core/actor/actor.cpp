#include "core/actor/actor.h"

#include "common/math/fixed.h"
#include "common/random/watcomrandom.h"
#include "core/game/game.h"

#include <bit>

namespace nocturne::core {
namespace {

// 1/32767 and just over 2^-24, as the original stores them.
constexpr float kCrtRandomScale = std::bit_cast<float>(0x38000100U);
constexpr float kSimRandomScale = std::bit_cast<float>(0x33800001U);
// Widens the range so the top value is drawn as often as the others.
constexpr double kRandomIntSpan = 0.99999;

float drawCrtUnitFloat(common::CWatcomRandom &crt_random) {
    return static_cast<float>(static_cast<double>(crt_random.rand()) * kCrtRandomScale);
}

float scaleToRange(float unit, float min_value, float max_value) {
    const auto span = static_cast<float>(static_cast<double>(max_value) - min_value);
    return static_cast<float>((static_cast<double>(unit) * span) + min_value);
}

int scaleToIntRange(float unit, int min_value, int max_value) {
    const double span =
        static_cast<double>(common::wrappingSubtract(max_value, min_value)) + kRandomIntSpan;
    const int value = common::truncateToInt((static_cast<double>(unit) * span) + min_value);
    if (value < min_value) {
        return min_value;
    }
    if (value > max_value) {
        return max_value;
    }
    return value;
}

} // namespace

CActor::CActor(CGame &game, common::CWatcomRandom &crt_random, IDeformableModels &models,
               IKeyFramedModels &keyframed_models, IEventConditions &events, IActorSet &set,
               IActorMission &mission, sound::ISfxPlayer &sfx, IActorSounds &sounds,
               IFireEffects &fire_effects, IGoreEffects &gore_effects, engine::CConsole &console)
    : game_(game), crt_random_(crt_random), models_(models), keyframed_models_(keyframed_models),
      events_(events), set_(set), mission_(mission), sfx_(sfx), sounds_(sounds),
      fire_effects_(fire_effects), gore_effects_(gore_effects), console_(console) {
    registerActorClasses();
}

IEventConditions &CActor::getEvents() const {
    return events_;
}

IActorSet &CActor::getSet() const {
    return set_;
}

IActorMission &CActor::getMission() const {
    return mission_;
}

sound::ISfxPlayer &CActor::getSfx() const {
    return sfx_;
}

IActorSounds &CActor::getSounds() const {
    return sounds_;
}

IFireEffects &CActor::getFireEffects() const {
    return fire_effects_;
}

IGoreEffects &CActor::getGoreEffects() const {
    return gore_effects_;
}

engine::CConsole &CActor::getConsole() const {
    return console_;
}

IDeformableModels &CActor::getModels() const {
    return models_;
}

IKeyFramedModels &CActor::getKeyFramedModels() const {
    return keyframed_models_;
}

const engine::CDosIo &CActor::getDosIo() const {
    return game_.getDosIo();
}

CGame &CActor::getGame() const {
    return game_;
}

CPathMaps &CActor::getPathMaps() {
    return path_maps_;
}

int CActor::getSimRand() {
    if (game_.is_processing != 0) {
        return static_cast<int>(generateRandomValue() &
                                static_cast<std::uint32_t>(common::CWatcomRandom::kRandMax));
    }
    return crt_random_.rand();
}

// nocedit 0x0040cb90
void CActor::setRandomSeed(std::uint32_t seed_value) {
    random_seed_value_ = seed_value;
}

// nocedit 0x0040cba0
std::uint32_t CActor::generateRandomValue() {
    random_seed_value_ = ((random_seed_value_ * 0x2ff0bdU) + 1U) & 0xffffffU;
    return random_seed_value_;
}

float CActor::drawUnitFloat() {
    if (game_.is_processing != 0) {
        return static_cast<float>(static_cast<double>(generateRandomValue()) * kSimRandomScale);
    }
    return drawCrtUnitFloat(crt_random_);
}

// Draws off the sim stream while a frame runs and the CRT's outside one, as the enhanced game's
// game and off-frame doors do (the decomp's NOCTURNE_AUTHENTIC_RNG), here and in getRandomInt
// and randomChance.
// deferred: each draw counted and logged by its caller for the desync audit, and an off-frame
//   draw reported, with CNetGame's sim trace (the decomp's NOCTURNE_AUTHENTIC_RNG)
// nocedit 0x0040cc10
float CActor::getRandomFloatFromRange(float min_value, float max_value) {
    return scaleToRange(drawUnitFloat(), min_value, max_value);
}

float CActor::getCosmeticFloatFromRange(float min_value, float max_value) {
    return drawCosmeticFloatFromRange(crt_random_, min_value, max_value);
}

float drawCosmeticFloatFromRange(common::CWatcomRandom &crt_random, float min_value,
                                 float max_value) {
    return scaleToRange(drawCrtUnitFloat(crt_random), min_value, max_value);
}

int CActor::getCosmeticRand() {
    return crt_random_.rand();
}

// Draws as getRandomFloatFromRange does (the decomp's NOCTURNE_AUTHENTIC_RNG).
// deferred: each draw counted and logged by its caller for the desync audit, and an off-frame
//   draw reported, with CNetGame's sim trace (the decomp's NOCTURNE_AUTHENTIC_RNG)
// nocedit 0x0040cc70
int CActor::getRandomInt(int min_value, int max_value) {
    return scaleToIntRange(drawUnitFloat(), min_value, max_value);
}

int CActor::getCosmeticInt(int min_value, int max_value) {
    return scaleToIntRange(drawCrtUnitFloat(crt_random_), min_value, max_value);
}

// A NaN threshold counts as a hit, as the original's unordered compare sets the carry.
// Draws as getRandomFloatFromRange does (the decomp's NOCTURNE_AUTHENTIC_RNG).
// deferred: each draw counted and logged by its caller for the desync audit, and an off-frame
//   draw reported, with CNetGame's sim trace (the decomp's NOCTURNE_AUTHENTIC_RNG)
// nocedit 0x0040cd10
int CActor::randomChance(float probability_threshold) {
    return drawUnitFloat() >= probability_threshold ? 0 : 1;
}

bool CActor::isCosmeticChance(float probability_threshold) {
    return drawCrtUnitFloat(crt_random_) < probability_threshold;
}

} // namespace nocturne::core
