#include "core/event/eventlist.h"

#include "common/error/error.h"
#include "common/text/ascii.h"
#include "common/text/scanformat.h"
#include "common/text/textscanner.h"
#include "core/actor/demonactor.h"
#include "core/actor/savetext.h"
#include "core/set/demonset.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <optional>
#include <string>
#include <string_view>

namespace nocturne::core {
namespace {

// The most actor variables there can be at once.
constexpr std::size_t kMaxActorVariables = 25;
// The version saveState writes.
constexpr int kStateVersion = 5;

// A list's heading, count and lines, passed over.
void skipList(common::CTextScanner &scanner) {
    scanner.skipLine();
    int count = 0;
    common::scanFormat(scanner, "%d\n", count);
    for (int index = 0; index < count; ++index) {
        scanner.skipLine();
    }
}

} // namespace

// deferred: emptying the events, counters, timers, sounds and game flags, with the functions
//   that read them
// nocedit 0x004aaa50
CEventList::CEventList(const SEventListOwners &owners) : owners_(owners) {}

// deferred: emptying the events, counters, timers and sounds, with the functions that read them
// nocedit 0x004aaa70
void CEventList::reset() {
    actor_vars_.clear();
}

// nocedit 0x004b09a0
void CEventList::setActorVariable(std::string_view var_name, const CDemonActor *actor) {
    if (actor != nullptr && actor->getActorName().empty()) {
        common::displayErrorAndQuit(
            std::format("Tried to assign actor var {} an actor of type {} with no name", var_name,
                        actor->getActorClassName()));
    }
    const std::optional<std::size_t> found = findActorVariable(var_name);
    if (!found) {
        if (actor == nullptr) {
            return;
        }
        if (actor_vars_.size() >= kMaxActorVariables) {
            common::displayErrorAndQuit(std::format(
                "CEventList::setActorVariable - already too many actor variables.  Max is {}.",
                kMaxActorVariables));
        }
        actor_vars_.push_back(
            {.var_name = std::string(var_name), .actor_name = std::string(actor->getActorName())});
        return;
    }
    if (actor == nullptr) {
        actor_vars_.erase(actor_vars_.begin() + static_cast<std::ptrdiff_t>(*found));
        return;
    }
    actor_vars_[*found] = {.var_name = std::string(var_name),
                           .actor_name = std::string(actor->getActorName())};
}

// The actor is found by its name among the set's, so one not in the set names none.
// nocedit 0x004b0b80
CDemonActor *CEventList::getActorByVarName(std::string_view name) const {
    const std::optional<std::size_t> found = findActorVariable(name);
    if (!found) {
        return nullptr;
    }
    const std::string &actor_name = actor_vars_[*found].actor_name;
    for (CDemonActor *actor : owners_.set.getActors()) {
        if (common::equalsIgnoringAsciiCase(actor->getActorName(), actor_name)) {
            return actor;
        }
    }
    return nullptr;
}

// nocedit 0x004b0bf0
std::optional<std::size_t> CEventList::findActorVariable(std::string_view name) const {
    const auto found = std::ranges::find_if(actor_vars_, [name](const SActorVariable &variable) {
        return common::equalsIgnoringAsciiCase(variable.var_name, name);
    });
    if (found == actor_vars_.end()) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(found - actor_vars_.begin());
}

// The events, timers, counters and game flags aren't kept yet, so each list is empty.
// deferred: the events raised, current and persistent, the timers' seconds left and the counters'
//   values, each by name, and the game flags, with the events' raise, setTimer, setCounter and
//   gameFlagOn
// nocedit 0x004b1380
// bw1 0x004aa9d0
// bw2 0x00492060
// bw3 0x00495850
void CEventList::saveState(CSaveText &save) const {
    save.write(std::format("// CEventList version\n{}\n// eventCount, list\n0\n"
                           "// currentEventCount, list\n0\n// persistentEventCount, list\n0\n"
                           "// timerCount, list(duration, name)\n0\n"
                           "// counterCount, list(value, name)\n0\n",
                           kStateVersion));
    save.write(std::format("// actorVarCount, list(varName, actorName)\n{}\n", actor_vars_.size()));
    for (const SActorVariable &variable : actor_vars_) {
        save.write(std::format("\"{}\", \"{}\"\n", variable.var_name, variable.actor_name));
    }
    save.write("// gameFlagCount, list\n0\n");
}

// The lists that aren't kept yet are passed over, as saveState writes them empty. Variables past
// the 25 there can be are dropped, where the original's overran its list.
// deferred: the events raised, current and persistent, the timers, the counters and the game
//   flags, with the events' raise, setTimer, setCounter and gameFlagOn
// nocedit 0x004b0fc0
// bw1 0x004aa610
// bw2 0x00491ca0
// bw3 0x00495490
void CEventList::loadState(common::CTextScanner &scanner) {
    reset();
    scanner.skipLine();
    int version = 0;
    common::scanFormat(scanner, "%d\n", version);
    if (version > kStateVersion) {
        common::displayErrorAndQuit(
            std::format("CEventList::loadState - file version {} is newer than .EXE, which can "
                        "only handle up to version {}",
                        version, kStateVersion));
    }
    // The events raised, current and persistent, and from version 2 the timers and 3 the
    // counters.
    constexpr int kListsBeforeTimers = 3;
    constexpr int kTimersVersion = 2;
    constexpr int kCountersVersion = 3;
    constexpr int kActorVarsVersion = 4;
    constexpr int kGameFlagsVersion = 5;
    for (int list = 0; list < kListsBeforeTimers; ++list) {
        skipList(scanner);
    }
    if (version >= kTimersVersion) {
        skipList(scanner);
    }
    if (version >= kCountersVersion) {
        skipList(scanner);
    }
    if (version >= kActorVarsVersion) {
        scanner.skipLine();
        int count = 0;
        common::scanFormat(scanner, "%d\n", count);
        for (int index = 0; index < count; ++index) {
            std::string var_name;
            std::string actor_name;
            common::scanFormat(scanner, "\"%[^\"]\" , \"%[^\"]\"\n", var_name, actor_name);
            if (actor_vars_.size() < kMaxActorVariables) {
                actor_vars_.push_back({.var_name = var_name, .actor_name = actor_name});
            }
        }
    }
    if (version >= kGameFlagsVersion) {
        skipList(scanner);
    }
}

} // namespace nocturne::core
