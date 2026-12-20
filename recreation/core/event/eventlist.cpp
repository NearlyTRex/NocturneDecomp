#include "core/event/eventlist.h"

#include "common/error/error.h"
#include "common/text/ascii.h"
#include "common/text/scanformat.h"
#include "common/text/textscanner.h"
#include "core/actor/demonactor.h"
#include "core/actor/savetext.h"
#include "core/event/eventchecks.h"
#include "core/set/demonset.h"
#include "engine/dosio/dosio.h"
#include "platform/file.h"
#include "platform/filesystem.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {
namespace {

// The most actor variables, persistent events or game flags, timers and counters there can be at
// once. Game flags are as many as persistent events in every game, where nocedit and BW2 had 10,
// BW1 40 and BW3 50.
constexpr std::size_t kMaxActorVariables = 25;
constexpr std::size_t kMaxFlags = 100;
constexpr std::size_t kMaxTimers = 10;
constexpr std::size_t kMaxCounters = 10;
// The version saveState writes.
constexpr int kStateVersion = 5;
// Where a list that filled up is written before the quit.
constexpr std::string_view kEventsDumpFile = "events.txt";

// The flag of that name, ignoring case, among the flags.
auto findFlag(std::vector<std::string> &flags, std::string_view name) {
    return std::ranges::find_if(flags, [name](const std::string &flag) {
        return common::equalsIgnoringAsciiCase(flag, name);
    });
}

// A list of names: its heading, its count and a line apiece.
void saveNames(CSaveText &save, std::string_view heading, const std::vector<std::string> &names) {
    save.write(std::format("{}\n{}\n", heading, names.size()));
    for (const std::string &name : names) {
        save.write(std::format("{}\n", name));
    }
}

// What saveNames writes, in place of the names.
void loadNames(common::CTextScanner &scanner, std::vector<std::string> &names) {
    scanner.skipLine();
    int count = 0;
    common::scanFormat(scanner, "%d\n", count);
    names.clear();
    for (int index = 0; index < count; ++index) {
        std::string name;
        common::scanFormat(scanner, "%[^\n]\n", name);
        names.push_back(name);
    }
}

} // namespace

// nocedit 0x004aaa50
CEventList::CEventList(const SEventListOwners &owners) : owners_(owners) {}

// deferred: emptying the event sounds, with playSfx
// nocedit 0x004aaa70
void CEventList::reset() {
    events_.clear();
    current_events_.clear();
    persistent_events_.clear();
    timers_.clear();
    counters_.clear();
    actor_vars_.clear();
}

// deferred: BW1's and BW3's event sounds stepped after the timers, with playSfx
// deferred: a network game's gas room escape raised for a choking hero who walked out, with
//   CNetGame's sim hooks (the decomp's NOCTURNE_AUTHENTIC_NETPLAY)
// nocedit 0x004aaac0
void CEventList::process(float delta_time) {
    current_events_ = std::exchange(events_, {});
    for (STimer &timer : timers_) {
        timer.seconds -= delta_time;
    }
    std::erase_if(timers_, [](const STimer &timer) { return timer.seconds <= 0.0F; });
}

// The full list goes to events.txt before the quit, as BW1 and BW3 have it.
// dropped: findPersistentEvent, findFlag's case-blind search of the list does its lookup
// nocedit 0x004b0330
// bw1 0x004a9870
// bw3 0x004946f0
void CEventList::addOrRemovePersistentEvent(std::string_view name, bool add) {
    addOrRemoveFlag(persistent_events_, name, add, "Too many persistent events - check events.txt");
}

// The full list goes to events.txt before the quit, as BW1 and BW3 have it.
// dropped: findGameFlag, findFlag's case-blind search of the list does its lookup
// nocedit 0x004b0470
void CEventList::addOrRemoveGameFlag(std::string_view name, bool add) {
    addOrRemoveFlag(game_flags_, name, add, "Too many game flags - check events.txt!");
}

void CEventList::addOrRemoveFlag(std::vector<std::string> &flags, std::string_view name, bool add,
                                 std::string_view too_many) {
    if (name.empty()) {
        return;
    }
    const auto found = findFlag(flags, name);
    if (!add) {
        if (found != flags.end()) {
            flags.erase(found);
        }
        return;
    }
    if (found != flags.end()) {
        return;
    }
    if (flags.size() >= kMaxFlags) {
        quitWithTooMany(flags, too_many);
    }
    if (name.size() > kMaxEventName) {
        common::displayErrorAndQuit(std::format("Event name {} too long!", name));
    }
    flags.push_back(common::toUpperAscii(name));
}

// A file that can't be written leaves only the quit.
void CEventList::quitWithTooMany(const std::vector<std::string> &names,
                                 std::string_view message) const {
    if (const std::unique_ptr<platform::IFile> file =
            owners_.dosio.getFile("", kEventsDumpFile, platform::EFileMode::Write)) {
        std::string text;
        for (const std::string &name : names) {
            text += name + '\n';
        }
        static_cast<void>(file->write(std::as_bytes(std::span(text))));
    }
    common::displayErrorAndQuit(message);
}

