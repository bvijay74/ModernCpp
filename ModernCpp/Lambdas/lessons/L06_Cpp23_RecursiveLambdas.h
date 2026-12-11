// =============================================================================
// LESSON 6 [C++23]  recursive lambdas with deducing this
// =============================================================================
// A lambda can't call itself by name: the variable it is stored in isn't
// declared yet while the lambda is being written.
//   auto fib = [](int n) { ... fib(n - 1) ... };   // error
// Old workarounds: std::function (slow), or passing the lambda to itself.
//
// C++23 "deducing this": the first parameter can be the lambda object itself.
//   auto fib = [](this auto self, int n) -> int {
//       return n < 2 ? n : self(n - 1) + self(n - 2);
//   };
// `self` is the lambda; calling self(...) is the recursion.
//
// Also C++23: `static` lambdas, [](int x) static { ... }, for lambdas without
// captures - no hidden this pointer at all.
//
// YOUR TASKS
//   6.1  fix the compile error
//   6.2  complete the code
//
// Explanations and solutions: docs/Lesson06_RecursiveLambdas.md
// =============================================================================
#pragma once

#include "../Tutorial.h"

// Clang 18 supports deducing this but doesn't define the feature-test macro.
#if (defined(__cpp_explicit_this_parameter) && __cpp_explicit_this_parameter >= 202110L) || \
    (defined(__clang__) && __clang_major__ >= 18 && TUTORIAL_CPLUSPLUS > 202002L)
#define L06_AVAILABLE 1
#else
#define L06_AVAILABLE 0
#endif

namespace l06 {

#if L06_AVAILABLE

// -----------------------------------------------------------------------------
// EXERCISE 6.1  [fix the compile error]
// -----------------------------------------------------------------------------
// fib(n): the Fibonacci numbers 0, 1, 1, 2, 3, 5, 8 ... The lambda calls
// itself by name, which isn't allowed. Give it an explicit object parameter
// and call that instead (two places in the body).
inline int exercise_6_1()
{
    auto fib = [](int n) -> int { return n < 2 ? n : fib(n - 1) + fib(n - 2); };
    return fib(10);
}

// -----------------------------------------------------------------------------
// EXERCISE 6.2  [complete the code]
// -----------------------------------------------------------------------------
// digit_sum(n) adds up the decimal digits of n (1234 -> 10), recursively:
// the last digit plus the digit sum of the rest.
const auto digit_sum = [](this auto self, int n) -> int {
    (void)self;
    return n;   // TODO
};

#endif

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
#if L06_AVAILABLE
    tut::lesson_start(6, 23, "recursive lambdas with deducing this");

    tut::exercise("6.1", "fix the compile error");
    tut::fixed("fib(10) = " + tut::str(exercise_6_1()));

    tut::exercise("6.2", "complete the code");
    bool ok = tut::check("digit_sum(1234)", digit_sum(1234), 10);
    ok = tut::check("digit_sum(7)", digit_sum(7), 7) && ok;
    if (!ok)
        tut::hint("return n < 10 ? n : n % 10 + self(n / 10);");

    return tut::lesson_end(6, lastLesson);
#else
    (void)lastLesson;
    return tut::unavailable(6, 23, "recursive lambdas with deducing this",
                            "the compiler doesn't support deducing this");
#endif
}

} // namespace l06
