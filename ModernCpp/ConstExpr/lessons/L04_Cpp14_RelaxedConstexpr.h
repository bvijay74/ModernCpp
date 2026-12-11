// =============================================================================
// LESSON 4 [C++14]  relaxed constexpr functions
// =============================================================================
// C++14 lets constexpr functions look like ordinary code:
//   * local variables (they must be initialised)
//   * loops: for, while, do-while
//   * if and switch, and several return statements
//   * changing objects that were created during the evaluation - so a
//     constexpr member function may now modify its object (it is no longer
//     implicitly const)
//
// Still not allowed in C++14: static locals, try blocks, goto, new/delete,
// virtual calls.
//
// YOUR TASKS
//   4.1      fix the compile error
//   4.2, 4.3 complete the code - with loops this time, no recursion needed
//
// Explanations and solutions: docs/Lesson04_RelaxedConstexpr.md
// =============================================================================
#pragma once

#include "../Tutorial.h"

namespace l04 {

// -----------------------------------------------------------------------------
// EXERCISE 4.1  [fix the compile error]
// -----------------------------------------------------------------------------
// count_even() builds a Counter and calls add() on it - at compile time.
// The static_assert fails. Fix the Counter class.
class Counter {
public:
    constexpr Counter() : count_(0) {}
    void add() { ++count_; }
    constexpr int count() const { return count_; }

private:
    int count_;
};

constexpr int count_even(int limit)
{
    Counter c;
    for (int i = 1; i <= limit; ++i)
        if (i % 2 == 0)
            c.add();
    return c.count();
}

static_assert(count_even(10) == 5, "2, 4, 6, 8, 10");

// -----------------------------------------------------------------------------
// EXERCISE 4.2  [complete the code]
// -----------------------------------------------------------------------------
// Return 1 + 2 + ... + n, using a for loop and a local variable.
constexpr int sum_to(int n)
{
    return n;   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 4.3  [complete the code]
// -----------------------------------------------------------------------------
// Return how many decimal digits n has (12345 -> 5, 7 -> 1, 0 -> 1).
// Use a while loop that divides n by 10.
constexpr int count_digits(int n)
{
    return n;   // TODO
}

constexpr int kSum100 = sum_to(100);       // computed by the compiler
constexpr int kDigits = count_digits(12345);

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(4, 14, "relaxed constexpr functions");

    tut::exercise("4.1", "fix the compile error");
    tut::fixed("count_even(10) == 5 was checked by the compiler");

    tut::exercise("4.2", "complete the code");
    bool ok = tut::check("sum_to(100)", kSum100, 5050);
    ok = tut::check("sum_to(3)", sum_to(3), 6) && ok;
    ok = tut::check("sum_to(0)", sum_to(0), 0) && ok;
    if (!ok)
        tut::hint("int total = 0; for (...) total += i; return total;");

    tut::exercise("4.3", "complete the code");
    ok = tut::check("count_digits(12345)", kDigits, 5);
    ok = tut::check("count_digits(7)", count_digits(7), 1) && ok;
    ok = tut::check("count_digits(0)", count_digits(0), 1) && ok;
    if (!ok)
        tut::hint("start with 1 digit; while n >= 10, divide n by 10 and count one more");

    return tut::lesson_end(4, lastLesson);
}

} // namespace l04
