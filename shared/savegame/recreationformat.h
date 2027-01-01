#pragma once

#include "savegame/save.h"

#include <string>
#include <string_view>

namespace nocturne::savegame {

// The recreation's format: research/30-save_games/spec-recreation.md.

// What its text starts with, before the format's version.
inline constexpr std::string_view kRecreationTextStart = "nsav ";

std::string writeRecreationText(const SSave &save);
SReadResult readRecreationText(std::string_view text);

} // namespace nocturne::savegame
