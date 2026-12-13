// =============================================================================
// LESSON 4 [C++17]  structured bindings
// =============================================================================
// A structured binding gives names to the parts of an object in one
// declaration:
//
//   std::pair<int, int> range = min_max(values);
//   auto [lo, hi] = min_max(values);           // lo = .first, hi = .second
//   for (const auto& [name, score] : table)    // each map entry: key, value
//   auto [x, y, z] = point;                    // a struct with 3 public members
//
// It works for std::pair, std::tuple, std::array, C arrays and structs whose
// data members are all public. The number of names must match the number of
// parts exactly.
//
// The `auto` (with & or const&) applies to a hidden object that holds the
// whole value; the names refer to its parts:
//   auto [a, b] = x;          a COPY of x; changing a doesn't change x
//   auto& [a, b] = x;         refers to x itself
//   const auto& [a, b] = x;   read-only, no copy
//
// YOUR TASKS
//   4.2       fix the compile error
//   4.1, 4.3  complete the code
//
// Explanations and solutions: docs/Lesson04_StructuredBindings.md
// =============================================================================
#pragma once

#include <algorithm>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "../Tutorial.h"

namespace l04 {

inline std::pair<int, int> min_max(const std::vector<int>& values)
{
    auto [lowest, highest] = std::minmax_element(values.begin(), values.end());
    return {*lowest, *highest};
}

// -----------------------------------------------------------------------------
// EXERCISE 4.1  [complete the code]
// -----------------------------------------------------------------------------
// Return the spread (highest - lowest) of the values. Unpack the pair from
// min_max() into two named variables with a structured binding.
inline int spread(const std::vector<int>& values)
{
    std::pair<int, int> range = min_max(values);   // TODO
    (void)range;
    int lo = 0;   // TODO
    int hi = 0;   // TODO
    return hi - lo;
}

// -----------------------------------------------------------------------------
// EXERCISE 4.2  [fix the compile error]
// -----------------------------------------------------------------------------
// Score has three members. The structured binding names only two of them.
// Fix the binding.
struct Score {
    std::string player;
    int points;
    int games;
};

inline int exercise_4_2()
{
    Score best{"Ana", 42, 6};
    auto [player, points] = best;
    return player.size() == 3 ? points / games : 0;
}

// -----------------------------------------------------------------------------
// EXERCISE 4.3  [complete the code]
// -----------------------------------------------------------------------------
// Return the name of the player with the most points. Loop over the map with
// a structured binding for the key and the value.
inline std::string leader(const std::map<std::string, int>& table)
{
    (void)table;
    return "?";   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(4, 17, "structured bindings");

    tut::exercise("4.1", "complete the code");
    if (!tut::check("spread({4, 9, 1, 7})", spread({4, 9, 1, 7}), 8))
        tut::hint("auto [lo, hi] = min_max(values);");

    tut::exercise("4.2", "fix the compile error");
    tut::fixed("Ana's points per game: " + tut::str(exercise_4_2()));

    tut::exercise("4.3", "complete the code");
    std::map<std::string, int> table = {{"Ana", 30}, {"Ben", 45}, {"Cy", 15}};
    if (!tut::check("leader(table)", leader(table), "Ben"))
        tut::hint("for (const auto& [name, points] : table) { if (points > best_points) ... }");

    return tut::lesson_end(4, lastLesson);
}

} // namespace l04
