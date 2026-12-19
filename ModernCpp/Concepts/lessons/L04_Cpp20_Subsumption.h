// =============================================================================
// LESSON 4 [C++20]  overloading on concepts: subsumption
// =============================================================================
// With concepts you can overload a function for general and special cases,
// and the compiler picks the MOST CONSTRAINED overload that matches:
//
//   template <std::integral T>        std::string kind(T);  // any integer
//   template <std::signed_integral T> std::string kind(T);  // signed ones
//   kind(5)    -> the signed_integral version
//   kind(5u)   -> the integral version
//
// "More constrained" is decided by SUBSUMPTION: std::signed_integral<T> is
// defined as std::integral<T> && std::is_signed_v<T>, so whenever it holds,
// std::integral<T> holds too - it subsumes it. An unconstrained template is
// less constrained than any constrained one.
//
// The catch: the compiler compares constraints by their concepts, not by
// what they mean. Two separately written expressions such as
// std::is_integral_v<T> are DIFFERENT atoms to it, even if the text is the
// same - so overloads built from raw type traits don't subsume each other,
// and the call is ambiguous. Name the conditions as concepts.
//
// YOUR TASKS
//   4.1  fix the compile error
//   4.2  complete the code
//
// Explanations and solutions: docs/Lesson04_Subsumption.md
// =============================================================================
#pragma once

#include <concepts>
#include <ranges>
#include <string>
#include <type_traits>
#include <vector>

#include "../Tutorial.h"

namespace l04 {

// -----------------------------------------------------------------------------
// EXERCISE 4.1  [fix the compile error]
// -----------------------------------------------------------------------------
// The second overload is meant to be a special case of the first. Written
// with type traits, the compiler can't see that, and kind(5) is ambiguous.
// Rewrite both constraints with the standard concepts std::integral and
// std::signed_integral.
template <typename T>
    requires std::is_integral_v<T>
std::string kind(T)
{
    return "integer";
}

template <typename T>
    requires std::is_integral_v<T> && std::is_signed_v<T>
std::string kind(T)
{
    return "signed integer";
}

// -----------------------------------------------------------------------------
// EXERCISE 4.2  [complete the code]
// -----------------------------------------------------------------------------
// describe() handles anything ("a value"). Add a more constrained overload for
// ranges whose size is known (std::ranges::sized_range) that returns
// "a range of N". The compiler will prefer it for vectors and strings.
template <typename T>
std::string describe(const T&)
{
    return "a value";
}

// TODO: an overload for std::ranges::sized_range

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(4, 20, "overloading on concepts: subsumption");

    tut::exercise("4.1", "fix the compile error");
    tut::fixed("kind(5) = " + kind(5) + ", kind(5u) = " + kind(5u));

    tut::exercise("4.2", "complete the code");
    bool ok = tut::check("describe(42)", describe(42), "a value");
    ok = tut::check("describe(std::vector<int>{1, 2, 3})", describe(std::vector<int>{1, 2, 3}), "a range of 3") && ok;
    ok = tut::check("describe(std::string(\"hi\"))", describe(std::string("hi")), "a range of 2") && ok;
    if (!ok)
        tut::hint("template <std::ranges::sized_range R> std::string describe(const R& r) { ... std::ranges::size(r) ... }");

    return tut::lesson_end(4, lastLesson);
}

} // namespace l04
