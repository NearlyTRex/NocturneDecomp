#pragma once

#include "savegame/save.h"

#include <string>
#include <string_view>

namespace nocturne::savegame {

// The four original games' formats: research/30-save_games/spec-nocturne.md and its siblings.

// How a game writes its saves.
struct SOriginalLayout {
    // The game's id, as SSave::game has it.
    std::string_view game;
    int save_version = 0;
    int set_state_version = 0;
    // 0 for a game with no field notes.
    int field_notes_version = 0;
    // Without its dot.
    std::string_view extension;
};

// The layout of one of the four games; null for any other id.
const SOriginalLayout *findOriginalLayout(std::string_view game);

// The text the game would write, and nothing else: what its layout has no room for is left out.
// Lines end in LF alone.
std::string writeOriginalText(const SSave &save, const SOriginalLayout &layout);

// That text for the recreation or the decompilation to load: what the layout has no room for goes
// in blocks after the last section.
std::string writeTextWithBlocks(const SSave &save, const SOriginalLayout &layout);

// A text any of the games wrote, with the recreation's or the decompilation's blocks after it. The
// game is taken from the layout, or is the one given where that doesn't say. A version 4 save's
// own gore isn't kept.
SReadResult readOriginalText(std::string_view text, std::string_view game);

} // namespace nocturne::savegame
