#include "common/text/ascii.h"
#include "common/text/scanformat.h"
#include "core/actor/actor_functions.h"
#include "core/actor/demonactor.h"
#include "core/actor/demonactortype.h"
#include "core/actor/notported.h"
#include "core/charactr/character.h"
#include "core/charactr/healthbarmode.h"
#include "core/door/door.h"
#include "core/enemy/enemy.h"
#include "core/event/eventlist.h"
#include "core/hero/hero.h"
#include "core/hero/herotask.h"
#include "core/platfrm/platform.h"
#include "core/script/commandchecks.h"
#include "core/script/script.h"
#include "core/script/script_functions.h"
#include "core/set/demonset.h"
#include "core/trigger/trigger.h"
#include "core/vecdir/vecdir.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <expected>
#include <format>
#include <iterator>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

namespace nocturne::core {
namespace {

using Result = ScriptCheckResult;

constexpr std::size_t kMaxActorName = 100;
constexpr std::size_t kMaxWalker = 200;
// In EHealthBarMode's order.
constexpr std::array<std::string_view, 3> kHealthBarModes = {"false", "true", "always"};
// In EHeroTask's order.
constexpr std::array<std::string_view, 5> kHeroTasks = {"stand", "follow", "kill", "guard",
                                                        "suspend"};

std::string trimmed(std::string_view text) {
    return std::string(trimString(text));
}

// The two arguments most of the commands take, each trimmed.
struct SPair {
    std::string first;
    std::string second;
};

using PairFormat = std::type_identity_t<common::CScanFormat<std::string, std::string>>;

std::expected<SPair, std::string> scanPair(SScriptStatement &statement, PairFormat format,
                                           std::string_view error) {
    SPair pair;
    if (const Result scanned = consumeScanned(statement,
                                              common::scanPrefix<std::string, std::string>(
                                                  statement.rest, format, pair.first, pair.second),
                                              error);
        !scanned) {
        return std::unexpected(scanned.error());
    }
    return SPair{.first = trimmed(pair.first), .second = trimmed(pair.second)};
}

// Two actors, in the order the command looks them up.
Result checkBoth(SScriptStatement &statement, std::string_view earlier,
                 const CDemonActorType &earlier_class, std::string_view later,
                 const CDemonActorType &later_class) {
    if (const std::optional<Result> stop = missing(statement, earlier, earlier_class)) {
        return *stop;
    }
    return missing(statement, later, later_class).value_or(Result{});
}

// "(first, second)" with two actors, the second looked up first when second_looked_up_first.
Result checkPairOfActors(SScriptStatement &statement, PairFormat format, std::string_view error,
                         const CDemonActorType &first_class, const CDemonActorType &second_class,
                         bool second_looked_up_first) {
    const std::expected<SPair, std::string> pair = scanPair(statement, format, error);
    if (!pair) {
        return std::unexpected(pair.error());
    }
    if (second_looked_up_first) {
        return checkBoth(statement, pair->second, second_class, pair->first, first_class);
    }
    return checkBoth(statement, pair->first, first_class, pair->second, second_class);
}

constexpr std::string_view kDisable = "disable";

// "(name" then, when a comma follows, ", second" looked up as second_class, then ")". The two are
// found, the second empty for none, once both are there.
Result checkOptionalSecond(SScriptStatement &statement, std::string_view error,
                           std::string_view missing_parenthesis, const CDemonActorType &first_class,
                           const CDemonActorType &second_class, bool second_may_disable,
                           std::optional<SPair> &found) {
    std::string first;
    std::string second;
    if (const Result scanned =
            consumeScanned(statement, common::scanPrefix(statement.rest, "(%[^,)]", first), error);
        !scanned) {
        return scanned;
    }
    if (const std::optional<Result> stop = missing(statement, trimmed(first), first_class)) {
        return *stop;
    }
    if (statement.rest.starts_with(',')) {
        if (const Result scanned = consumeScanned(
                statement, common::scanPrefix(statement.rest, ", %[^)]", second), error);
            !scanned) {
            return scanned;
        }
        second = trimmed(second);
        const bool disabled =
            second_may_disable && common::equalsIgnoringAsciiCase(second, kDisable);
        if (const std::optional<Result> stop =
                disabled ? std::nullopt : missing(statement, second, second_class)) {
            return *stop;
        }
    }
    if (!statement.rest.starts_with(')')) {
        return std::unexpected(std::string(missing_parenthesis));
    }
    statement.rest.remove_prefix(1);
    found = SPair{.first = trimmed(first), .second = std::move(second)};
    return {};
}

// "(hero, button)".
Result checkButton(SScriptStatement &statement, std::string_view error) {
    const std::expected<SPair, std::string> pair = scanPair(statement, " ( %[^,], %[^)])", error);
    if (!pair) {
        return std::unexpected(pair.error());
    }
    if (const std::optional<Result> stop = missing(statement, pair->first, CHero::kType)) {
        return *stop;
    }
    if (!getActionState(pair->second)) {
        return std::unexpected(std::format("Invalid button name: {}", pair->second));
    }
    return {};
}

} // namespace

std::optional<Result> missing(SScriptStatement &statement, std::string_view specifier,
                              const CDemonActorType &expected_class) {
    const auto actor =
        getActor(specifier, expected_class, statement.owners.mission, statement.owners.events);
    if (actor) {
        return std::nullopt;
    }
    if (!actor.error().by_variable) {
        return std::unexpected(actor.error().message);
    }
    statement.rest = {};
    return Result{};
}

Result checkAddItemToInventory(CScript & /*script*/, SScriptStatement &statement) {
    return checkPairOfActors(statement, " ( %[^,], %[^)])",
                             "Error parsing addItemToInventory command parms", CHero::kType,
                             CDemonActor::kType, false);
}

Result checkAttachActorToPlatform(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<SPair, std::string> pair =
        scanPair(statement, "(%[^,], %[^)])", "Error parsing attachActorToPlatform command parms");
    if (!pair) {
        return std::unexpected(pair.error());
    }
    if (Result checked =
            checkBoth(statement, pair->second, CPlatform::kType, pair->first, CDemonActor::kType);
        !checked || !statement.running) {
        return checked;
    }
    const auto platform =
        getActor(pair->second, CPlatform::kType, statement.owners.mission, statement.owners.events);
    const auto actor = getActor(pair->first, CDemonActor::kType, statement.owners.mission,
                                statement.owners.events);
    if (platform && actor) {
        static_cast<CPlatform *>(*platform)->attachActor(*actor);
    }
    return {};
}

// Run, the character's walk stops, or with "all" every character's in the set.
Result checkCancelWalkTo(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<std::string, std::string> walker =
        parseArgument(statement.rest, kMaxWalker);
    if (!walker) {
        return std::unexpected(walker.error());
    }
    const SScriptOwners &owners = statement.owners;
    if (common::equalsIgnoringAsciiCase(*walker, "all")) {
        if (statement.running) {
            for (CDemonActor *actor : owners.set.getActors()) {
                if (auto *character = castToClass<CCharacter>(actor); character != nullptr) {
                    character->setWalkTarget(nullptr, 0.0F, 0.0F);
                }
            }
        }
        return {};
    }
    if (const std::optional<Result> stop = missing(statement, *walker, CCharacter::kType)) {
        return *stop;
    }
    if (statement.running) {
        // The character is there: missing found it.
        CDemonActor *character =
            getActor(*walker, CCharacter::kType, owners.mission, owners.events).value();
        static_cast<CCharacter *>(character)->setWalkTarget(nullptr, 0.0F, 0.0F);
    }
    return {};
}

// Run, the character's health bar shows as the mode says.
Result checkEnableHealthBar(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<SPair, std::string> pair =
        scanPair(statement, "(%[^,], %[^)])", "Error parsing enableHealthBar parms");
    if (!pair) {
        return std::unexpected(pair.error());
    }
    if (const std::optional<Result> stop = missing(statement, pair->first, CCharacter::kType)) {
        return *stop;
    }
    const auto *mode = std::ranges::find_if(kHealthBarModes, [&pair](std::string_view candidate) {
        return common::equalsIgnoringAsciiCase(pair->second, candidate);
    });
    if (mode == kHealthBarModes.end()) {
        return std::unexpected(std::format("Invalid health bar mode '{}'", pair->second));
    }
    if (statement.running) {
        // The character is there: missing found it.
        CDemonActor *character = getActor(pair->first, CCharacter::kType, statement.owners.mission,
                                          statement.owners.events)
                                     .value();
        static_cast<CCharacter *>(character)->setHealthBarMode(
            static_cast<EHealthBarMode>(std::distance(kHealthBarModes.begin(), mode)));
    }
    return {};
}

Result checkGetTriggerActor(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<SPair, std::string> pair =
        scanPair(statement, "(%[^,], %[^)])", "Error parsing getTriggerActor command parms");
    if (!pair) {
        return std::unexpected(pair.error());
    }
    if (const std::expected<void, std::string> valid = validateActorVariableName(pair->first);
        !valid) {
        return valid;
    }
    if (const std::optional<Result> stop = missing(statement, pair->second, CTrigger::kType)) {
        return *stop;
    }
    if (!statement.running) {
        return {};
    }
    const auto found =
        getActor(pair->second, CTrigger::kType, statement.owners.mission, statement.owners.events);
    if (const CTrigger *trigger = found ? castToClass<CTrigger>(*found) : nullptr) {
        statement.owners.events.setActorVariable(pair->first, trigger->getTriggeringActor());
    }
    return {};
}

// "(character, motion)": the character's model must have the motion, which checking isn't
// ported to look for yet.
Result checkGesture(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<SPair, std::string> pair =
        scanPair(statement, "(%[^,], %[^)])", "Error parsing gesture command parms");
    if (!pair) {
        return std::unexpected(pair.error());
    }
    if (const std::optional<Result> stop = missing(statement, pair->first, CCharacter::kType)) {
        return *stop;
    }
    quitNotPorted("CScript", "step checking gesture");
}

Result checkPressButton(CScript & /*script*/, SScriptStatement &statement) {
    return checkButton(statement, "Error parsing pressButton() command parms");
}

Result checkReleaseButton(CScript & /*script*/, SScriptStatement &statement) {
    return checkButton(statement, "Error parsing releaseButton() command parms");
}

// "(hero[, condition])": the condition is all but the last character after the comma, which must
// be the ')'.
Result checkHolsterWeapon(CScript & /*script*/, SScriptStatement &statement) {
    constexpr std::string_view kError = "Error parsing holsterWeapon command parms";
    std::string hero;
    if (const Result scanned =
            consumeScanned(statement, common::scanPrefix(statement.rest, "(%[^,)]", hero), kError);
        !scanned) {
        return scanned;
    }
    if (const std::optional<Result> stop = missing(statement, trimmed(hero), CHero::kType)) {
        return *stop;
    }
    if (statement.rest.starts_with(',')) {
        statement.rest.remove_prefix(1);
        if (statement.rest.size() < 2) {
            return std::unexpected(std::string(kError));
        }
        const std::string_view condition = statement.rest.substr(0, statement.rest.size() - 1);
        statement.rest.remove_prefix(condition.size());
        if (const CEventList::CheckResult valid =
                statement.owners.events.validateCondition(condition);
            !valid) {
            return valid;
        }
    }
    if (!statement.rest.starts_with(')')) {
        return std::unexpected("Missing closing ')' in holsterWeapon command");
    }
    statement.rest.remove_prefix(1);
    return {};
}

Result checkLookAt(CScript & /*script*/, SScriptStatement &statement) {
    std::optional<SPair> found;
    return checkOptionalSecond(statement, "Error parsing lookAt command parms",
                               "Missing closing ')' in lookAt command", CCharacter::kType,
                               CDemonActor::kType, false, found);
}

// The position is a share of the platform's path; the rate moves along it. Run, the platform
// starts there.
Result checkMovePlatform(CScript & /*script*/, SScriptStatement &statement) {
    std::string platform;
    float position = 0.0F;
    float rate = 0.0F;
    if (const Result scanned = consumeScanned(
            statement,
            common::scanPrefix(statement.rest, "(%[^,], %f , %f )", platform, position, rate),
            "Error parsing movePlatform command parms");
        !scanned) {
        return scanned;
    }
    if (const std::optional<Result> stop =
            missing(statement, trimmed(platform), CPlatform::kType)) {
        return *stop;
    }
    if (position < 0.0F || position > 1.0F) {
        return std::unexpected("Paramater must be in range 0.0 .. 1.0");
    }
    if (rate <= 0.0F) {
        return std::unexpected(std::format("Invalid movement rate {:f}", rate));
    }
    if (statement.running) {
        // The platform is there: missing found it.
        CDemonActor *found = getActor(trimmed(platform), CPlatform::kType, statement.owners.mission,
                                      statement.owners.events)
                                 .value();
        static_cast<CPlatform *>(found)->startMovement(position, rate);
    }
    return {};
}

Result checkOpenDoor(CScript & /*script*/, SScriptStatement &statement) {
    return checkPairOfActors(statement, "(%[^,], %[^)])", "Error parsing openDoor command parms",
                             CCharacter::kType, CDoor::kType, true);
}

Result checkRemoveAllItemsFromInventory(CScript & /*script*/, SScriptStatement &statement) {
    std::string hero;
    if (const Result scanned =
            consumeScanned(statement, common::scanPrefix(statement.rest, " ( %[^)])", hero),
                           "Error parsing removeAllItemsFromInventory command parms");
        !scanned) {
        return scanned;
    }
    return missing(statement, trimmed(hero), CHero::kType).value_or(Result{});
}

// The item is found by name among the hero's when the command runs.
Result checkRemoveItemFromInventory(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<SPair, std::string> pair = scanPair(
        statement, " ( %[^,], %[^)])", "Error parsing removeItemFromInventory command parms");
    if (!pair) {
        return std::unexpected(pair.error());
    }
    return missing(statement, pair->first, CHero::kType).value_or(Result{});
}

// The weapon is a class name the hero's weapons are tried against when the command runs.
Result checkSelectWeapon(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<SPair, std::string> pair =
        scanPair(statement, " (%[^,], %[^)])", "Error parsing selectWeapon parameters.");
    if (!pair) {
        return std::unexpected(pair.error());
    }
    return missing(statement, pair->first, CHero::kType).value_or(Result{});
}

// A missing actor fails only when it wasn't named through a variable, and the rest of the line is
// still checked. Run, it stores the actor, and a missing one clears the variable.
Result checkSetActorVariable(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<SPair, std::string> pair =
        scanPair(statement, "(%[^,], %[^)])", "Error parsing setActorVariable command parms");
    if (!pair) {
        return std::unexpected(pair.error());
    }
    if (const std::expected<void, std::string> valid = validateActorVariableName(pair->first);
        !valid) {
        return valid;
    }
    const auto actor = getActor(pair->second, CDemonActor::kType, statement.owners.mission,
                                statement.owners.events);
    if (statement.running) {
        statement.owners.events.setActorVariable(pair->first, actor.value_or(nullptr));
        return {};
    }
    if (!actor && !actor.error().by_variable) {
        return std::unexpected(actor.error().message);
    }
    return {};
}

// The health is a share of the character's most, which running gives it.
Result checkSetCharacterHealth(CScript & /*script*/, SScriptStatement &statement) {
    std::string character;
    float health = 0.0F;
    if (const Result scanned = consumeScanned(
            statement, common::scanPrefix(statement.rest, "(%[^,], %f)", character, health),
            "Error parsing setCharacterHealth parms");
        !scanned) {
        return scanned;
    }
    if (const std::optional<Result> stop =
            missing(statement, trimmed(character), CCharacter::kType)) {
        return *stop;
    }
    if (statement.running) {
        // The character is there: missing found it.
        auto *found =
            static_cast<CCharacter *>(getActor(trimmed(character), CCharacter::kType,
                                               statement.owners.mission, statement.owners.events)
                                          .value());
        found->setHitPoints(found->getMaxHitPoints() * health);
    }
    return {};
}

// The actor becomes the focus while checking too, as the original made it.
Result checkSetFocusActor(CScript &script, SScriptStatement &statement) {
    const std::expected<std::string, std::string> name =
        parseArgument(statement.rest, kMaxActorName);
    if (!name) {
        return std::unexpected(name.error());
    }
    if (const std::optional<Result> stop = missing(statement, *name, CDemonActor::kType)) {
        return *stop;
    }
    // It is there: missing found it.
    script.setFocusActor(
        *getActor(*name, CDemonActor::kType, statement.owners.mission, statement.owners.events)
             .value());
    return {};
}

Result checkSetHeroTask(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<SPair, std::string> pair =
        scanPair(statement, " (%[^,], %[^)])", "Error parsing setHeroTask parameters.");
    if (!pair) {
        return std::unexpected(pair.error());
    }
    if (const std::optional<Result> stop = missing(statement, pair->first, CHero::kType)) {
        return *stop;
    }
    const auto *task = std::ranges::find_if(kHeroTasks, [&pair](std::string_view candidate) {
        return common::equalsIgnoringAsciiCase(pair->second, candidate);
    });
    if (task == kHeroTasks.end()) {
        return std::unexpected(std::format("Invalid Task: {}", pair->second));
    }
    if (statement.running) {
        // The hero is there: missing found it.
        CDemonActor *hero =
            getActor(pair->first, CHero::kType, statement.owners.mission, statement.owners.events)
                .value();
        static_cast<CHero *>(hero)->setAiTask(
            static_cast<EHeroTask>(std::distance(kHeroTasks.begin(), task)));
    }
    return {};
}

// The victim may be "disable", which stops the enemy choosing one. With none it chooses again.
Result checkSetVictim(CScript & /*script*/, SScriptStatement &statement) {
    std::optional<SPair> found;
    const Result checked = checkOptionalSecond(statement, "Error parsing setVictim command parms",
                                               "Missing closing ')' in setVictim command",
                                               CEnemy::kType, CCharacter::kType, true, found);
    if (!statement.running || !found) {
        return checked;
    }
    // Both are there: checkOptionalSecond found them.
    const SScriptOwners &owners = statement.owners;
    auto &enemy = static_cast<CEnemy &>(
        *getActor(found->first, CEnemy::kType, owners.mission, owners.events).value());
    if (common::equalsIgnoringAsciiCase(found->second, kDisable)) {
        enemy.keepFromVictims();
    } else {
        enemy.setVictim(found->second.empty() ? nullptr
                                              : getActor(found->second, CCharacter::kType,
                                                         owners.mission, owners.events)
                                                    .value());
    }
    return checked;
}

// The original's message names turnToFace. Run, the first actor turns about its height at once
// to face the second, its pitch and bank kept.
Result checkSnapToFace(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<SPair, std::string> pair =
        scanPair(statement, "(%[^,], %[^)])", "Error snaping turnToFace command parms");
    if (!pair) {
        return std::unexpected(pair.error());
    }
    if (const std::optional<Result> stop = missing(statement, pair->first, CDemonActor::kType)) {
        return *stop;
    }
    if (const std::optional<Result> stop = missing(statement, pair->second, CDemonActor::kType)) {
        return *stop;
    }
    if (statement.running) {
        // Both are there: missing found them.
        const SScriptOwners &owners = statement.owners;
        CDemonActor *turner =
            getActor(pair->first, CDemonActor::kType, owners.mission, owners.events).value();
        const CDemonActor *faced =
            getActor(pair->second, CDemonActor::kType, owners.mission, owners.events).value();
        const common::CVector3f &to = faced->getLocation().position;
        const common::CVector3f &from = turner->getLocation().position;
        common::CVector3f orientation = turner->getOrientation();
        orientation.y = convertDirectionVectorToEulerAngles(
                            {.x = to.x - from.x, .y = to.y - from.y, .z = to.z - from.z})
                            .y;
        turner->setOrientation(orientation);
        turner->updateOrientationMatrix();
    }
    return {};
}

// Run, the character turns on the spot to face the target.
Result checkTurnToFace(CScript & /*script*/, SScriptStatement &statement) {
    const std::expected<SPair, std::string> pair =
        scanPair(statement, "(%[^,], %[^)])", "Error parsing turnToFace command parms");
    if (!pair) {
        return std::unexpected(pair.error());
    }
    if (Result checked =
            checkBoth(statement, pair->first, CCharacter::kType, pair->second, CDemonActor::kType);
        !checked || !statement.running) {
        return checked;
    }
    const auto character =
        getActor(pair->first, CCharacter::kType, statement.owners.mission, statement.owners.events);
    const auto target = getActor(pair->second, CDemonActor::kType, statement.owners.mission,
                                 statement.owners.events);
    if (character && target) {
        static_cast<CCharacter *>(*character)->setWalkTargetImmediate(*target);
    }
    return {};
}

// "(character, target[, near[, behind]])", looked up once the whole of it is read. Run, the
// character walks to the target, to within near of it (none unless given), hurrying once further
// than behind (never unless given).
Result checkWalkTo(CScript & /*script*/, SScriptStatement &statement) {
    constexpr std::string_view kError = "Error parsing walkTo command parms";
    constexpr float kNeverBehind = 1e10F;
    const std::expected<SPair, std::string> pair = scanPair(statement, "(%[^,], %[^,)] ", kError);
    if (!pair) {
        return std::unexpected(pair.error());
    }
    std::array<float, 2> distances = {0.0F, kNeverBehind};
    for (std::size_t optional = 0; optional < distances.size() && statement.rest.starts_with(',');
         ++optional) {
        if (const Result scanned = consumeScanned(
                statement, common::scanPrefix(statement.rest, ",%f ", distances.at(optional)),
                kError);
            !scanned) {
            return scanned;
        }
    }
    if (!statement.rest.starts_with(')')) {
        return std::unexpected("Missing closing parenthesis on walkTo parms");
    }
    statement.rest.remove_prefix(1);
    if (const std::optional<Result> stop = missing(statement, pair->first, CCharacter::kType)) {
        return *stop;
    }
    if (const std::optional<Result> stop = missing(statement, pair->second, CDemonActor::kType)) {
        return *stop;
    }
    if (statement.running) {
        // Both are there: missing found them.
        const SScriptOwners &owners = statement.owners;
        CDemonActor *walker =
            getActor(pair->first, CCharacter::kType, owners.mission, owners.events).value();
        CDemonActor *target =
            getActor(pair->second, CDemonActor::kType, owners.mission, owners.events).value();
        static_cast<CCharacter *>(walker)->setWalkTarget(target, distances[0], distances[1]);
    }
    return {};
}

} // namespace nocturne::core
