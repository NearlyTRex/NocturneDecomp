#include "common/error/error.h"
#include "common/text/ascii.h"
#include "common/text/scanformat.h"
#include "common/text/textscanner.h"
#include "core/actor/actor_functions.h"
#include "core/actor/demonactor.h"
#include "core/actor/savetext.h"
#include "core/game/game.h"
#include "core/mission/demonmission.h"
#include "core/script/script.h"
#include "shape/edittool/editortools.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <format>
#include <optional>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

// The version saveState writes.
constexpr int kStateVersion = 6;
// What a reference to no actor is written as.
constexpr std::string_view kNoActor = "(none)";
// The versions that first held whether heroes can be hurt, whether enemies attack, the call
// stack, the focus lock and the script's checksum.
constexpr int kAllowDamageVersion = 2;
constexpr int kAllowAttackVersion = 3;
constexpr int kCallStackVersion = 4;
constexpr int kFocusLockVersion = 5;
constexpr int kChecksumVersion = 6;
// The headed lines between the wait's timer and the focus actor that aren't kept.
constexpr int kPassedOverLines = 2;
// What a timer that isn't running is written as; any time below 0 is read so.
constexpr float kNoTimer = -1.0F;

// The letterbox mode of that value; one the game doesn't have is none.
ELetterbox toLetterbox(int value) {
    switch (value) {
    case static_cast<int>(ELetterbox::On):
        return ELetterbox::On;
    case static_cast<int>(ELetterbox::Bottom):
        return ELetterbox::Bottom;
    default:
        return ELetterbox::Off;
    }
}

// A heading and a flag, which is left as it was when there is no number.
bool readFlag(common::CTextScanner &scanner, bool fallback) {
    scanner.skipLine();
    int value = fallback ? 1 : 0;
    common::scanFormat(scanner, "%d\n", value);
    return value != 0;
}

} // namespace

// Each actor is written quoted by name, or as "(none)", as the original's writeActorReference
// wrote it, and a timer that isn't running as -1. The speaker and the line's sound's time aren't
// kept yet, so they are written as none and 0.
// deferred: the speaker and the sound's time, with setSpeaker and startDialogLine
// dropped: writeActorReference, its quoted name or "(none)" written in place here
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
    save.write(std::format("// cmdTimer\n{:g}\n// dialogWavTime\n0\n// whoIsSpeaking\n\"{}\"\n",
                           static_cast<double>(wait_timer_.value_or(kNoTimer)), kNoActor));
    const std::string_view focus =
        focus_actor_ == nullptr ? kNoActor : std::string_view(focus_actor_->getActorName());
    save.write(std::format("// focusActor\n\"{}\"\n// focusActorLocked\n{}\n", focus,
                           focus_actor_locked_ ? 1 : 0));
    save.write(std::format("// callStack count, list\n{}\n", call_stack_.size()));
    for (const std::size_t line : call_stack_) {
        save.write(std::format("{}\n", line));
    }
    save.write(std::format("// CRC\n{}\n", computeChecksum()));
}

// A letterbox mode the game doesn't have is read as none, and a focus lock other than 0 as
// locked. The speaker and the line's sound's time aren't kept yet, so they are passed over.
// deferred: the speaker and the sound's time, with setSpeaker and startDialogLine
// nocedit 0x00560820
// bw1 0x0054b3e0
// bw2 0x0052a0d0
// bw3 0x00530ad0
void CScript::loadState(common::CTextScanner &scanner) {
    CGame &game = owners_.game;
    scanner.skipLine();
    int version = 0;
    common::scanFormat(scanner, "%d\n", version);
    if (version > kStateVersion) {
        common::displayErrorAndQuit("CScript::loadState - file version is newer than .EXE");
    }
    scanner.skipLine();
    int letterbox = 0;
    common::scanFormat(scanner, "%d\n", letterbox);
    game.letterbox_mode = toLetterbox(letterbox);
    if (version >= kAllowDamageVersion) {
        game.allow_damage = readFlag(scanner, game.allow_damage);
    }
    if (version >= kAllowAttackVersion) {
        game.allow_enemy_attack = readFlag(scanner, game.allow_enemy_attack);
    }
    scanner.skipLine();
    common::scanFormat(scanner, "%f\n", letterbox_extension_);
    scanner.skipLine();
    int next_cmd = 0;
    common::scanFormat(scanner, "%d\n", next_cmd);
    next_cmd_ = static_cast<std::size_t>(std::max(next_cmd, 0));
    scanner.skipLine();
    current_message_.clear();
    common::scanFormat(scanner, "\"%[^\"]", current_message_);
    common::scanFormat(scanner, "\"\n");
    scanner.skipLine();
    float wait_timer = kNoTimer;
    common::scanFormat(scanner, "%f\n", wait_timer);
    wait_timer_ = wait_timer < 0.0F ? std::nullopt : std::optional<float>(wait_timer);
    // The sound's time and the speaker.
    for (int line = 0; line < kPassedOverLines; ++line) {
        scanner.skipLine();
        scanner.skipLine();
    }
    scanner.skipLine();
    focus_actor_ = readActorReference(scanner);
    if (version >= kFocusLockVersion) {
        focus_actor_locked_ = readFlag(scanner, focus_actor_locked_);
    }
    if (version >= kCallStackVersion) {
        scanner.skipLine();
        int count = 0;
        common::scanFormat(scanner, "%d\n", count);
        call_stack_.clear();
        for (int index = 0; index < count; ++index) {
            int line = 0;
            common::scanFormat(scanner, "%d\n", line);
            call_stack_.push_back(static_cast<std::size_t>(std::max(line, 0)));
        }
    }
    if (version >= kChecksumVersion) {
        scanner.skipLine();
        const std::string_view saved = scanner.readLine();
        if (saved != std::to_string(computeChecksum())) {
            owners_.editor_tools.showWarning(
                "The script you were using when this game was\nsaved is different from the "
                "script currently\nin use.  There may be problems running the script.");
        }
    }
}

// A name, or "(none)", in quotes; an actor the mission doesn't have is none too.
// nocedit 0x00560760
// bw1 0x0054b320
// bw2 0x0052a010
// bw3 0x00530a10
CDemonActor *CScript::readActorReference(common::CTextScanner &scanner) const {
    std::string name;
    common::scanFormat(scanner, "\"%[^\"]\"\n", name);
    if (name.empty() || common::equalsIgnoringAsciiCase(name, kNoActor)) {
        return nullptr;
    }
    return owners_.mission.findActorByName(name);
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
