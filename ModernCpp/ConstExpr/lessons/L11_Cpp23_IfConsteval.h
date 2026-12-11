// =============================================================================
// LESSON 11 [C++23]  if consteval
// =============================================================================
//     if consteval { A } else { B }
//         A runs when the compiler evaluates the function (compile time)
//         B runs when the program does (runtime)
//
// It replaces `if (std::is_constant_evaluated())` from lesson 9, and fixes a
// real problem with it: inside `if consteval { ... }` you may call consteval
// functions with the function's own parameters. With is_constant_evaluated()
// the compiler still treats that branch as code that might run at runtime.
//
// The braces are required. `if !consteval { ... }` also exists.
//
// YOUR TASKS
//   11.1  fix the compile error
//   11.2  complete the code
//
// Explanations and solutions: docs/Lesson11_IfConsteval.md
// =============================================================================
#pragma once

#include <type_traits>

#include "../Tutorial.h"

#if defined(__cpp_if_consteval) && __cpp_if_consteval >= 202106L
#define L11_AVAILABLE 1
#else
#define L11_AVAILABLE 0
#endif

namespace l11 {

#if L11_AVAILABLE

// Checks for overflow - at compile time only.
consteval int checked_square(int x) { return (x > 46340 || x < -46340) ? throw "square overflows int" : x * x; }

// -----------------------------------------------------------------------------
// EXERCISE 11.1  [fix the compile error]
// -----------------------------------------------------------------------------
// square() should use the checked version at compile time and the plain
// multiplication at runtime. It doesn't compile. Fix the `if`.
constexpr int square(int x)
{
    if (std::is_constant_evaluated()) {
        return checked_square(x);
    }
    return x * x;
}

static_assert(square(12) == 144);

// -----------------------------------------------------------------------------
// EXERCISE 11.2  [complete the code]
// -----------------------------------------------------------------------------
// Return "compile time" or "runtime", this time with if consteval.
constexpr const char* where()
{
    return "?";   // TODO
}

constexpr const char* kAtCompileTime = where();

#endif

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
#if L11_AVAILABLE
    tut::lesson_start(11, 23, "if consteval");

    tut::exercise("11.1", "fix the compile error");
    int seven = 7;
    tut::fixed("square(12) checked at compile time; square(7) at runtime = " + tut::str(square(seven)));

    tut::exercise("11.2", "complete the code");
    bool ok = tut::check("constexpr auto w = where()", kAtCompileTime, "compile time");
    const char* atRuntime = where();
    ok = tut::check("const char* w = where()", atRuntime, "runtime") && ok;
    if (!ok)
        tut::hint("if consteval { return ...; } else { return ...; }");

    return tut::lesson_end(11, lastLesson);
#else
    (void)lastLesson;
    return tut::unavailable(11, 23, "if consteval", "the compiler doesn't support if consteval");
#endif
}

} // namespace l11
