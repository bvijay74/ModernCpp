// =============================================================================
// LESSON 2 [C++20]  concepts and requires clauses
// =============================================================================
// A CONCEPT is a named, compile-time true/false condition on types:
//
//   template <typename T>
//   concept Number = std::integral<T> || std::floating_point<T>;
//
// There are three ways to put a concept (or any constraint) on a template:
//
//   template <Number T> T square(T x);                         // in the parameter list
//   template <typename T> requires Number<T> T square(T x);    // a requires clause
//   Number auto square(Number auto x);                         // constrained auto
//
// A call with a type that doesn't satisfy the constraint doesn't compile -
// and the error says WHICH constraint failed, instead of an error deep inside
// the template's body. <concepts> provides the common ones: std::integral,
// std::floating_point, std::same_as, std::convertible_to, std::derived_from,
// std::totally_ordered (has < > <= >=), std::invocable ...
//
// Like SFINAE, an unsatisfied constraint just removes the template from the
// candidates. A requires-expression can ask "would this call compile?" and
// get true or false instead of an error.
//
// YOUR TASKS
//   2.1  fix the compile error
//   2.2  complete the code
//
// Explanations and solutions: docs/Lesson02_RequiresClauses.md
// =============================================================================
#pragma once

#include <concepts>
#include <string>

#include "../Tutorial.h"

namespace l02 {

// -----------------------------------------------------------------------------
// EXERCISE 2.1  [fix the compile error]
// -----------------------------------------------------------------------------
// A concept is a template: it needs a template parameter list in front.
// Fix the definition of Number.
concept Number = std::integral<T> || std::floating_point<T>;

template <Number T>
T square(T x)
{
    return x * x;
}

// -----------------------------------------------------------------------------
// EXERCISE 2.2  [complete the code]
// -----------------------------------------------------------------------------
// largest() needs < . Right now it accepts every type, and a type without <
// only fails deep inside the body. Add a requires clause so that it only
// accepts types for which std::totally_ordered<T> holds.
template <typename T>
const T& largest(const T& a, const T& b)
{
    return a < b ? b : a;
}

struct Point {   // has no < : can't be ordered
    int x;
    int y;
};

// Would largest(x, x) compile for a T? (true or false, never an error)
template <typename T>
constexpr bool largest_accepts = requires(const T& x) { largest(x, x); };

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(2, 20, "concepts and requires clauses");

    tut::exercise("2.1", "fix the compile error");
    tut::fixed("square(7) = " + tut::str(square(7)) + ", square(1.5) = " + tut::str(square(1.5)));

    tut::exercise("2.2", "complete the code");
    bool ok = tut::check("largest(3, 8)", largest(3, 8), 8);
    ok = tut::check("largest accepts int", largest_accepts<int> ? "yes" : "no", "yes") && ok;
    ok = tut::check("largest accepts std::string", largest_accepts<std::string> ? "yes" : "no", "yes") && ok;
    ok = tut::check("largest accepts Point", largest_accepts<Point> ? "yes" : "no", "no") && ok;
    if (!ok)
        tut::hint("template <typename T>  requires std::totally_ordered<T>  const T& largest(...)");

    return tut::lesson_end(2, lastLesson);
}

} // namespace l02
