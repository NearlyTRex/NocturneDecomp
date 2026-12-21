#include "common/error/error.h"
#include "common/text/scanformat.h"
#include "core/charactr/character.h"
#include "core/charactr/deathstate.h"
#include "core/game/game.h"
#include "core/mission/demonmission.h"
#include "core/script/commandchecks.h"
#include "core/script/script.h"
#include "core/script/script_functions.h"
#include "core/sound/sound.h"
#include "engine/package/gamecontent.h"
#include "shape/edittool/editortools.h"

#include <algorithm>
#include <cstddef>
#include <expected>
#include <format>
#include <optional>
#include <string>

namespace nocturne::core {
namespace {

// Seconds the breakpoint's message shows for.
constexpr float kBreakPointSeconds = 5.0F;
// gosubs a script may be inside at once.
constexpr std::size_t kMaxCallDepth = 8;
// The longest message debug and gtfo show, one shorter than the original's buffer.
constexpr std::size_t kMaxText = 300;
// The longest mission chainToMission names, one shorter than the original's buffer.
constexpr std::size_t kMaxMissionName = 200;
// Steps a cinematic's skip may take before it is taken for a loop.
constexpr int kMaxSkipSteps = 300;

} // namespace

// The original's loop warning in BW1 and BW3 was given no line for its format's. A stopped
// script runs again while a cinematic skips. The commands that wait each take their share of the
// frame's time, the run ending once none is left.
// deferred: a step at a time in script debug, the script stopping after each, with the script
//   debug keys
// A command in the run that takes the heroes' controls is noted for the play loop. A speaker that
// is dying or dead has its line's sound killed, its caption left to run out.
// dropped: getGameDeltaTime, which only read the game's delta time, CGame::getDeltaTimeFloat here
// nocedit 0x00559960
// bw1 0x005437f0
// bw2 0x005216e0
// bw3 0x00528e00
void CScript::process() {
    checking_ = false;
    if (parsed_lines_.empty()) {
        return;
    }
    input_taken_ = false;
    if (owners_.game.skipping_cinematic) {
        state_ = EState::Running;
    }
    runFrame();
    if (speaker_ != nullptr && speaker_->getDeathState() != EDeathState::DEATH_STATE_ALIVE) {
        owners_.sound.killSound(line_sound_);
    }
}

void CScript::runFrame() {
    float time_remaining = owners_.game.getDeltaTimeFloat();
    const int max_steps =
        owners_.game.getContent().script.value_or(engine::SScriptRun{}).steps_per_frame;
    std::size_t index = next_cmd_;
    for (int steps = 0; steps < max_steps; ++steps) {
        if (time_remaining <= 0.0F || state_ == EState::Stopped || mission_ended_) {
            return;
        }
        index = next_cmd_;
        const StepResult result = step(time_remaining);
        if (!result) {
            const SScriptLine &line = parsed_lines_[index];
            owners_.editor_tools.showError(
                std::format("Error processing script.\nLine: {}\nText: {}\nWhat's wrong: {}\n",
                            line.line_number, line.text, result.error()));
            state_ = EState::Stopped;
        } else if (*result != EScriptStepEnd::Done) {
            return;
        }
    }
    if (!loop_warning_shown_) {
        owners_.editor_tools.showError(
            std::format("!WARNING!  Infinite loop detected in script at line {}",
                        parsed_lines_[index].line_number));
        loop_warning_shown_ = true;
    }
}

// The wait's timer and the line's length are run out, so a say holding on its line ends at once.
// nocedit 0x005602b0
// bw1 0x0054ae10
// bw2 0x00529b00
// bw3 0x00530500
void CScript::resetDialogState() {
    setSpeaker(speaker_);
    wait_timer_ = 0.0F;
    line_length_ = 0.0F;
}

// The original reported the line after the last step, past the script's end after an overrun;
// here the last line then. BW1-3's error and loop quit were given nothing for their formats'.
// nocedit 0x005602e0
// bw1 0x0054ae40
// bw2 0x00529b30
// bw3 0x00530530
bool CScript::skipCinematic() {
    const std::optional<std::size_t> label = skip_label_;
    if (!label) {
        return false;
    }
    resetDialogState();
    next_cmd_ = *label;
    int steps = 0;
    while (owners_.game.letterbox_mode != ELetterbox::Off && !mission_ended_) {
        const std::size_t index = next_cmd_;
        float time_remaining = kStepSeconds;
        if (const StepResult result = step(time_remaining); !result) {
            const SScriptLine &line = parsed_lines_[index];
            owners_.editor_tools.showError(std::format(
                "Error processing script to skip cinematic.\nLine: {}\nText: {}\nWhat's "
                "wrong: {}\n",
                line.line_number, line.text, result.error()));
        }
        ++steps;
        if (steps > kMaxSkipSteps) {
            const std::size_t next = std::min(next_cmd_, parsed_lines_.size() - 1);
            common::displayErrorAndQuit(
                std::format("Infinite loop detected trying to skip cinematic, at script line {}",
                            parsed_lines_[next].line_number));
        }
    }
    return true;
}

// nocedit 0x005600c0
// nocturne 0x00504b70
// bw1 0x0054ac20
// bw2 0x00529910
// bw3 0x00530310
bool CScript::processTimer(float delta_time, float &time_remaining) {
    if (delta_time < 0.0F) {
        common::displayErrorAndQuit("CScript::processTimer - invalidTimeToWait");
    }
    const float timer = wait_timer_.value_or(delta_time);
    if (timer <= time_remaining) {
        time_remaining -= timer;
        wait_timer_ = 0.0F;
        return true;
    }
    wait_timer_ = timer - time_remaining;
    time_remaining = 0.0F;
    return false;
}

// "(seconds)": running, the script holds on it until that many seconds have passed.
CScript::CommandResult CScript::checkWait(CScript &script, SStatement &statement) {
    float seconds = 0.0F;
    if (CommandResult parsed =
            consumeScanned(statement, common::scanPrefix(statement.rest, "(%f)", seconds),
                           "Error parsing time value on wait statament");
        !parsed) {
        return parsed;
    }
    if (statement.running && !script.processTimer(seconds, statement.time_remaining)) {
        statement.end = EScriptStepEnd::Holds;
    }
    return {};
}

// Running, the statement after it is skipped: an if's other branch.
CScript::CommandResult CScript::checkElse(CScript &script, SStatement &statement) {
    const std::optional<std::size_t> after = script.skipCommands(script.next_cmd_, false);
    if (!after) {
        return std::unexpected(std::format(
            "Can't skip next command after else statement on line {}", statement.line_number));
    }
    if (statement.running) {
        script.next_cmd_ = *after;
    }
    return {};
}

std::expected<std::size_t, std::string> CScript::findJumpLabel(SStatement &statement) const {
    const std::optional<std::size_t> label = findLabelIndex(statement.rest);
    if (!label) {
        return std::unexpected(std::format("Undefined label {} used in {} statement on line {}",
                                           statement.rest, statement.command,
                                           statement.line_number));
    }
    statement.rest = {};
    return *label;
}

CScript::CommandResult CScript::checkGoto(CScript &script, SStatement &statement) {
    const std::expected<std::size_t, std::string> label = script.findJumpLabel(statement);
    if (!label) {
        return std::unexpected(label.error());
    }
    if (statement.running) {
        script.next_cmd_ = *label;
    }
    return {};
}

// Running, the line after it is kept for return to come back to.
CScript::CommandResult CScript::checkGosub(CScript &script, SStatement &statement) {
    const std::expected<std::size_t, std::string> label = script.findJumpLabel(statement);
    if (!label) {
        return std::unexpected(label.error());
    }
    if (!statement.running) {
        return {};
    }
    if (script.call_stack_.size() >= kMaxCallDepth) {
        return std::unexpected(
            std::format("Call stack overflow detected on script line {}.", statement.line_number));
    }
    script.call_stack_.push_back(script.next_cmd_);
    script.next_cmd_ = *label;
    return {};
}

CScript::CommandResult CScript::checkReturn(CScript &script, SStatement &statement) {
    if (!statement.running) {
        return {};
    }
    if (script.call_stack_.empty()) {
        return std::unexpected(
            std::format("Return without gosub detected on script line {}.", statement.line_number));
    }
    script.next_cmd_ = script.call_stack_.back();
    script.call_stack_.pop_back();
    return {};
}

// Running, the frame's run ends past it.
CScript::CommandResult CScript::checkIdle(CScript & /*script*/, SStatement &statement) {
    if (statement.running) {
        statement.end = EScriptStepEnd::Yields;
    }
    return {};
}

// Running, the script stops, saying where.
CScript::CommandResult CScript::checkBreakPoint(CScript &script, SStatement &statement) {
    if (statement.running) {
        statement.owners.game.displayMessage(
            std::format("Script breakpoint reached at line {}", statement.line_number),
            kBreakPointSeconds);
        script.state_ = EState::Stopped;
    }
    return {};
}

// Running, the message is shown, with its line.
CScript::CommandResult CScript::checkDebug(CScript & /*script*/, SStatement &statement) {
    const std::expected<std::string, std::string> text = parseArgument(statement.rest, kMaxText);
    if (!text) {
        return std::unexpected(text.error());
    }
    if (statement.running) {
        statement.owners.editor_tools.showMessage(
            std::format("Script debug message at line {}:\n{}", statement.line_number, *text));
    }
    return {};
}

// Running, the mission ends, the script held on it.
CScript::CommandResult CScript::checkEnd(CScript &script, SStatement &statement) {
    if (statement.running) {
        script.mission_ended_ = true;
        statement.end = EScriptStepEnd::Holds;
    }
    return {};
}

// Running, the mission ends and asks for the named one next, the script held on it.
CScript::CommandResult CScript::checkChainToMission(CScript &script, SStatement &statement) {
    const std::expected<std::string, std::string> name =
        parseArgument(statement.rest, kMaxMissionName);
    if (!name) {
        return std::unexpected(name.error());
    }
    if (statement.running) {
        statement.owners.mission.setMissionName(trimString(*name));
        script.mission_ended_ = true;
        statement.end = EScriptStepEnd::Holds;
    }
    return {};
}

// Running, the mission ends with the message shown as an error, the script held on it.
CScript::CommandResult CScript::checkGtfo(CScript &script, SStatement &statement) {
    const std::expected<std::string, std::string> text = parseArgument(statement.rest, kMaxText);
    if (!text) {
        return std::unexpected(text.error());
    }
    if (statement.running) {
        statement.owners.editor_tools.showError(std::format(
            "Script GTFO at line {}:\n{}\nTerminating mission.", statement.line_number, *text));
        script.mission_ended_ = true;
        statement.end = EScriptStepEnd::Holds;
    }
    return {};
}

CScript::CommandResult CScript::endAct(CScript &script, SStatement &statement, EActEnd end,
                                       std::string_view error) {
    if (CommandResult parsed =
            consumeScanned(statement, common::scanPrefix(statement.rest, " ( )"), error);
        !parsed) {
        return parsed;
    }
    if (statement.running) {
        statement.owners.game.act_end = end;
        script.mission_ended_ = true;
        statement.end = EScriptStepEnd::Holds;
    }
    return {};
}

// "()": running, the mission ends on the act's stats.
CScript::CommandResult CScript::checkFinishedAct(CScript &script, SStatement &statement) {
    return endAct(script, statement, EActEnd::Finished, "Error parsing finishedAct command");
}

// "()": running, the mission ends on the credits.
CScript::CommandResult CScript::checkRollCredits(CScript &script, SStatement &statement) {
    return endAct(script, statement, EActEnd::Credits, "Error parsing rollCredits command");
}

} // namespace nocturne::core
