#include "core/event/rulelist.h"
#include "tests/mocks/core/mockeventconditions.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

using ::testing::ElementsAre;
using ::testing::IsEmpty;
using ::testing::Return;
using ::testing::StrictMock;

TEST(CRuleList, IsConcrete) {
    static_assert(!std::is_abstract_v<CRuleList>);
}

TEST(CRuleList, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CRuleList::clear), void (CRuleList::*)()>);
    static_assert(std::is_same_v<decltype(&CRuleList::evaluateAndRun),
                                 int (CRuleList::*)(IEventConditions &) const>);
}

TEST(CRuleList, StartsEmpty) {
    const CRuleList rules;
    EXPECT_THAT(rules.getRules(), IsEmpty());
}

TEST(CRuleList, KeepsItsRulesInOrderUntilCleared) {
    CRuleList rules;
    rules.setRules({{.condition = "true", .event = "Open"}, {.condition = "a", .event = "B"}});
    EXPECT_THAT(rules.getRules(), ElementsAre(SRule{.condition = "true", .event = "Open"},
                                              SRule{.condition = "a", .event = "B"}));
    rules.clear();
    EXPECT_THAT(rules.getRules(), IsEmpty());
}

// The rules after it aren't asked about.
TEST(CRuleList, TheFirstRuleThatHoldsIsRun) {
    CRuleList rules;
    rules.setRules({{.condition = "a", .event = "A"},
                    {.condition = "b", .event = "B"},
                    {.condition = "c", .event = "C"}});
    StrictMock<MockEventConditions> events;
    EXPECT_CALL(events, evaluateCondition(std::string_view("a"))).WillOnce(Return(false));
    EXPECT_CALL(events, evaluateCondition(std::string_view("b"))).WillOnce(Return(true));
    EXPECT_CALL(events, executeCommands(std::string_view("B")));
    EXPECT_EQ(rules.evaluateAndRun(events), 1);
}

TEST(CRuleList, WithNoRuleThatHoldsNothingIsRun) {
    CRuleList rules;
    StrictMock<MockEventConditions> events;
    EXPECT_EQ(rules.evaluateAndRun(events), 0);
    rules.setRules({{.condition = "a", .event = "A"}});
    EXPECT_CALL(events, evaluateCondition(std::string_view("a"))).WillOnce(Return(false));
    EXPECT_EQ(rules.evaluateAndRun(events), 0);
}

} // namespace
} // namespace nocturne::core
