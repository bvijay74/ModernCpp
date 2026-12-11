// =============================================================================
// LESSON 2 [C++11]  constexpr functions
// =============================================================================
// A constexpr FUNCTION can be run by the compiler: when its arguments are
// compile-time constants, its result is a compile-time constant too.
// The SAME function still works at runtime with runtime arguments.
//
// Everything a constexpr function calls must be constexpr as well.
//
// C++11 rules for the body: exactly ONE return statement - no local
// variables, no loops, no if/switch. So:
//     a branch  ->  the ?: operator
//     a loop    ->  recursion (the function calls itself)
// C++14 lifts these rules (lesson 3).
//
// YOUR TASKS
//   2.1, 2.2  fix the compile errors (the lesson builds only after both)
//   2.3, 2.4  complete the code with ONE return statement each
//
// Explanations and solutions: docs/Lesson02_ConstexprFunctions.md
// =============================================================================
#pragma once

#include "../Tutorial.h"

namespace l02 {

// -----------------------------------------------------------------------------
// EXERCISE 2.1  [fix the compile error]
// -----------------------------------------------------------------------------
// The static_assert calls square(). Fix the FUNCTION, not the static_assert.
int square(int x) { return x * x; }

static_assert(square(12) == 144, "12 squared is 144");

// -----------------------------------------------------------------------------
// EXERCISE 2.2  [fix the compile error]
// -----------------------------------------------------------------------------
// quadruple() is already constexpr, yet the build fails. Find out why.
int twice(int x) { return 2 * x; }

constexpr int quadruple(int x) { return twice(twice(x)); }

constexpr int sixteen = quadruple(4);

// -----------------------------------------------------------------------------
// EXERCISE 2.3  [complete the code]
// -----------------------------------------------------------------------------
// Return the absolute value of x (-5 -> 5, 7 -> 7) with one return statement.
// No `if` allowed in C++11: use the ?: operator.
constexpr int absolute(int x)
{
    return x;   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 2.4  [complete the code]
// -----------------------------------------------------------------------------
// Return n! = 1 * 2 * ... * n  (and 0! = 1) with one return statement.
// No loops allowed in C++11: let factorial() call itself.
constexpr int factorial(int n)
{
    return n;   // TODO
}

// The compiler runs your functions here - they must stay constexpr.
constexpr int absMinus5 = absolute(-5);
constexpr int fact5 = factorial(5);

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(2, 11, "constexpr functions");

    tut::exercise("2.1", "fix the compile error");
    tut::fixed("square(12) == 144 was checked by the compiler");
    volatile int seven = 7;   // volatile: a value the compiler can't see
    tut::note("The same function at runtime: square(7) = " + tut::str(square(seven)));

    tut::exercise("2.2", "fix the compile error");
    tut::fixed("quadruple(4) computed by the compiler: " + tut::str(sixteen));

    tut::exercise("2.3", "complete the code");
    bool ok = tut::check("absolute(-5)", absMinus5, 5);
    ok = tut::check("absolute(7)", absolute(7), 7) && ok;
    ok = tut::check("absolute(0)", absolute(0), 0) && ok;
    if (!ok)
        tut::hint("condition ? value_if_true : value_if_false");

    tut::exercise("2.4", "complete the code");
    ok = tut::check("factorial(5)", fact5, 120);
    ok = tut::check("factorial(1)", factorial(1), 1) && ok;
    ok = tut::check("factorial(0)", factorial(0), 1) && ok;
    if (!ok)
        tut::hint("0! is 1; otherwise n! = n * (n - 1)!");

    return tut::lesson_end(2, lastLesson);
}

} // namespace l02
