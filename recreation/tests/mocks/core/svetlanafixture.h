#pragma once

#include "tests/mocks/core/charactermodelfixture.h"

#include <array>
#include <format>
#include <string_view>

namespace nocturne::core {

// Svetlana's cape and hair, of no points, on the fixture's disk, with her bones, parts and
// motions for her model.
class CSvetlanaFixture : public CCharacterModelFixture {
protected:
    // Her bones after the root, in skeleton order: so bone n is the nth here, from 1.
    static constexpr auto kBones = std::to_array<std::string_view>(
        {"Bip01 Spine", "Bip01 Spine2", "Bip01 head", "Bip01 L Clavicle", "Bip01 R Clavicle",
         "Bip01 L UpperArm", "Bip01 R UpperArm", "Bip01 L ForeArm", "Bip01 R ForeArm",
         "Bip01 L Hand", "Bip01 R Hand", "Bip01 L Thigh", "Bip01 R Thigh", "Bip01 L Calf",
         "Bip01 R Calf", "Bip01 L Foot", "Bip01 R Foot", "Bipblade01", "BipR14"});
    static constexpr auto kParts =
        std::to_array<std::string_view>({"body", "lblade01", "rblade02"});
    // Her motions, each in the state SVETLANA.SKL gives it: so state n is the nth here, from 0.
    static constexpr auto kMotions = std::to_array<std::string_view>(
        {"stand",   "walk",     "run",        "backup",    "damage1",    "damage2",    "damage3",
         "draw",    "die",      "dead",       "fstance",   "fdamage1",   "fdamage2",   "fdamage3",
         "lattack", "rattack",  "pushoff",    "throw",     "bigthrow",   "getgrabbed", "examine",
         "bow",     "headache", "standtosit", "sitloop",   "sittostand", "longjump",   "castlejump",
         "convo1",  "convo2",   "convo3",     "convo4",    "convo5",     "convo6",     "convo7",
         "convo8",  "convo9",   "sitconvo1",  "sitconvo2", "sitconvo3",  "sitconvo4"});

    CSvetlanaFixture() {
        first_motion_in_state_zero_ = true;
        for (const std::string_view cloth : {"svetcape", "svethair"}) {
            givenFile(std::format("models\\{}.cth", cloth),
                      std::format("//\n{}\n//\nnone.kfm\n//\n1,1,1,1,1,1,1,1\n//\n1\n//\n0\n//\n0\n"
                                  "//\n//\n0\n",
                                  cloth == "svetcape" ? 3 : 2));
        }
    }

    // Her model, of her bones and parts, the motions in their states, as the model named.
    void givenSvetlanaModel(std::string_view model) {
        givenCharacterModel(model, kBones, kParts, "", kMotions);
    }
};

} // namespace nocturne::core
