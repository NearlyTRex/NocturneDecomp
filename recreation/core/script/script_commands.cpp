#include "common/text/ascii.h"
#include "common/text/scan.h"
#include "common/text/scanformat.h"
#include "core/event/eventlist.h"
#include "core/game/game.h"
#include "core/script/commandchecks.h"
#include "core/script/script.h"
#include "core/script/script_functions.h"
#include "core/set/demonset.h"
#include "core/setutil/3dscamera.h"
#include "core/sound/sound.h"
#include "engine/dosio/dosio.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <expected>
#include <format>
#include <iterator>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {
namespace {

using Result = CScript::CommandResult;

// The longest argument each command takes is one shorter than the original's buffer for it.
constexpr std::size_t kMaxShortArgument = 100;
constexpr std::size_t kMaxText = 300;
constexpr std::size_t kMaxDisplayMessage = 0x400;
// setTimeFactor's range: faster than stopped, up to four times the normal speed.
constexpr float kMaxTimeFactor = 4.0F;

// A command that takes nothing: anything after its name is extra.
Result checkNothing(CScript & /*script*/, SScriptStatement & /*statement*/) {
    return {};
}

// Running, the iris opens on the script's focus.
Result checkBeginFadeIn(CScript & /*script*/, SScriptStatement &statement) {
    if (statement.running) {
        statement.owners.game.beginFadeIn(statement.focus, statement.owners.camera);
    }
    return {};
}

// Running, the iris closes on the script's focus.
Result checkBeginFadeOut(CScript & /*script*/, SScriptStatement &statement) {
    if (statement.running) {
        statement.owners.game.beginFadeOut(statement.focus, statement.owners.camera);
    }
    return {};
}

// "(sound)": the sound name, played as the set's ambient sound when running.
Result checkSetAmbientSound(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<std::string, std::string> sound =
        parseArgument(statement.rest, kMaxShortArgument);
    if (!sound) {
        return std::unexpected(sound.error());
    }
    if (statement.running) {
        statement.owners.sound.playAmbientSound(*sound);
    }
    return {};
}

Result checkClearActorVariable(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<std::string, std::string> name = parseArgument(statement.rest, kMaxText);
    if (!name) {
        return std::unexpected(name.error());
    }
    if (Result valid = validateActorVariableName(*name); !valid || !statement.running) {
        return valid;
    }
    statement.owners.events.setActorVariable(*name, nullptr);
    return {};
}

// A command that takes only a condition.
Result checkCondition(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<std::string, std::string> condition =
        parseConditionExpr(statement.rest, statement.owners.events);
    if (!condition) {
        return std::unexpected(condition.error());
    }
    return {};
}

// An event command: the whole line goes to the events, more commands after a ';' included.
// Running, the commands are run, and one that fails is only printed; checking, they're checked.
Result runOrCheckEventCommands(const SScriptStatement &statement, std::string_view commands) {
    if (statement.running) {
        statement.owners.events.executeCommands(commands);
        return {};
    }
    return statement.owners.events.validateCommands(commands);
}

// The line as the event list's commands.
Result checkEventCommand(CScript & /*script*/, SScriptStatement &statement) {
    statement.rest = {};
    return runOrCheckEventCommands(statement, statement.line);
}

Result checkRaise(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<std::string, std::string> commands =
        parseArgument(statement.rest, kMaxShortArgument);
    if (!commands) {
        return std::unexpected(
            std::format("Error parsing event expression on raise statament: {}", commands.error()));
    }
    return runOrCheckEventCommands(statement, *commands);
}

// "(light, filter, seconds)": the light, untrimmed, must be a spotlight of the set, and the
// filter a file in art that holds something.
Result checkAddLightFilter(CScript & /*script*/, SScriptStatement &statement) {
    std::string light;
    std::string filter;
    float seconds = 0.0F;
    if (Result scanned = consumeScanned(
            statement,
            common::scanPrefix(statement.rest, "( %[^,], %[^,], %f )", light, filter, seconds),
            "Error parsing addLightFilter command parms");
        !scanned) {
        return scanned;
    }
    if (!statement.owners.set.addLightFilter(light)) {
        return std::unexpected(std::format("Light \"{}\" does not exist", light));
    }
    if (statement.owners.dosio.getFileSize("art", filter) < 1) {
        return std::unexpected(std::format("Can't open filter \"{}\"", filter));
    }
    if (statement.running) {
        statement.owners.set.addSpotlightFilter(light, filter, seconds);
    }
    return {};
}

// "(camera, condition)". Run, the camera is enabled while the condition holds.
Result checkEnableCamera(CScript & /*script*/, SScriptStatement &statement) {
    std::string camera;
    std::string condition;
    if (Result scanned = consumeScanned(
            statement, common::scanPrefix(statement.rest, "(%[^,], %[^)])", camera, condition),
            "Error parsing enableCamera parms");
        !scanned) {
        return scanned;
    }
    const std::optional<std::size_t> index =
        statement.owners.set.findCameraByName(trimString(camera));
    if (!index) {
        return std::unexpected(std::format("Camera \"{}\" does not exist.", trimString(camera)));
    }
    if (statement.running) {
        statement.owners.set.setCameraEnabled(
            *index, statement.owners.events.evaluateCondition(trimString(condition)));
        return {};
    }
    return statement.owners.events.validateCondition(trimString(condition));
}

// "(camera, group)"; the original's message spells it setCameragroup.
Result checkSetCameraGroup(CScript & /*script*/, SScriptStatement &statement) {
    std::string camera;
    int group = 0;
    if (Result scanned = consumeScanned(
            statement, common::scanPrefix(statement.rest, "(%[^,], %d)", camera, group),
            "Error parsing setCameragroup parms");
        !scanned) {
        return scanned;
    }
    const std::optional<std::size_t> index =
        statement.owners.set.findCameraByName(trimString(camera));
    if (!index) {
        return std::unexpected(std::format("Camera \"{}\" does not exist.", trimString(camera)));
    }
    if (statement.running) {
        statement.owners.set.getCameras()[*index].setCameraGroup(group);
    }
    return {};
}

// "(camera[, seconds])". Without the seconds the camera holds as long as it can, which no hold
// may outlast. Run, the director switches to the camera and holds it.
Result checkSwitchCamera(CScript & /*script*/, SScriptStatement &statement) {
    constexpr std::size_t kMaxArgument = 200;
    constexpr float kHoldForever = 1e10F;
    constexpr float kMaxHold = 99999.0F;
    const std::expected<std::string, std::string> argument =
        parseArgument(statement.rest, kMaxArgument);
    if (!argument) {
        return std::unexpected(argument.error());
    }
    const std::size_t comma = argument->find(',');
    if (argument->empty() || comma == 0) {
        return std::unexpected("Error parsing out camera name");
    }
    const std::string_view camera = trimString(std::string_view(*argument).substr(0, comma));
    const std::optional<std::size_t> index = statement.owners.set.findCameraByName(camera);
    if (!index) {
        return std::unexpected(std::format("Camera \"{}\" doesn't exist.", camera));
    }
    float hold = kHoldForever;
    if (comma != std::string::npos) {
        hold =
            common::scanFloat(std::string_view(*argument).substr(comma + 1)).value_or(kHoldForever);
        if (hold < 0.0F || hold > kMaxHold) {
            return std::unexpected("Invalid hold time value");
        }
    }
    if (statement.running) {
        statement.owners.set.setPendingCamera(static_cast<int>(*index), hold);
    }
    return {};
}

// "(group, condition)".
Result checkEnableCameraGroup(CScript & /*script*/, SScriptStatement &statement) {
    int group = 0;
    std::string condition;
    if (Result scanned = consumeScanned(
            statement, common::scanPrefix(statement.rest, "(%d , %[^)])", group, condition),
            "Error parsing enableCameraGroup parms");
        !scanned) {
        return scanned;
    }
    if (statement.running) {
        statement.owners.set.setCameraEnabledByGroup(
            group, statement.owners.events.evaluateCondition(trimString(condition)));
        return {};
    }
    return statement.owners.events.validateCondition(trimString(condition));
}

Result checkGetIniInt(CScript & /*script*/, SScriptStatement &statement) {
    std::string key;
    std::string counter;
    return consumeScanned(statement,
                          common::scanPrefix(statement.rest, "(%[^,], %[^,)] )", key, counter),
                          "Error parsing getIniInt command parms");
}

Result checkSetIniInt(CScript & /*script*/, SScriptStatement &statement) {
    std::string key;
    int value = 0;
    return consumeScanned(statement, common::scanPrefix(statement.rest, "(%[^,], %d )", key, value),
                          "Error parsing setIniInt command parms");
}

// The shipped game refused removeKeys in a network game; there it takes every hero's keys.
Result checkRemoveKeys(CScript & /*script*/, SScriptStatement &statement) {
    int key_type = 0;
    return consumeScanned(statement, common::scanPrefix(statement.rest, " (%d )", key_type),
                          "Error parsing removeKeys() command parms");
}

// Either "()" or "(seconds)", with whitespace anywhere around them.
Result checkSetSayTimeOverride(CScript & /*script*/, SScriptStatement &statement) {
    constexpr std::string_view kError = "Error parsing setSayTimeOverride parameters.";
    if (Result opened =
            consumeScanned(statement, common::scanPrefix(statement.rest, " ( "), kError);
        !opened) {
        return opened;
    }
    if (statement.rest.starts_with(')')) {
        statement.rest.remove_prefix(1);
        return {};
    }
    float seconds = 0.0F;
    return consumeScanned(statement, common::scanPrefix(statement.rest, "%f )", seconds), kError);
}

Result checkSetTimeFactor(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<std::string, std::string> factor =
        parseArgument(statement.rest, kMaxShortArgument);
    if (!factor) {
        return std::unexpected(factor.error());
    }
    const float value = common::scanFloat(*factor).value_or(-1.0F);
    if (value <= 0.0F || value > kMaxTimeFactor) {
        return std::unexpected(std::format("Invalid time factor {}", *factor));
    }
    return {};
}

// "(seconds, message)".
Result checkTimedDisplay(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<std::string, std::string> argument =
        parseArgument(statement.rest, kMaxText);
    if (!argument) {
        return std::unexpected(argument.error());
    }
    float seconds = 0.0F;
    if (!common::scanPrefix(*argument, "%f,", seconds)) {
        return std::unexpected("Error parsing time value");
    }
    return {};
}

} // namespace

