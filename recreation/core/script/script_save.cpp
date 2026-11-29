#include "core/actor/actor_functions.h"
#include "core/actor/demonactor.h"
#include "core/actor/savetext.h"
#include "core/game/game.h"
#include "core/script/script.h"

#include <cstddef>
#include <cstdint>
#include <format>
#include <string_view>

namespace nocturne::core {
namespace {

// The version saveState writes.
constexpr int kStateVersion = 6;
// What a reference to no actor is written as.
constexpr std::string_view kNoActor = "(none)";

} // namespace

// Each actor is written quoted by name, or as "(none)", as the original's writeActorReference
// wrote it. The speaker, the focus lock and the line's and its sound's times aren't kept yet, so
// they are written as none, unlocked and 0.
// deferred: the speaker, the focus lock and those times, with setSpeaker, setFocusActor and
//   processTimer
// nocedit 0x00560b50
// bw1 0x0054b710
// bw2 0x0052a400
// bw3 0x00530e00
void CScript::saveState(CSaveText &save) const {
    const CGame &game = owners_.game;
    save.write(std::format("// CScript version\n{}\n// gGame->letterboxMode\n{}\n"
                           "// gGame->allowDamageFlag\n{}\n// gGame->allowEnemyAttackFlag\n{}\n",
                           kStateVersion, static_cast<int>(game.letterbox_mode),
                           game.allow_damage ? 1 : 0, game.allow_enemy_attack ? 1 : 0));
    save.write(std::format("// letterBoxBlackT\n{:g}\n// nextCmd\n{}\n// currentMessage\n\"{}\"\n",
                           static_cast<double>(letterbox_extension_), next_cmd_, current_message_));
    save.write(
        std::format("// cmdTimer\n0\n// dialogWavTime\n0\n// whoIsSpeaking\n\"{}\"\n", kNoActor));
    const std::string_view focus =
        focus_actor_ == nullptr ? kNoActor : std::string_view(focus_actor_->getActorName());
    save.write(std::format("// focusActor\n\"{}\"\n// focusActorLocked\n0\n", focus));
    save.write(std::format("// callStack count, list\n{}\n", call_stack_.size()));
    for (const std::size_t line : call_stack_) {
        save.write(std::format("{}\n", line));
    }
    save.write(std::format("// CRC\n{}\n", computeChecksum()));
}

// nocedit 0x00560d80
// bw1 0x0054b940
// bw2 0x0052a630
// bw3 0x00531030
std::uint32_t CScript::computeChecksum() const {
    std::uint32_t crc = 0;
    for (const SScriptLine &line : parsed_lines_) {
        for (const char character : line.text) {
            crc32ProcessByte(&crc, static_cast<std::uint8_t>(character));
        }
    }
    return crc;
}

} // namespace nocturne::core
