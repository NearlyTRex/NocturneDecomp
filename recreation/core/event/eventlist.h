#pragma once

#include "common/fwd.h"
#include "core/event/eventconditions.h"
#include "core/fwd.h"
#include "engine/fwd.h"

#include <cstddef>
#include <expected>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// What the events find the actors they name in, draw their chances from, find the set's lights
// and cameras in, find bitmaps with, and report a condition that can't be evaluated on.
struct SEventListOwners {
    const CDemonMission &mission;
    CActor &actor;
    CDemonSet &set;
    const engine::CDosIo &dosio;
    engine::CConsole &console;
};

class CEventList : public IEventConditions {
public:
    // A check of a condition or of commands: nothing, or why they are wrong.
    using CheckResult = std::expected<void, std::string>;
    // A condition's value, or why it can't be evaluated.
    using ValueResult = std::expected<bool, std::string>;

    // nocedit 0x004aa260
    explicit CEventList(const SEventListOwners &owners);

    // Forgets the events' state for a new mission, all but the game flags.
    void reset();
    // The events raised since the last frame become the ones the conditions see, and the timers
    // count down, each forgotten as it runs out.
    void process(float delta_time);
    void executeCommands(std::string_view commands) override;
    // The console says why a condition can't be evaluated.
    [[nodiscard]] bool evaluateCondition(std::string_view condition_expression) override;
    // A condition's syntax, the actors it names and the spotlights it asks about. It is evaluated
    // as it is checked, so a randBool draws its chance.
    [[nodiscard]] CheckResult validateCondition(std::string_view expression);
    // Commands separated by ';', each an event to raise or a function of the events': their
    // syntax and what they name.
    [[nodiscard]] CheckResult validateCommands(std::string_view commands);
    void render();
    // A flag that holds until it is cleared, named in capitals. An empty name changes nothing; a
    // 101st flag, or a name longer than 31 characters, is fatal.
    void addOrRemovePersistentEvent(std::string_view name, bool add);
    // A flag that a new mission keeps, until a game is started or loaded; as a persistent event.
    void addOrRemoveGameFlag(std::string_view name, bool add);
    void resetGameFlags();
    // An event that holds for the seconds, counted down by process; none clears it. Fewer than
    // none, or an 11th timer, is fatal.
    void setTimerEvent(std::string_view name, float seconds);
    // A counter at the value; one at 0 is forgotten. An 11th counter is fatal.
    void setCounter(std::string_view name, int value);
    // A counter's value, or 0 for one not set.
    [[nodiscard]] int getCounterValue(std::string_view name) const;
    // Points the variable, ignoring case, at the actor by its name; a null actor clears it. An
    // actor without a name, or a 26th variable, is fatal.
    void setActorVariable(std::string_view var_name, const CDemonActor *actor);
    // The actor the variable names, or null when it names none.
    [[nodiscard]] CDemonActor *getActorByVarName(std::string_view name) const;
    void restartSfxEntries();
    // Who hears of each actor warpTo moves, as the script does to see its focus moved; none
    // until one is set, and an empty one stops.
    using WarpListener = std::function<void(const CDemonActor &warped)>;
    void setWarpListener(WarpListener listener);
    void noteWarp(const CDemonActor &warped) const;
    // What saveState writes, of any version to its own, after forgetting what was there; a newer
    // version is fatal.
    void loadState(common::CTextScanner &scanner);
    // The events raised, current and persistent, the timers, the counters, the actor variables
    // and the game flags, each a heading, a count and a line apiece, as a save holds them.
    void saveState(CSaveText &save) const;

private:
    // An actor variable and the name of the actor it names.
    struct SActorVariable {
        std::string var_name;
        std::string actor_name;
    };
    // An event that holds for its seconds left.
    struct STimer {
        std::string name;
        float seconds;
    };
    struct SCounter {
        std::string name;
        int value;
    };

    [[nodiscard]] std::optional<std::size_t> findActorVariable(std::string_view name) const;
    [[nodiscard]] ValueResult evaluateExpression(std::string_view expression);
    [[nodiscard]] ValueResult evaluateLogicalExpr(std::string_view expression,
                                                  std::size_t &position);
    [[nodiscard]] ValueResult evaluateAtom(std::string_view expression, std::size_t &position);
    // A name standing alone in a condition.
    [[nodiscard]] bool resolveVariable(std::string_view identifier) const;
    [[nodiscard]] CheckResult executeCommandString(std::string_view commands);
    [[nodiscard]] CheckResult executeCommand(std::string_view command);
    [[nodiscard]] CheckResult raiseEvent(std::string_view name);
    // A flag set in capitals, or cleared. Too many flags is fatal with the message.
    void addOrRemoveFlag(std::vector<std::string> &flags, std::string_view name, bool add,
                         std::string_view too_many);
    // The full list's names go to events.txt, a line apiece, for the designer to see what filled
    // it, before the quit with the message.
    [[noreturn]] void quitWithTooMany(const std::vector<std::string> &names,
                                      std::string_view message) const;
    [[nodiscard]] std::optional<std::size_t> findTimer(std::string_view name) const;
    [[nodiscard]] std::optional<std::size_t> findCounter(std::string_view name) const;

    SEventListOwners owners_;
    // Raised this frame, in capitals, and those raised last frame, which the conditions see.
    std::vector<std::string> events_;
    std::vector<std::string> current_events_;
    std::vector<std::string> persistent_events_;
    std::vector<std::string> game_flags_;
    std::vector<STimer> timers_;
    std::vector<SCounter> counters_;
    std::vector<SActorVariable> actor_vars_;
    // Set while conditions or commands are only checked, when the functions in a condition give
    // no value and commands change nothing.
    bool dry_run_ = false;
    WarpListener warp_listener_;
};

} // namespace nocturne::core
