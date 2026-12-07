#include "core/event/eventlist.h"

#include <gtest/gtest.h>

#include <string_view>
#include <type_traits>

namespace nocturne::core {
namespace {

TEST(CEventList, IsConcrete) {
    static_assert(!std::is_abstract_v<CEventList>);
}

TEST(CEventList, AnswersTheActorsConditions) {
    static_assert(std::is_base_of_v<IEventConditions, CEventList>);
}

TEST(CEventList, Constructors) {
    static_assert(std::is_constructible_v<CEventList, const SEventListOwners &>);
}

TEST(CEventList, PublicInterface) {
    static_assert(std::is_same_v<decltype(&CEventList::reset), void (CEventList::*)()>);
    static_assert(std::is_same_v<decltype(&CEventList::process), void (CEventList::*)(float)>);
    static_assert(std::is_same_v<decltype(&CEventList::executeCommands),
                                 void (CEventList::*)(std::string_view)>);
    static_assert(std::is_same_v<decltype(&CEventList::evaluateCondition),
                                 bool (CEventList::*)(std::string_view)>);
    static_assert(std::is_same_v<decltype(&CEventList::render), void (CEventList::*)()>);
    static_assert(std::is_same_v<decltype(&CEventList::addOrRemovePersistentEvent),
                                 void (CEventList::*)(std::string_view, bool)>);
    static_assert(std::is_same_v<decltype(&CEventList::addOrRemoveGameFlag),
                                 void (CEventList::*)(std::string_view, bool)>);
    static_assert(std::is_same_v<decltype(&CEventList::resetGameFlags), void (CEventList::*)()>);
    static_assert(std::is_same_v<decltype(&CEventList::setTimerEvent),
                                 void (CEventList::*)(std::string_view, float)>);
    static_assert(std::is_same_v<decltype(&CEventList::setCounter),
                                 void (CEventList::*)(std::string_view, int)>);
    static_assert(std::is_same_v<decltype(&CEventList::getCounterValue),
                                 int (CEventList::*)(std::string_view) const>);
    static_assert(std::is_same_v<decltype(&CEventList::restartSfxEntries), void (CEventList::*)()>);
}

} // namespace
} // namespace nocturne::core
