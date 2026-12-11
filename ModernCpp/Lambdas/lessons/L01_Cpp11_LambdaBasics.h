// =============================================================================
// LESSON 1 [C++11]  lambda expressions and captures
// =============================================================================
// A lambda is a function you write where you need it:
//
//   [captures](parameters) -> return_type { body }
//   auto is_even = [](int x) { return x % 2 == 0; };
//   std::count_if(v.begin(), v.end(), is_even);
//
// The return type is deduced, so "-> type" is usually left out.
// The capture list says which local variables the body may use:
//   []         nothing
//   [x]        a COPY of x, taken when the lambda is created (read-only)
//   [&x]       a REFERENCE to x: sees and changes the real x
//   [=] / [&]  everything the body uses, by copy / by reference
//   [this]     the members of the current object
// Prefer naming each capture: you see what the lambda depends on.
//
// YOUR TASKS
//   1.1, 1.2  fix the compile errors (the lesson builds only after both)
//   1.3       complete the code
//
// Explanations and solutions: docs/Lesson01_LambdaBasics.md
// =============================================================================
#pragma once

#include <algorithm>
#include <functional>
#include <vector>

#include "../Tutorial.h"

namespace l01 {

// -----------------------------------------------------------------------------
// EXERCISE 1.1  [fix the compile error]
// -----------------------------------------------------------------------------
// Count the values above the limit. The lambda can't see `limit`.
// Fix the capture list.
int exercise_1_1()
{
    std::vector<int> values = {3, 8, 1, 9, 4};
    int limit = 5;
    return static_cast<int>(std::count_if(values.begin(), values.end(), [](int x) { return x > limit; }));
}

// -----------------------------------------------------------------------------
// EXERCISE 1.2  [fix the compile error]
// -----------------------------------------------------------------------------
// tick() should count how often it is called, in the variable `count`
// (count must be 3 afterwards). Fix the capture list.
int exercise_1_2()
{
    int count = 0;
    auto tick = [count]() { ++count; };
    tick();
    tick();
    tick();
    return count;
}

// -----------------------------------------------------------------------------
// EXERCISE 1.3  [complete the code]
// -----------------------------------------------------------------------------
// Sort the scores from highest to lowest. std::sort takes a comparison as its
// third argument: "should a come before b?". Replace std::less<int>() with a
// lambda.
inline void sort_descending(std::vector<int>& scores)
{
    std::sort(scores.begin(), scores.end(), std::less<int>());   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(1, 11, "lambda expressions and captures");

    tut::exercise("1.1", "fix the compile error");
    tut::fixed("values above the limit: " + tut::str(exercise_1_1()));

    tut::exercise("1.2", "fix the compile error");
    if (!tut::check("count after three ticks", exercise_1_2(), 3))
        tut::hint("a copy can't change the original - capture count by reference");

    tut::exercise("1.3", "complete the code");
    std::vector<int> scores = {40, 15, 30, 0};
    sort_descending(scores);
    bool ok = tut::check("scores[0]", scores[0], 40);
    ok = tut::check("scores[3]", scores[3], 0) && ok;
    if (!ok)
        tut::hint("[](int a, int b) { return a > b; }");

    return tut::lesson_end(1, lastLesson);
}

} // namespace l01
