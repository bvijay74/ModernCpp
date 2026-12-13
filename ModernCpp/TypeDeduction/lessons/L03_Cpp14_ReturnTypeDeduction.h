// =============================================================================
// LESSON 3 [C++14]  return type deduction and decltype(auto)
// =============================================================================
// C++14 deduces a function's return type from its return statements:
//
//   auto square(int x) { return x * x; }          // returns int
//
// Rules:
//   * Every return statement must deduce the SAME type.
//   * `auto` as a return type decays like an auto variable: it never returns
//     a reference.
//   * `decltype(auto)` deduces with the decltype rules instead, so it keeps
//     references: returning v[i] gives int& - the caller can assign to it.
//     (Careful: decltype(auto) with `return (local);` returns a reference to
//     a local variable - a dangling reference.)
//
// YOUR TASKS
//   3.1, 3.2  fix the compile errors (the lesson builds only after both)
//
// Explanations and solutions: docs/Lesson03_ReturnTypeDeduction.md
// =============================================================================
#pragma once

#include <cstddef>
#include <vector>

#include "../Tutorial.h"

namespace l03 {

// -----------------------------------------------------------------------------
// EXERCISE 3.1  [fix the compile error]
// -----------------------------------------------------------------------------
// element(v, i) should give access to the element itself, so that
// element(v, 0) = 7 changes the vector. Fix the return type of element().
inline auto element(std::vector<int>& v, std::size_t i)
{
    return v[i];
}

inline int exercise_3_1()
{
    std::vector<int> v = {1, 2, 3};
    element(v, 0) = 7;
    return v[0];
}

// -----------------------------------------------------------------------------
// EXERCISE 3.2  [fix the compile error]
// -----------------------------------------------------------------------------
// average() returns a double. Its two return statements deduce different
// types. Fix the first return statement.
inline auto average(const std::vector<int>& v)
{
    if (v.empty())
        return 0;
    double sum = 0;
    for (int x : v)
        sum += x;
    return sum / v.size();
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(3, 14, "return type deduction and decltype(auto)");

    tut::exercise("3.1", "fix the compile error");
    tut::fixed("element(v, 0) = 7 changed the vector: v[0] = " + tut::str(exercise_3_1()));

    tut::exercise("3.2", "fix the compile error");
    tut::fixed("average({1, 2}) = " + tut::str(average(std::vector<int>{1, 2})));

    return tut::lesson_end(3, lastLesson);
}

} // namespace l03
