// =============================================================================
// LESSON 12 [C++23]  static constexpr locals and constexpr std::unique_ptr
// =============================================================================
// C++23 removes more restrictions:
//   * a constexpr function may declare a `static constexpr` local variable,
//     so a lookup table can live inside the function that uses it
//     (before C++23 it had to be outside, at namespace scope)
//   * std::unique_ptr is constexpr: allocate, use and free an object inside
//     a constant evaluation
// Also new: a constexpr function may contain code that can never run at
// compile time (a `static int`, a goto) as long as the compiler never
// reaches it during constant evaluation.
//
// YOUR TASKS
//   12.1, 12.2  complete the code
//
// Explanations and solutions: docs/Lesson12_RelaxedRules.md
// =============================================================================
#pragma once

#include <memory>

#include "../Tutorial.h"

#if defined(__cpp_constexpr) && __cpp_constexpr >= 202211L && defined(__cpp_lib_constexpr_memory) && \
    __cpp_lib_constexpr_memory >= 202202L
#define L12_AVAILABLE 1
#else
#define L12_AVAILABLE 0
#endif

namespace l12 {

#if L12_AVAILABLE

// -----------------------------------------------------------------------------
// EXERCISE 12.1  [complete the code]
// -----------------------------------------------------------------------------
// Return the number of days in month m (1 = January ... 12 = December) of a
// non-leap year. Put the 12 values in a `static constexpr int` array INSIDE
// this function and return the right element.
constexpr int days_in_month(int m)
{
    return m * 0;   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 12.2  [complete the code]
// -----------------------------------------------------------------------------
// box holds the value 41 in a std::unique_ptr. Add 1 to the boxed value and
// return it. The unique_ptr frees the memory itself - all at compile time.
constexpr int boxed_answer()
{
    auto box = std::make_unique<int>(41);
    // TODO: add 1 to the value inside box
    return *box;
}

constexpr int kFebruary = days_in_month(2);
constexpr int kAnswer = boxed_answer();

#endif

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
#if L12_AVAILABLE
    tut::lesson_start(12, 23, "static constexpr locals, constexpr std::unique_ptr");

    tut::exercise("12.1", "complete the code");
    bool ok = tut::check("days_in_month(2)", kFebruary, 28);
    ok = tut::check("days_in_month(1)", days_in_month(1), 31) && ok;
    ok = tut::check("days_in_month(4)", days_in_month(4), 30) && ok;
    ok = tut::check("days_in_month(12)", days_in_month(12), 31) && ok;
    if (!ok)
        tut::hint("static constexpr int kDays[] = {31, 28, 31, ...}; return kDays[m - 1];");

    tut::exercise("12.2", "complete the code");
    if (!tut::check("boxed_answer()", kAnswer, 42))
        tut::hint("*box += 1;");

    return tut::lesson_end(12, lastLesson);
#else
    (void)lastLesson;
    return tut::unavailable(12, 23, "static constexpr locals, constexpr std::unique_ptr",
                            "needs static constexpr locals (P2647) and constexpr std::unique_ptr (P2273)");
#endif
}

} // namespace l12
