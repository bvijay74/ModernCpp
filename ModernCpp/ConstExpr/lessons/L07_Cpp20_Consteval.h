// =============================================================================
// LESSON 7 [C++20]  consteval: functions that MUST run at compile time
// =============================================================================
// constexpr function   MAY run at compile time; it also runs at runtime
// consteval function   MUST run at compile time. Every call has to be a
//                      constant expression, or the program doesn't compile.
//
// The result of a consteval call can still be used at runtime:
//     int r = cube(3);   // OK: cube(3) itself is computed by the compiler
//
// Typical use: checking values at compile time. If a consteval function hits
// a `throw` while the compiler runs it, the BUILD fails - so bad input can
// never reach the running program.
//
// YOUR TASKS
//   7.1, 7.2  fix the compile errors (the lesson builds only after both)
//   7.3       complete the code
//
// Explanations and solutions: docs/Lesson07_Consteval.md
// =============================================================================
#pragma once

#include <type_traits>

#include "../Tutorial.h"

namespace l07 {

consteval int cube(int x) { return x * x * x; }

// -----------------------------------------------------------------------------
// EXERCISE 7.1  [fix the compile error]
// -----------------------------------------------------------------------------
// cube() is consteval, so its argument must be known at compile time.
// Fix the declaration of side - keep its value 3.
int side = 3;
int volume = cube(side);

// -----------------------------------------------------------------------------
// EXERCISE 7.2  [fix the compile error]
// -----------------------------------------------------------------------------
// cube_plus_one() is only ever used at compile time, yet it fails to compile.
// Fix the declaration of cube_plus_one (one keyword).
constexpr int cube_plus_one(int x) { return cube(x) + 1; }

static_assert(cube_plus_one(2) == 9);

// -----------------------------------------------------------------------------
// EXERCISE 7.3  [complete the code]
// -----------------------------------------------------------------------------
// A percentage must be 0..100. Make checked_percent() reject anything else:
// if p is out of range, `throw` (for example a string). Because the function
// is consteval, an invalid value then becomes a compile error.
consteval int checked_percent(int p)
{
    return p;   // TODO
}

// Can checked_percent(P) be computed at compile time? (true or false)
// Some compilers (GCC 11/12, MSVC) report a bad value as a hard error even
// here, so the automatic test only runs on compilers known to handle it.
#if defined(__clang__) || (defined(__GNUC__) && __GNUC__ >= 13)
#define L07_CAN_TEST_REJECTION 1
template <int P>
concept accepted = requires { typename std::integral_constant<int, checked_percent(P)>; };
#else
#define L07_CAN_TEST_REJECTION 0
#endif

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(7, 20, "consteval");

    tut::exercise("7.1", "fix the compile error");
    tut::fixed("cube(side) was computed by the compiler: volume = " + tut::str(volume));

    tut::exercise("7.2", "fix the compile error");
    tut::fixed("cube_plus_one(2) == 9 was checked by the compiler");

    tut::exercise("7.3", "complete the code");
    bool ok = tut::check("checked_percent(50)", checked_percent(50), 50);
    ok = tut::check("checked_percent(0)", checked_percent(0), 0) && ok;
    ok = tut::check("checked_percent(100)", checked_percent(100), 100) && ok;
#if L07_CAN_TEST_REJECTION
    if (accepted<150>)
        ok = tut::check("checked_percent(150) rejected?", "no", "yes") && ok;
    else
        tut::pass("checked_percent(150) rejected?", "yes");
    if (accepted<-1>)
        ok = tut::check("checked_percent(-1) rejected?", "no", "yes") && ok;
    else
        tut::pass("checked_percent(-1) rejected?", "yes");
#else
    tut::note(std::string(tut::YELLOW) + "This compiler can't test the rejection automatically. Check it yourself: add" +
              tut::RESET);
    tut::note(std::string(tut::YELLOW) + "  constexpr int bad = checked_percent(150);  - it must NOT build - then remove it." +
              tut::RESET);
#endif
    if (!ok)
        tut::hint("if (p < 0 || p > 100) throw \"percent out of range\"; return p;");
    else
        tut::note("Try it: add  constexpr int bad = checked_percent(150);  and build.");

    return tut::lesson_end(7, lastLesson);
}

} // namespace l07