// deferred: BW1-3's puzzleModeHard and combatModeHard flags raised again for the hard puzzle
//   and combat difficulties, with a manifest key for the flags
// nocedit 0x004b0460
void CEventList::resetGameFlags() {
    game_flags_.clear();
}

// nocedit 0x004b05a0
void CEventList::setTimerEvent(std::string_view name, float seconds) {
    if (seconds < 0.0F) {
        common::displayErrorAndQuit(std::format(
            "CEventList::setTimerEvent - invalid duration for {}: {:f}", name, seconds));
    }
    const std::optional<std::size_t> found = findTimer(name);
    if (!found) {
        if (seconds > 0.0F) {
            if (timers_.size() >= kMaxTimers) {
                common::displayErrorAndQuit("CEventList::setTimerEvent - too many timers!");
            }
            timers_.push_back({.name = std::string(name), .seconds = seconds});
        }
        return;
    }
    if (seconds <= 0.0F) {
        timers_.erase(timers_.begin() + static_cast<std::ptrdiff_t>(*found));
        return;
    }
    timers_[*found].seconds = seconds;
}

// nocedit 0x004b0720
void CEventList::setCounter(std::string_view name, int value) {
    const std::optional<std::size_t> found = findCounter(name);
    if (!found) {
        if (value != 0) {
            if (counters_.size() >= kMaxCounters) {
                common::displayErrorAndQuit("CEventList::setCounter - too many counters!");
            }
            counters_.push_back({.name = std::string(name), .value = value});
        }
        return;
    }
    if (value == 0) {
        counters_.erase(counters_.begin() + static_cast<std::ptrdiff_t>(*found));
        return;
    }
    counters_[*found].value = value;
}

// nocedit 0x004b0830
int CEventList::getCounterValue(std::string_view name) const {
    const std::optional<std::size_t> found = findCounter(name);
    return found ? counters_[*found].value : 0;
}

// nocedit 0x004b0900
std::optional<std::size_t> CEventList::findTimer(std::string_view name) const {
    const auto found = std::ranges::find_if(timers_, [name](const STimer &timer) {
        return common::equalsIgnoringAsciiCase(timer.name, name);
    });
    if (found == timers_.end()) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(found - timers_.begin());
}

// nocedit 0x004b0950
std::optional<std::size_t> CEventList::findCounter(std::string_view name) const {
    const auto found = std::ranges::find_if(counters_, [name](const SCounter &counter) {
        return common::equalsIgnoringAsciiCase(counter.name, name);
    });
    if (found == counters_.end()) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(found - counters_.begin());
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

// nocedit 0x004b1380
// bw1 0x004aa9d0
// bw2 0x00492060
// bw3 0x00495850
void CEventList::saveState(CSaveText &save) const {
    save.write(std::format("// CEventList version\n{}\n", kStateVersion));
    saveNames(save, "// eventCount, list", events_);
    saveNames(save, "// currentEventCount, list", current_events_);
    saveNames(save, "// persistentEventCount, list", persistent_events_);
    save.write(std::format("// timerCount, list(duration, name)\n{}\n", timers_.size()));
    for (const STimer &timer : timers_) {
        save.write(std::format("{:f}, {}\n", timer.seconds, timer.name));
    }
    save.write(std::format("// counterCount, list(value, name)\n{}\n", counters_.size()));
    for (const SCounter &counter : counters_) {
        save.write(std::format("{}, {}\n", counter.value, counter.name));
    }
    save.write(std::format("// actorVarCount, list(varName, actorName)\n{}\n", actor_vars_.size()));
    for (const SActorVariable &variable : actor_vars_) {
        save.write(std::format("\"{}\", \"{}\"\n", variable.var_name, variable.actor_name));
    }
    saveNames(save, "// gameFlagCount, list", game_flags_);
}

// A state from before version 5 keeps the game flags as they were. Variables past the 25 there
// can be are dropped, where the original's overran its list.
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
    constexpr int kTimersVersion = 2;
    constexpr int kCountersVersion = 3;
    constexpr int kActorVarsVersion = 4;
    constexpr int kGameFlagsVersion = 5;
    loadNames(scanner, events_);
    loadNames(scanner, current_events_);
    loadNames(scanner, persistent_events_);
    if (version >= kTimersVersion) {
        scanner.skipLine();
        int count = 0;
        common::scanFormat(scanner, "%d\n", count);
        for (int index = 0; index < count; ++index) {
            STimer timer{};
            common::scanFormat(scanner, "%f, %[^\n]\n", timer.seconds, timer.name);
            timers_.push_back(timer);
        }
    }
    if (version >= kCountersVersion) {
        scanner.skipLine();
        int count = 0;
        common::scanFormat(scanner, "%d\n", count);
        for (int index = 0; index < count; ++index) {
            SCounter counter{};
            common::scanFormat(scanner, "%d, %[^\n]\n", counter.value, counter.name);
            counters_.push_back(counter);
        }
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
        loadNames(scanner, game_flags_);
    }
}

} // namespace nocturne::core
