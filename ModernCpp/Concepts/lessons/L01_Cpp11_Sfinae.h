// =============================================================================
// LESSON 1 [C++11]  before concepts: SFINAE and std::enable_if
// =============================================================================
// A template should often accept only SOME types: "integers only", "anything
// with a size()". Before C++20 the tool was SFINAE - "Substitution Failure Is
// Not An Error":
//
//   When the compiler tries a function template for a call, it substitutes
//   the deduced types into the declaration. If that produces an invalid type
//   or expression IN THE DECLARATION, the template is quietly dropped from the
//   candidates - no error. (An error inside the BODY is still a hard error.)
//
// std::enable_if<condition, T>::type (in <type_traits>) exists only when the
// condition is true - so it switches a template on or off:
//
//   template <typename T,
//             typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
//   std::string describe(T);         // only for integer types
//
// The same trick detects whether an expression compiles (has_size<T> below).
// It works - but the code is hard to read, and the error messages list every
// candidate that was dropped. Lessons 2-4 show how C++20 concepts replace it.
//
// YOUR TASKS
//   1.1  fix the compile error
//   1.2  complete the code
//
// Explanations and solutions: docs/Lesson01_Sfinae.md
// =============================================================================
#pragma once

#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "../Tutorial.h"

namespace l01 {

// -----------------------------------------------------------------------------
// EXERCISE 1.1  [fix the compile error]
// -----------------------------------------------------------------------------
// describe() has one overload for integers and one for floating-point types,
// each switched on by enable_if in a DEFAULT template argument. Both templates
// then look identical to the compiler (default arguments aren't part of the
// signature): a redefinition. Move each condition into the template
// parameter's TYPE:  typename std::enable_if<condition, int>::type = 0
template <typename T, typename = typename std::enable_if<std::is_integral<T>::value>::type>
std::string describe(T)
{
    return "integer";
}

template <typename T, typename = typename std::enable_if<std::is_floating_point<T>::value>::type>
std::string describe(T)
{
    return "floating point";
}

// -----------------------------------------------------------------------------
// EXERCISE 1.2  [complete the code]
// -----------------------------------------------------------------------------
// has_size<T>::value should be true when t.size() compiles for a const T.
// The detection uses two overloads of has_size_test: the one taking `...` is
// always viable and says false. Add the other one - viable only when
// std::declval<const T&>().size() compiles - returning std::true_type.
// The (int) overload is preferred whenever it is viable.
template <typename T>
std::false_type has_size_test(...);

// TODO: template <typename T> auto has_size_test(int) -> decltype(...);

template <typename T>
struct has_size : decltype(has_size_test<T>(0)) {};

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(1, 11, "before concepts: SFINAE and std::enable_if");

    tut::exercise("1.1", "fix the compile error");
    tut::fixed("describe(42) = " + describe(42) + ", describe(2.5) = " + describe(2.5));

    tut::exercise("1.2", "complete the code");
    bool ok = tut::check("has_size<std::string>", has_size<std::string>::value ? "true" : "false", "true");
    ok = tut::check("has_size<std::vector<int>>", has_size<std::vector<int>>::value ? "true" : "false", "true") && ok;
    ok = tut::check("has_size<int>", has_size<int>::value ? "true" : "false", "false") && ok;
    if (!ok)
        tut::hint("template <typename T> auto has_size_test(int) -> decltype(std::declval<const T&>().size(), std::true_type{});");

    return tut::lesson_end(1, lastLesson);
}

} // namespace l01
