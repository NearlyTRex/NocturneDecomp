#include "common/math/extendedfloat.h"
#include "common/text/scan.h"
#include "common/text/scanformat.h"
#include "core/charactr/character.h"
#include "core/script/commandchecks.h"
#include "core/script/script.h"
#include "core/script/script_functions.h"
#include "core/sound/sound.h"

#include <cstddef>
#include <expected>
#include <format>
#include <optional>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

using common::CExtendedFloat;

// The longest name setSpeaker takes.
constexpr std::size_t kMaxSpeakerName = 100;
// A line whose sound is missing lasts this long, and this long again for each character of its
// caption.
constexpr double kMissingSoundSeconds = 0.40000000000000002;
constexpr double kSecondsPerCharacter = 0.02;

// Worked at the x87's precision.
float getMissingSoundLength(std::string_view caption) {
    return ((CExtendedFloat(static_cast<double>(caption.size())) *
             CExtendedFloat(kSecondsPerCharacter)) +
            CExtendedFloat(kMissingSoundSeconds))
        .toFloat();
}

} // namespace

// A line lasts as long as setSayTimeOverride said, or the number its sound is, or its sound's
// own length; a sound that is missing is still played, its line timed by its caption. Only a
// line timed by its sound plays it. Checking, only the speaker is taken, and followed: the line
// isn't shown, timed or played.
// The original also kept the last speaker, which nothing read.
// deferred: noting a missing sound in the script's pick list, with the script editor
// deferred: the script quirks' caption, silence and length for a hero the line wasn't recorded
//   for, such as the gas room's lines (the decomp's script_quirks,
//   NOCTURNE_AUTHENTIC_SCRIPT_QUIRKS), with CNetGame's sessions, which bring the other heroes
// deferred: the network camera's focus, with CNetGame's sessions (the decomp's
//   NOCTURNE_AUTHENTIC_NETPLAY)
// nocedit 0x0055ff00
CScript::LineResult CScript::startDialogLine(std::string_view speaker, std::string_view sound_name,
                                             std::string_view dialog_text) {
    bool plays = false;
    float length = 0.0F;
    if (say_time_override_) {
        length = *say_time_override_;
    } else if (const std::optional<float> number = common::scanFloat(sound_name)) {
        length = *number;
    } else {
        length = owners_.sound.getSoundDuration(sound_name);
        if (length < 0.0F) {
            length = getMissingSoundLength(dialog_text);
        }
        plays = !checking_;
    }
    const auto actor = getActor(speaker, CCharacter::kType, owners_.mission, owners_.events);
    if (!actor) {
        speaker_ = nullptr;
        if (!actor.error().by_variable) {
            return std::unexpected(actor.error().message);
        }
        return 0.0F;
    }
    speaker_ = static_cast<CCharacter *>(*actor);
    followSpeaker();
    if (checking_) {
        return length;
    }
    current_message_ = dialog_text;
    speaker_->setSpeechTimer(length);
    if (plays) {
        line_sound_ = owners_.sound.playDialogSound(sound_name);
    }
    return length;
}

// nocedit 0x00560140
void CScript::setSpeaker(const CDemonActor *actor) {
    if (actor != speaker_) {
        return;
    }
    speaker_ = nullptr;
    current_message_.clear();
}

void CScript::followSpeaker() {
    if (!focus_actor_locked_ && speaker_ != focus_actor_) {
        focus_actor_changed_ = true;
        focus_actor_ = speaker_;
    }
}

// The line is started once; while the script holds on it, it isn't started again.
CScript::CommandResult CScript::say(SStatement &statement, const DialogLineResult &line) {
    if (!line) {
        return std::unexpected(line.error());
    }
    if (!line_length_) {
        const LineResult length = startDialogLine(line->speaker, line->sound, line->text);
        if (!length) {
            return std::unexpected(length.error());
        }
        line_length_ = *length;
    }
    if (!statement.running) {
        return {};
    }
    if (processTimer(*line_length_, statement.time_remaining)) {
        setSpeaker(speaker_);
    } else {
        statement.end = EScriptStepEnd::Holds;
    }
    return {};
}

CScript::CommandResult CScript::startSaying(const DialogLineResult &line) {
    if (!line) {
        return std::unexpected(line.error());
    }
    const LineResult length = startDialogLine(line->speaker, line->sound, line->text);
    if (!length) {
        return std::unexpected(length.error());
    }
    return {};
}

