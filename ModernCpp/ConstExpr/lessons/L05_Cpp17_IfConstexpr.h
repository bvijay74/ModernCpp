// =============================================================================
// LESSON 5 [C++17]  if constexpr
// =============================================================================
// if constexpr (condition) { ... } else { ... }
//
//   * the condition must be a compile-time constant
//   * the compiler picks the branch while compiling
//   * inside a TEMPLATE, the branch not taken is discarded: it is never
//     compiled for that type, so it may contain code that would not compile
//     for it (for example *value when value isn't a pointer)
//
// An ordinary `if` compiles BOTH branches for every type, even though only
// one of them runs.
//
// YOUR TASKS
//   5.1  fix the compile error
//   5.2  complete the code
//
// Explanations and solutions: docs/Lesson05_IfConstexpr.md
// =============================================================================
#pragma once

#include <type_traits>

#include "../Tutorial.h"

namespace l05 {

// -----------------------------------------------------------------------------
// EXERCISE 5.1  [fix the compile error]
// -----------------------------------------------------------------------------
// value_of(p) should follow a pointer, value_of(n) should return n itself.
// Calling it with an int fails to compile. Fix the function.
template <typename T>
int value_of(T v)
{
    if (std::is_pointer_v<T>)
        return *v;
    else
        return v;
}

// -----------------------------------------------------------------------------
// EXERCISE 5.2  [complete the code]
// -----------------------------------------------------------------------------
// Return "integer" for integer types, "floating point" for float/double, and
// "other" for everything else. Use if constexpr with
// std::is_integral_v<T> and std::is_floating_point_v<T>.
template <typename T>
constexpr const char* kind_of()
{
    return "?";   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(5, 17, "if constexpr");

    tut::exercise("5.1", "fix the compile error");
    int n = 42;
    tut::fixed("value_of(n) = " + tut::str(value_of(n)) + ", value_of(&n) = " + tut::str(value_of(&n)));

    tut::exercise("5.2", "complete the code");
    bool ok = tut::check("kind_of<int>()", kind_of<int>(), "integer");
    ok = tut::check("kind_of<long>()", kind_of<long>(), "integer") && ok;
    ok = tut::check("kind_of<double>()", kind_of<double>(), "floating point") && ok;
    ok = tut::check("kind_of<const char*>()", kind_of<const char*>(), "other") && ok;
    if (!ok)
        tut::hint("if constexpr (std::is_integral_v<T>) return \"integer\"; else if constexpr ...");

    return tut::lesson_end(5, lastLesson);
}

} // namespace l05