// Running, it sets the game's letterbox, under which the heroes can't be hurt nor the enemies
// attack, and forgets the skip label.
CScript::CommandResult CScript::checkLetterbox(CScript &script, SStatement &statement) {
    const std::expected<std::string, std::string> mode =
        parseArgument(statement.rest, kMaxShortArgument);
    if (!mode) {
        return std::unexpected(mode.error());
    }
    // By ELetterbox.
    static constexpr std::array<std::string_view, 3> kModes{"false", "true", "bottom"};
    const auto *found = std::ranges::find_if(kModes, [&mode](std::string_view known) {
        return common::equalsIgnoringAsciiCase(*mode, known);
    });
    if (found == kModes.end()) {
        return std::unexpected(std::format("Invalid letterBox mode: {}", *mode));
    }
    if (statement.running) {
        CGame &game = statement.owners.game;
        game.letterbox_mode = static_cast<ELetterbox>(std::distance(kModes.begin(), found));
        game.allow_damage = game.letterbox_mode == ELetterbox::Off;
        game.allow_enemy_attack = game.allow_damage;
        script.skip_label_.reset();
    }
    return {};
}

Result consumeScanned(SScriptStatement &statement, std::optional<std::size_t> taken,
                      std::string_view error) {
    if (!taken) {
        return std::unexpected(std::string(error));
    }
    statement.rest.remove_prefix(*taken);
    return {};
}

