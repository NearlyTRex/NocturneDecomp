#include "common/text/ascii.h"
#include "core/event/eventlist.h"
#include "core/game/game.h"
#include "core/script/script.h"
#include "core/script/script_functions.h"

#include <cstddef>
#include <expected>
#include <format>
#include <optional>
#include <string>
#include <utility>

namespace nocturne::core {
namespace {

// The command's condition, and while the script runs whether it holds; checking, false.
std::expected<bool, std::string> evaluateIfRunning(SScriptStatement &statement) {
    const std::expected<std::string, std::string> condition =
        parseConditionExpr(statement.rest, statement.owners.events);
    if (!condition) {
        return std::unexpected(condition.error());
    }
    return statement.running && statement.owners.events.evaluateCondition(*condition);
}

} // namespace

// Running and false, the statement after it is skipped, and an else after that with it, so the
// else's statement runs. The original read past the last line when the skipped statement ended
// the script.
CScript::CommandResult CScript::checkIf(CScript &script, SStatement &statement) {
    const std::expected<bool, std::string> holds = evaluateIfRunning(statement);
    if (!holds) {
        return std::unexpected(holds.error());
    }
    if (!statement.running || *holds) {
        return {};
    }
    const std::optional<std::size_t> after = script.skipCommands(script.next_cmd_, true);
    if (!after) {
        return std::unexpected(std::format("Can't skip next command after if statement on line {}",
                                           statement.line_number));
    }
    std::size_t next = *after;
    if (next < script.parsed_lines_.size() &&
        common::startsWithIgnoringAsciiCase(script.parsed_lines_[next].text, "else")) {
        ++next;
    }
    script.next_cmd_ = next;
    return {};
}

// Running, the script holds on it until the condition holds.
CScript::CommandResult CScript::checkWaitFor(CScript & /*script*/, SStatement &statement) {
    const std::expected<bool, std::string> holds = evaluateIfRunning(statement);
    if (!holds) {
        return std::unexpected(holds.error());
    }
    if (statement.running && !*holds) {
        statement.end = EScriptStepEnd::Holds;
    }
    return {};
}

CScript::CommandResult CScript::checkAllowEnemyAttack(CScript & /*script*/, SStatement &statement) {
    const std::expected<bool, std::string> allowed = evaluateIfRunning(statement);
    if (!allowed) {
        return std::unexpected(allowed.error());
    }
    if (statement.running) {
        statement.owners.game.allow_enemy_attack = *allowed;
    }
    return {};
}

// Running, the heroes' controls are taken while the condition doesn't hold, and given back,
// with nothing left to let go of, while it does.
CScript::CommandResult CScript::checkAllowHeroControls(CScript &script, SStatement &statement) {
    const std::expected<bool, std::string> allowed = evaluateIfRunning(statement);
    if (!allowed) {
        return std::unexpected(allowed.error());
    }
    if (statement.running) {
        statement.owners.game.hero_controls_blocked = !*allowed;
        script.input_taken_ = !*allowed;
    }
    return {};
}

CScript::CommandResult CScript::checkAllowHeroDamage(CScript & /*script*/, SStatement &statement) {
    const std::expected<bool, std::string> allowed = evaluateIfRunning(statement);
    if (!allowed) {
        return std::unexpected(allowed.error());
    }
    if (statement.running) {
        statement.owners.game.allow_damage = *allowed;
    }
    return {};
}

CScript::CommandResult CScript::checkLockFocusActor(CScript &script, SStatement &statement) {
    const std::expected<bool, std::string> locked = evaluateIfRunning(statement);
    if (!locked) {
        return std::unexpected(locked.error());
    }
    if (statement.running) {
        script.focus_actor_locked_ = *locked;
    }
    return {};
}

bool CScript::takeInputTaken() {
    return std::exchange(input_taken_, false);
}

} // namespace nocturne::core
