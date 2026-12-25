#pragma once

#include "core/fwd.h"

#include <span>
#include <string>
#include <vector>

namespace nocturne::core {

// An event that runs when its condition holds.
struct SRule {
    std::string condition;
    std::string event;

    bool operator==(const SRule &) const = default;
};

// Rules checked in their order.
class CRuleList {
public:
    void clear();
    // The event of the first rule whose condition holds, run; 0 when none does.
    int evaluateAndRun(IEventConditions &events) const;
    // The original held five.
    void setRules(std::vector<SRule> rules);

    [[nodiscard]] std::span<const SRule> getRules() const;

private:
    std::vector<SRule> rules_;
};

} // namespace nocturne::core