// The message is the subtitles' line from the moment it is read, checking too, as the original
// parsed it straight into the line.
CScript::CommandResult CScript::checkDisplay(CScript &script, SStatement &statement) {
    std::expected<std::string, std::string> message =
        parseArgument(statement.rest, kMaxDisplayMessage);
    if (!message) {
        return std::unexpected(
            std::format("Error parsing message text on display statament: {}", message.error()));
    }
    script.current_message_ = std::move(*message);
    return {};
}

const CScript::SCommand *CScript::findCommand(std::string_view name) {
    static constexpr std::array kCommands{
        SCommand{.name = "addItemToInventory", .check = &checkAddItemToInventory},
        SCommand{.name = "addLightFilter", .check = &checkAddLightFilter, .runs = true},
        SCommand{.name = "advanceLightFilter", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "allowEnemyAttack", .check = &checkCondition},
        SCommand{.name = "allowHeroControls", .check = &checkCondition},
        SCommand{.name = "allowHeroDamage", .check = &checkCondition},
        SCommand{
            .name = "attachActorToPlatform", .check = &checkAttachActorToPlatform, .runs = true},
        SCommand{.name = "beginFadeIn", .check = &checkBeginFadeIn, .runs = true},
        SCommand{.name = "beginFadeOut", .check = &checkBeginFadeOut, .runs = true},
        SCommand{.name = "breakPoint", .check = &checkBreakPoint, .runs = true},
        SCommand{.name = "cancelCameraHold", .check = &checkNothing},
        SCommand{.name = "cancelWalkTo", .check = &checkCancelWalkTo, .runs = true},
        SCommand{.name = "chainToMission", .check = &checkChainToMission, .runs = true},
        SCommand{.name = "clearActorVariable", .check = &checkClearActorVariable, .runs = true},
        SCommand{.name = "createExplosion", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "dbSay", .check = &checkDbSay},
        SCommand{.name = "dbStartSay", .check = &checkDbSay},
        SCommand{.name = "debug", .check = &checkDebug, .runs = true},
        SCommand{.name = "deleteActor", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "dismember", .check = &checkDismember},
        SCommand{.name = "display", .check = &checkDisplay, .runs = true},
        SCommand{.name = "displayBitmap", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "else", .check = &checkElse, .runs = true},
        SCommand{.name = "enableCamera", .check = &checkEnableCamera, .runs = true},
        SCommand{.name = "enableCameraGroup", .check = &checkEnableCameraGroup, .runs = true},
        SCommand{.name = "enableHealthBar", .check = &checkEnableHealthBar, .runs = true},
        SCommand{.name = "end", .check = &checkEnd, .runs = true},
        SCommand{.name = "fadeAmbientSound", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "fadeIn", .check = &checkNothing},
        SCommand{.name = "fadeOut", .check = &checkNothing},
        SCommand{.name = "fadeSfx", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "finishedAct", .check = &checkFinishedAct, .runs = true},
        SCommand{.name = "flagOff", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "flagOn", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "gameFlagOff", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "gameFlagOn", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "gesture", .check = &checkGesture},
        SCommand{.name = "getIniInt", .check = &checkGetIniInt},
        SCommand{.name = "getTriggerActor", .check = &checkGetTriggerActor, .runs = true},
        SCommand{.name = "gosub", .check = &checkGosub, .runs = true},
        SCommand{.name = "goto", .check = &checkGoto, .runs = true},
        SCommand{.name = "gtfo", .check = &checkGtfo, .runs = true},
        SCommand{.name = "holsterWeapon", .check = &checkHolsterWeapon},
        SCommand{.name = "hurtCharacter", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "idle", .check = &checkIdle, .runs = true},
        SCommand{.name = "if", .check = &checkCondition},
        SCommand{.name = "incCounter", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "killCharacter", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "killHero", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "killSfx", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "letterbox", .check = &checkLetterbox, .runs = true},
        SCommand{.name = "lightning", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "lockFocusActor", .check = &checkCondition},
        SCommand{.name = "lookAt", .check = &checkLookAt},
        SCommand{.name = "movePlatform", .check = &checkMovePlatform, .runs = true},
        SCommand{.name = "openDoor", .check = &checkOpenDoor},
        SCommand{.name = "playSfx", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "pressButton", .check = &checkPressButton},
        SCommand{.name = "raise", .check = &checkRaise, .runs = true},
        SCommand{.name = "releaseButton", .check = &checkReleaseButton},
        SCommand{.name = "removeAllItemsFromInventory", .check = &checkRemoveAllItemsFromInventory},
        SCommand{.name = "removeItemFromInventory", .check = &checkRemoveItemFromInventory},
        SCommand{.name = "removeKeys", .check = &checkRemoveKeys},
        SCommand{.name = "return", .check = &checkReturn, .runs = true},
        SCommand{.name = "rollCredits", .check = &checkRollCredits, .runs = true},
        SCommand{.name = "say", .check = &checkSay},
        SCommand{.name = "selectWeapon", .check = &checkSelectWeapon},
        SCommand{.name = "setActorVariable", .check = &checkSetActorVariable, .runs = true},
        SCommand{.name = "setAmbientSound", .check = &checkSetAmbientSound, .runs = true},
        SCommand{.name = "setCameraAmbient", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "setCameraGroup", .check = &checkSetCameraGroup, .runs = true},
        SCommand{.name = "setCharacterHealth", .check = &checkSetCharacterHealth, .runs = true},
        SCommand{.name = "setCounter", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "setFocusActor", .check = &checkSetFocusActor},
        SCommand{.name = "setGroupAmbient", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "setHeroTask", .check = &checkSetHeroTask, .runs = true},
        SCommand{.name = "setIniInt", .check = &checkSetIniInt},
        SCommand{.name = "setLeverState", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "setLightFilterFrame", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "setModelState", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "setSayTimeOverride", .check = &checkSetSayTimeOverride},
        SCommand{.name = "setSkipLabel", .check = &checkSetSkipLabel, .runs = true},
        SCommand{.name = "setSpeaker", .check = &checkSetSpeaker},
        SCommand{.name = "setTimeFactor", .check = &checkSetTimeFactor},
        SCommand{.name = "setTimer", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "setVictim", .check = &checkSetVictim},
        SCommand{.name = "setWeather", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "shakeScreen", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "slamModelToMotion", .check = &checkEventCommand, .runs = true},
        SCommand{.name = "snapToFace", .check = &checkSnapToFace, .runs = true},
        SCommand{.name = "startSay", .check = &checkSay},
        SCommand{.name = "switchCamera", .check = &checkSwitchCamera, .runs = true},
        SCommand{.name = "timedDisplay", .check = &checkTimedDisplay},
        SCommand{.name = "turnToFace", .check = &checkTurnToFace},
        SCommand{.name = "wait", .check = &checkWait, .runs = true},
        SCommand{.name = "waitFor", .check = &checkCondition},
        SCommand{.name = "walkTo", .check = &checkWalkTo, .runs = true},
        SCommand{.name = "warpTo", .check = &checkEventCommand, .runs = true},
    };
    const auto *command = std::ranges::find_if(kCommands, [name](const SCommand &candidate) {
        return common::equalsIgnoringAsciiCase(candidate.name, name);
    });
    return command == kCommands.end() ? nullptr : command;
}

} // namespace nocturne::core
