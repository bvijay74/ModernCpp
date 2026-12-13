// =============================================================================
// LESSON 5 [C++20]  the three-way comparison operator <=>
// =============================================================================
// Before C++20 a comparable class needed up to six operators: == != < <= > >=.
// C++20 needs at most two:
//
//   auto operator<=>(const Version&) const = default;
//
// A defaulted <=> compares the members one by one, in declaration order (like
// comparing words letter by letter), and also gives you a defaulted ==.
// The compiler rewrites a < b as (a <=> b) < 0, and a != b as !(a == b).
//
// a <=> b returns an ORDERING, not a bool:
//   std::strong_ordering   less, equal, greater (ints, strings)
//   std::weak_ordering     equivalent values may still differ (case-insensitive text)
//   std::partial_ordering  some values can't be compared (double NaN)
// Compare the result with 0: (a <=> b) < 0 means a < b.
//
// When the order isn't "all members in declaration order", write <=> yourself
// and return the ordering of the member(s) that matter. A hand-written <=> does
// NOT give you ==; default or write that one separately.
//
// YOUR TASKS
//   5.1  fix the compile error
//   5.2  complete the code
//
// Explanations and solutions: docs/Lesson05_Spaceship.md
// =============================================================================
#pragma once

#include <compare>
#include <string>

#include "../Tutorial.h"

namespace l05 {

// -----------------------------------------------------------------------------
// EXERCISE 5.1  [fix the compile error]
// -----------------------------------------------------------------------------
// Versions are compared major first, then minor, then patch - exactly the
// order of the members. The code below uses <, >= and ==, but Version has no
// comparison operators. Add ONE line to Version.
struct Version {
    int major;
    int minor;
    int patch;
};

inline std::string exercise_5_1()
{
    Version installed{2, 4, 1};
    Version latest{2, 10, 0};
    bool older = installed < latest;
    bool same = installed == Version{2, 4, 1};
    bool newer_or_equal = latest >= installed;
    return std::string(older ? "older" : "?") + ", " + (same ? "same" : "?") + ", " + (newer_or_equal ? "not newer" : "?");
}

// -----------------------------------------------------------------------------
// EXERCISE 5.2  [complete the code]
// -----------------------------------------------------------------------------
// Scores should be ordered by points only; the player's name doesn't matter.
// The defaulted <=> compares the name first. Write it yourself.
struct Score {
    std::string player;
    int points;

    auto operator<=>(const Score&) const = default;   // TODO: compare by points only
};

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(5, 20, "the three-way comparison operator <=>");

    tut::exercise("5.1", "fix the compile error");
    tut::fixed("2.4.1 vs 2.10.0: " + exercise_5_1());

    tut::exercise("5.2", "complete the code");
    Score zed{"Zed", 10};
    Score ana{"Ana", 20};
    bool ok = tut::check("Zed (10) < Ana (20)", zed < ana ? "true" : "false", "true");
    ok = tut::check("Ana (20) > Zed (10)", ana > zed ? "true" : "false", "true") && ok;
    if (!ok)
        tut::hint("std::strong_ordering operator<=>(const Score& other) const { return points <=> other.points; }");

    return tut::lesson_end(5, lastLesson);
}

} // namespace l05
