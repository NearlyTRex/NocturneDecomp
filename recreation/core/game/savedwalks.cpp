#include "core/game/savedwalks.h"

#include "common/text/scanformat.h"
#include "common/text/textscanner.h"
#include "core/actor/actor_functions.h"
#include "core/actor/demonactor.h"
#include "core/charactr/character.h"
#include "core/charactr/scriptedwalk.h"
#include "core/charactr/walkstate.h"
#include "core/door/door.h"
#include "core/game/saveblocks.h"
#include "core/mission/demonmission.h"

#include <algorithm>
#include <format>
#include <memory>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {
namespace {

constexpr std::string_view kLabel = "Walks";
// What a walk to no actor, or no door, is written as.
constexpr std::string_view kNoActor = "(none)";
constexpr int kFieldCount = 8;

[[nodiscard]] std::string_view nameOf(const CDemonActor *actor) {
    return actor == nullptr ? kNoActor : actor->getActorName();
}

// The line's walk taken up by its walker.
void loadWalk(std::string_view line, const CDemonMission &mission) {
    common::CTextScanner scanner(line);
    std::string walker_name;
    std::string target_name;
    std::string door_name;
    int state = 0;
    int is_turn = 0;
    SScriptedWalk walk;
    if (common::scanFormat(scanner, R"("%[^"]","%[^"]","%[^"]",%d,%f,%f,%f,%d)", walker_name,
                           target_name, door_name, state, walk.min_distance, walk.max_distance,
                           walk.timeout, is_turn) != kFieldCount ||
        state < 0 || std::cmp_greater(state, std::to_underlying(EWalkState::kNoPath))) {
        return;
    }
    walk.state = static_cast<EWalkState>(state);
    walk.is_turn = is_turn != 0;
    walk.target = mission.findActorByName(target_name);
    walk.door = castToClass<CDoor>(mission.findActorByName(door_name));
    auto *walker = castToClass<CCharacter>(mission.findActorByName(walker_name));
    if (walker == nullptr || (walk.target == nullptr && target_name != kNoActor) ||
        (walk.door == nullptr && door_name != kNoActor)) {
        return;
    }
    walker->resumeWalk(walk);
}

} // namespace

std::optional<SSaveBlock> saveWalks(const CDemonMission &mission) {
    SSaveBlock block{.label = std::string(kLabel), .lines = {}};
    for (const std::unique_ptr<CDemonActor> &actor : mission.getActors()) {
        const auto *walker = castToClass<CCharacter>(actor.get());
        if (walker == nullptr) {
            continue;
        }
        if (const std::optional<SScriptedWalk> walk = walker->getScriptedWalk()) {
            block.lines.push_back(std::format(
                R"("{}","{}","{}",{},{},{},{},{})", walker->getActorName(), nameOf(walk->target),
                nameOf(walk->door), std::to_underlying(walk->state), walk->min_distance,
                walk->max_distance, walk->timeout, walk->is_turn ? 1 : 0));
        }
    }
    return block.lines.empty() ? std::nullopt : std::optional(std::move(block));
}

void loadWalks(std::span<const SSaveBlock> blocks, const CDemonMission &mission) {
    const auto block = std::ranges::find(blocks, kLabel, &SSaveBlock::label);
    if (block == blocks.end()) {
        return;
    }
    for (const std::string &line : block->lines) {
        loadWalk(line, mission);
    }
}

} // namespace nocturne::core
