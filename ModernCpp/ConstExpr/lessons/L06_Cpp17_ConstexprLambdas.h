// =============================================================================
// LESSON 6 [C++17]  constexpr lambdas, std::array and std::string_view
// =============================================================================
// C++17 makes lambdas constexpr automatically, whenever their body allows it.
// You can call them in constant expressions just like constexpr functions.
//
// A common pattern: an IMMEDIATELY INVOKED lambda that builds a table once,
// at compile time:
//     constexpr auto table = [] { std::array<int, 4> a{}; ...; return a; }();
//
// C++17 also made more of the library constexpr, among it std::array's
// operator[] for writing and the whole of std::string_view.
//
// YOUR TASKS
//   6.1       fix the compile error
//   6.2, 6.3  complete the code
//
// Explanations and solutions: docs/Lesson06_ConstexprLambdas.md
// =============================================================================
#pragma once

#include <array>
#include <cstddef>
#include <string_view>

#include "../Tutorial.h"

namespace l06 {

// -----------------------------------------------------------------------------
// EXERCISE 6.1  [fix the compile error]
// -----------------------------------------------------------------------------
// The lambda `triple` is used in a static_assert, but the build fails.
// Fix it without changing the static_assert.
inline int times_three(int x) { return 3 * x; }

constexpr auto triple = [](int x) { return times_three(x); };

static_assert(triple(5) == 15);

// -----------------------------------------------------------------------------
// EXERCISE 6.2  [complete the code]
// -----------------------------------------------------------------------------
// Fill the array with the squares 0, 1, 4, 9, 16 inside the lambda.
// The lambda runs once, at compile time.
constexpr std::array<int, 5> kSquares = [] {
    std::array<int, 5> a{};
    // TODO: a loop that stores i * i in a[i]
    return a;
}();

// -----------------------------------------------------------------------------
// EXERCISE 6.3  [complete the code]
// -----------------------------------------------------------------------------
// Count the vowels (a, e, i, o, u) in a string_view.
constexpr std::size_t count_vowels(std::string_view text)
{
    return text.size() * 0;   // TODO
}

constexpr std::size_t kVowels = count_vowels("education");

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(6, 17, "constexpr lambdas, std::array, std::string_view");

    tut::exercise("6.1", "fix the compile error");
    tut::fixed("triple(5) == 15 was checked by the compiler");

    tut::exercise("6.2", "complete the code");
    bool ok = true;
    for (int i = 0; i < 5; ++i)
        ok = tut::check("kSquares[" + tut::str(i) + "]", kSquares[i], i * i) && ok;
    if (!ok)
        tut::hint("for (std::size_t i = 0; i < a.size(); ++i) a[i] = ...;");

    tut::exercise("6.3", "complete the code");
    ok = tut::check("count_vowels(\"education\")", int(kVowels), 5);
    ok = tut::check("count_vowels(\"rhythm\")", int(count_vowels("rhythm")), 0) && ok;
    if (!ok)
        tut::hint("loop over the characters: for (char c : text) ...");

    return tut::lesson_end(6, lastLesson);
}

} // namespace l06
