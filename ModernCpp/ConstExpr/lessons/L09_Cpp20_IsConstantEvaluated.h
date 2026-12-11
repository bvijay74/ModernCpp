// =============================================================================
// LESSON 9 [C++20]  std::is_constant_evaluated(): one function, two paths
// =============================================================================
// std::is_constant_evaluated()   (in <type_traits>)
//   true   while the compiler is running the function (compile time)
//   false  while the program is running it (runtime)
//
// Use it when the best runtime code can't run at compile time (a CPU
// instruction, logging, a cache) but the function must still work in
// constant expressions.
//
// Whether a call is "constant evaluated" depends on WHERE it is used, not on
// its arguments:
//     constexpr int a = f();   // compile time
//     static_assert(f() == 1); // compile time
//     int b = f();             // runtime (even with constant arguments)
//
// PITFALL: never write  if constexpr (std::is_constant_evaluated())
// An `if constexpr` condition is ALWAYS evaluated at compile time, so it is
// always true. Use a plain `if` (or `if consteval` in C++23, lesson 11).
//
// YOUR TASKS
//   9.1, 9.2  complete the code
//
// Explanations and solutions: docs/Lesson09_IsConstantEvaluated.md
// =============================================================================
#pragma once

#include <type_traits>

#include "../Tutorial.h"

namespace l09 {

// -----------------------------------------------------------------------------
// EXERCISE 9.1  [complete the code]
// -----------------------------------------------------------------------------
// Return "compile time" when the compiler runs this function and "runtime"
// when the program does.
constexpr const char* where()
{
    return "?";   // TODO
}

constexpr const char* kAtCompileTime = where();

// -----------------------------------------------------------------------------
// EXERCISE 9.2  [complete the code]
// -----------------------------------------------------------------------------
// add() must work in constant expressions. At runtime it should also count
// its calls in runtime_calls (a global variable can't be changed at compile
// time - so only do it on the runtime path).
inline int runtime_calls = 0;

constexpr int add(int a, int b)
{
    // TODO: count the call, but only at runtime
    return a + b;
}

static_assert(add(2, 3) == 5);   // must still compile

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(9, 20, "std::is_constant_evaluated()");

    tut::exercise("9.1", "complete the code");
    bool ok = tut::check("constexpr auto w = where()", kAtCompileTime, "compile time");
    const char* atRuntime = where();   // a plain variable: runtime
    ok = tut::check("const char* w = where()", atRuntime, "runtime") && ok;
    if (!ok)
        tut::hint("return std::is_constant_evaluated() ? ... : ...;");

    tut::exercise("9.2", "complete the code");
    runtime_calls = 0;
    int a = 1;   // plain variables: these calls happen at runtime
    int total = add(a, 2) + add(a, 3);
    ok = tut::check("add(...) + add(...)", total, 7);
    ok = tut::check("runtime_calls after 2 runtime calls", runtime_calls, 2) && ok;
    if (!ok)
        tut::hint("if (!std::is_constant_evaluated()) ++runtime_calls;");

    return tut::lesson_end(9, lastLesson);
}

} // namespace l09
