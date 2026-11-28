#pragma once

#include <string>

namespace nocturne::core {

// The wind a set blows, louder the farther the ground and the sky are from the camera, as
// Nocturne's castle's: the sound it plays.
struct SSetWind {
    std::string sound = "wind-ctl.wav";

    bool operator==(const SSetWind &) const = default;
};

// The water a set laps, louder the more of it shows, as Nocturne's dungeon's: the sound it plays,
// and the loudest it gets.
struct SSetWater {
    std::string sound = "water-2.wav";
    float loudest = 0.7F;

    bool operator==(const SSetWater &) const = default;
};

// A kind of noise that passes along a moving vehicle: its sound, its chance against the other
// kinds' and the quiet's, its share of the vehicle's level, and the units a spread is.
struct SVehicleNoiseKind {
    std::string sound;
    int chance = 0;
    float share = 0.0F;
    float spread = 0.0F;

    bool operator==(const SVehicleNoiseKind &) const = default;
};

// The noises passing along a moving vehicle: how fast they run along z and how far from the set's
// origin they stop, the seconds between them, the most at once, the quiet's chance against the
// kinds', and the spreads behind and ahead of the listener they start within.
struct SVehicleNoises {
    float speed = 30.0F;
    float reach = 510.0F;
    float soonest = 1.0F;
    float latest = 5.0F;
    int most = 10;
    int quiet_chance = 1;
    float behind = 3.0F;
    float ahead = 2.0F;

    bool operator==(const SVehicleNoises &) const = default;
};

// A moving vehicle the set is aboard, as Nocturne's train: what is heard outside it, its rumble,
// how far over the listener a roof puts them inside, the level inside and outside, the outside's
// own volume, the rumble's share of the level, and the noises that pass along it, the rail's
// sound a stem that "int" or "ext" follows, for inside or outside, then ".wav".
struct SSetVehicle {
    std::string outside = "trainext.wav";
    std::string rumble = "railnoiz.wav";
    float roof = 20.0F;
    float inside_level = 0.4F;
    float outside_level = 0.7F;
    float outside_volume = 0.4F;
    float rumble_share = 1.5F;
    SVehicleNoises noises;
    SVehicleNoiseKind rail{.sound = "rail?", .chance = 2, .share = 0.6F, .spread = 25.0F};
    SVehicleNoiseKind bump{.sound = "bump?.wav", .chance = 2, .share = 0.8F, .spread = 20.0F};

    bool operator==(const SSetVehicle &) const = default;
};

} // namespace nocturne::core
