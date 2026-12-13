// =============================================================================
// LESSON 6 [C++20]  abbreviated function templates and constrained auto
// =============================================================================
// C++20 allows `auto` as a parameter type of a normal function. Each auto
// parameter is a template parameter - the function is a template, written
// without the template <...> line:
//
//   auto twice(auto x) { return x + x; }
//   // same as: template <typename T> auto twice(T x) { return x + x; }
//
// A concept in front of auto CONSTRAINS the deduced type, for parameters and
// for variables alike:
//
//   void tick(std::integral auto n);            // only integer types
//   std::floating_point auto r = compute();     // error if compute() isn't
//                                               // a float/double
//
// Constrained auto turns "this happens to compile" into "this is checked":
// if the deduced type isn't what you expected, the build stops right there.
//
// YOUR TASKS
//   6.2  fix the compile error
//   6.1  complete the code
//
// Explanations and solutions: docs/Lesson06_AbbreviatedTemplates.md
// =============================================================================
#pragma once

#include <concepts>

#include "../Tutorial.h"

namespace l06 {

// -----------------------------------------------------------------------------
// EXERCISE 6.1  [complete the code]
// -----------------------------------------------------------------------------
// twice() doubles a value of any type: it should return a double for a
// double, an int for an int. Right now it only takes int, so 1.25 is cut to 1.
// Turn it into an abbreviated function template.
inline int twice(int x)   // TODO
{
    return x + x;
}

// -----------------------------------------------------------------------------
// EXERCISE 6.2  [fix the compile error]
// -----------------------------------------------------------------------------
// games is the number of whole 90-minute matches in total_minutes. The
// constrained auto says it must be an integer - but the division gives a
// double. Fix the expression (keep std::integral auto).
inline int exercise_6_2()
{
    int total_minutes = 400;
    std::integral auto games = total_minutes / 90.0;
    return games;
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(6, 20, "abbreviated function templates and constrained auto");

    tut::exercise("6.1", "complete the code");
    double quarter = 1.25;
    bool ok = tut::check_near("twice(1.25)", twice(quarter), 2.5);
    ok = tut::check("twice(21)", twice(21), 42) && ok;
    if (!ok)
        tut::hint("auto twice(auto x)");

    tut::exercise("6.2", "fix the compile error");
    tut::fixed("whole matches in 400 minutes: " + tut::str(exercise_6_2()));

    return tut::lesson_end(6, lastLesson);
}

} // namespace l06
