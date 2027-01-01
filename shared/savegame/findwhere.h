#pragma once

namespace nocturne::savegame {

// The first item that matches, or null. std::find_if gives an iterator, which for an array is a
// pointer in some standard libraries and a class in others.
template <typename Items, typename Matches>
const typename Items::value_type *findWhere(const Items &items, const Matches &matches) {
    for (const auto &item : items) {
        if (matches(item)) {
            return &item;
        }
    }
    return nullptr;
}

} // namespace nocturne::savegame
