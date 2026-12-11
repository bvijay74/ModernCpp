// =============================================================================
// LESSON 3 [C++20]  contains(), std::erase and std::erase_if
// =============================================================================
// contains(key)  (C++20) on map, set and their unordered versions: a plain
//                bool, instead of count(key) != 0 or find(key) != end().
//
// REMOVING ELEMENTS
// Before C++20, removing values from a vector took the "erase-remove idiom":
//     v.erase(std::remove(v.begin(), v.end(), 0), v.end());
// std::remove only MOVES the kept elements forward and returns the new end;
// erase() then cuts off the rest. Forget the second argument and only ONE
// element is erased - a classic bug that compiles fine.
//
// C++20 adds free functions that do it right, for every standard container:
//     std::erase(v, 0);                                  // by value
//     std::erase_if(v, [](int x) { return x < 0; });     // by condition
//     std::erase_if(m, [](const auto& kv) { ... });      // maps: by key/value pair
// They return how many elements were removed.
//
// YOUR TASKS
//   3.1, 3.2, 3.3  complete the code
//
// Explanations and solutions: docs/Lesson03_ContainsErase.md
// =============================================================================
#pragma once

#include <algorithm>
#include <map>
#include <string>
#include <vector>

#include "../Tutorial.h"

namespace l03 {

// -----------------------------------------------------------------------------
// EXERCISE 3.1  [complete the code]
// -----------------------------------------------------------------------------
// Is the player in the map? Use contains().
inline bool has_player(const std::map<std::string, int>& ratings, const std::string& name)
{
    (void)ratings;
    (void)name;
    return false;   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 3.2  [complete the code]
// -----------------------------------------------------------------------------
// Remove every 0 from the readings. This is the classic erase-remove bug:
// it compiles, but only one element is erased. Replace it with std::erase.
inline void remove_zeros(std::vector<int>& readings)
{
    readings.erase(std::remove(readings.begin(), readings.end(), 0));   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 3.3  [complete the code]
// -----------------------------------------------------------------------------
// Remove all players rated below 1000. Use std::erase_if on the map.
inline void remove_beginners(std::map<std::string, int>& ratings)
{
    (void)ratings;   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(3, 20, "contains(), std::erase and std::erase_if");

    std::map<std::string, int> ratings = {{"Ana", 1500}, {"Ben", 800}, {"Cy", 950}, {"Di", 1200}};

    tut::exercise("3.1", "complete the code");
    bool ok = tut::check("has_player(\"Ana\")", has_player(ratings, "Ana") ? "yes" : "no", "yes");
    ok = tut::check("has_player(\"Zoe\")", has_player(ratings, "Zoe") ? "yes" : "no", "no") && ok;
    if (!ok)
        tut::hint("return ratings.contains(name);");

    tut::exercise("3.2", "complete the code");
    std::vector<int> readings = {5, 0, 7, 0, 0, 9};
    remove_zeros(readings);
    ok = tut::check("readings.size()", static_cast<int>(readings.size()), 3);
    ok = tut::check("readings.back()", readings.empty() ? -1 : readings.back(), 9) && ok;
    if (!ok)
        tut::hint("std::erase(readings, 0);");

    tut::exercise("3.3", "complete the code");
    remove_beginners(ratings);
    ok = tut::check("players left", static_cast<int>(ratings.size()), 2);
    ok = tut::check("Ben removed?", ratings.contains("Ben") ? "no" : "yes", "yes") && ok;
    if (!ok)
        tut::hint("std::erase_if(ratings, [](const auto& entry) { return entry.second < 1000; });");

    return tut::lesson_end(3, lastLesson);
}

} // namespace l03
