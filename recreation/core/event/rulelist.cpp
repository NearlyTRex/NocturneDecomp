#include "core/event/rulelist.h"

#include "core/event/eventconditions.h"

#include <algorithm>
#include <span>
#include <utility>
#include <vector>

namespace nocturne::core {

// nocedit 0x004b1670
void CRuleList::clear() {
    rules_.clear();
}

// The original's findFirst, which only this called, is its search.
// nocedit 0x004b18e0
// nocedit 0x004b1890
// nocturne 0x00481890
// nocturne 0x00481840
// bw2 0x004925c0
// bw2 0x00492570
int CRuleList::evaluateAndRun(IEventConditions &events) const {
    const auto rule = std::ranges::find_if(rules_, [&events](const SRule &tried) {
        return events.evaluateCondition(tried.condition);
    });
    if (rule == rules_.end()) {
        return 0;
    }
    events.executeCommands(rule->event);
    return 1;
}

void CRuleList::setRules(std::vector<SRule> rules) {
    rules_ = std::move(rules);
}

std::span<const SRule> CRuleList::getRules() const {
    return rules_;
}

} // namespace nocturne::core