// "(speaker, sound, caption)". The original's scan of "speaker, sound," had to take five
// characters, which "a,b," falls short of.
CScript::DialogLineResult CScript::parseSay(SStatement &statement) {
    constexpr std::size_t kMaxArgument = 500;
    constexpr std::size_t kMinScan = 5;
    const std::expected<std::string, std::string> argument =
        parseArgument(statement.rest, kMaxArgument);
    if (!argument) {
        return std::unexpected(argument.error());
    }
    std::string speaker;
    std::string sound;
    const std::optional<std::size_t> taken =
        common::scanPrefix(*argument, "%[^,], %[^,], ", speaker, sound);
    if (!taken || *taken < kMinScan) {
        return std::unexpected("Error parsing speaker and wav arguments");
    }
    return SDialogLine{.speaker = std::string(trimString(speaker)),
                       .sound = std::string(trimString(sound)),
                       .text =
                           std::string(skipWhitespace(std::string_view(*argument).substr(*taken)))};
}

// "(line)", a line of the dialogue database. A line it doesn't hold is the Stranger's, saying
// so.
CScript::DialogLineResult CScript::parseDbSay(SStatement &statement) const {
    std::string line;
    if (const CommandResult scanned =
            consumeScanned(statement, common::scanPrefix(statement.rest, "(%[^)])", line),
                           "Error parsing dbSay arguments");
        !scanned) {
        return std::unexpected(scanned.error());
    }
    const std::string_view name = trimString(line);
    const SDialogEntry *entry = findDialogEntry(name);
    if (entry == nullptr) {
        return SDialogLine{.speaker = "$",
                           .sound = std::string(name),
                           .text = std::format("[Can't find {} in database]", name)};
    }
    return SDialogLine{.speaker = entry->speaker, .sound = entry->sound_file, .text = entry->text};
}

CScript::CommandResult CScript::checkSay(CScript &script, SStatement &statement) {
    return script.say(statement, parseSay(statement));
}

CScript::CommandResult CScript::checkStartSay(CScript &script, SStatement &statement) {
    return script.startSaying(parseSay(statement));
}

CScript::CommandResult CScript::checkDbSay(CScript &script, SStatement &statement) {
    return script.say(statement, script.parseDbSay(statement));
}

CScript::CommandResult CScript::checkDbStartSay(CScript &script, SStatement &statement) {
    return script.startSaying(script.parseDbSay(statement));
}

// "()" names no one. The speaker is taken, and followed, while checking too, as the original
// took it; one missing through a variable leaves no speaker.
CScript::CommandResult CScript::checkSetSpeaker(CScript &script, SStatement &statement) {
    const std::expected<std::string, std::string> name =
        parseArgument(statement.rest, kMaxSpeakerName);
    if (!name) {
        return std::unexpected(name.error());
    }
    script.speaker_ = nullptr;
    if (!name->empty()) {
        const auto actor =
            getActor(*name, CCharacter::kType, statement.owners.mission, statement.owners.events);
        if (!actor) {
            if (!actor.error().by_variable) {
                return std::unexpected(actor.error().message);
            }
            statement.rest = {};
            return {};
        }
        script.speaker_ = static_cast<CCharacter *>(*actor);
    }
    script.followSpeaker();
    return {};
}

// Either "()" or "(seconds)", with whitespace anywhere around them. Running, lines last that
// long from then on, or, with none or less than none, as long as their sounds.
CScript::CommandResult CScript::checkSetSayTimeOverride(CScript &script, SStatement &statement) {
    constexpr std::string_view kError = "Error parsing setSayTimeOverride parameters.";
    if (CommandResult opened =
            consumeScanned(statement, common::scanPrefix(statement.rest, " ( "), kError);
        !opened) {
        return opened;
    }
    std::optional<float> seconds;
    if (statement.rest.starts_with(')')) {
        statement.rest.remove_prefix(1);
    } else {
        float value = 0.0F;
        if (CommandResult parsed = consumeScanned(
                statement, common::scanPrefix(statement.rest, "%f )", value), kError);
            !parsed) {
            return parsed;
        }
        // NaN isn't below 0, so the original timed lines by it.
        if (!(value < 0.0F)) {
            seconds = value;
        }
    }
    if (statement.running) {
        script.say_time_override_ = seconds;
    }
    return {};
}

} // namespace nocturne::core
