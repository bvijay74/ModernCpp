// =============================================================================
// LESSON 2 [C++11]  lambdas are objects: types, std::function, mutable
// =============================================================================
// The compiler turns every lambda into a small class (a "closure type") with
// an operator(). Captured variables become its data members.
//
//   * Every lambda has its OWN unique type, even two identical ones. That is
//     why you store them with `auto`.
//   * std::function<R(Args...)> (in <functional>) can hold ANY callable with
//     that signature - lambdas, functions, function objects. Use it to store
//     different lambdas in one variable or container. It costs a little: a
//     possible heap allocation and an indirect call.
//   * operator() is const by default: a lambda can't change its copied
//     captures. `mutable` lifts that - the lambda keeps state between calls.
//   * DANGER: a lambda that captures by reference must not outlive the
//     variables it refers to (e.g. when returned from a function).
//
// YOUR TASKS
//   2.1       fix the compile error
//   2.2, 2.3  complete the code
//
// Explanations and solutions: docs/Lesson02_LambdaObjects.md
// =============================================================================
#pragma once

#include <functional>
#include <string>

#include "../Tutorial.h"

namespace l02 {

// -----------------------------------------------------------------------------
// EXERCISE 2.1  [fix the compile error]
// -----------------------------------------------------------------------------
// op should first add, then multiply. Two lambdas, two different types.
// Fix the declaration of op (keep both lambdas).
int exercise_2_1()
{
    auto op = [](int a, int b) { return a + b; };
    int sum = op(3, 4);
    op = [](int a, int b) { return a * b; };
    return sum + op(3, 4);
}

// -----------------------------------------------------------------------------
// EXERCISE 2.2  [complete the code]
// -----------------------------------------------------------------------------
// make_counter() returns a lambda that returns 1, 2, 3, ... on each call.
// It must keep its own count (a copy, not a reference to a local variable).
inline std::function<int()> make_counter()
{
    return [] { return 0; };   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 2.3  [complete the code]
// -----------------------------------------------------------------------------
// Initialise grade with an immediately invoked lambda: 90 and above "A",
// 75 and above "B", otherwise "C". This keeps grade const.
inline std::string grade_for(int score)
{
    const std::string grade = "?";   // TODO
    (void)score;
    return grade;
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(2, 11, "lambdas are objects: types, std::function, mutable");

    tut::exercise("2.1", "fix the compile error");
    tut::fixed("3 + 4 and then 3 * 4 with one variable: " + tut::str(exercise_2_1()));

    tut::exercise("2.2", "complete the code");
    std::function<int()> next = make_counter();
    int first = next();
    int second = next();
    int third = next();
    bool ok = tut::check("first call", first, 1);
    ok = tut::check("third call", third, 3) && ok;
    (void)second;
    std::function<int()> other = make_counter();
    ok = tut::check("a new counter starts again", other(), 1) && ok;
    if (!ok)
        tut::hint("int n = 0; return [n]() mutable { return ++n; };");

    tut::exercise("2.3", "complete the code");
    ok = tut::check("grade_for(95)", grade_for(95), "A");
    ok = tut::check("grade_for(80)", grade_for(80), "B") && ok;
    ok = tut::check("grade_for(40)", grade_for(40), "C") && ok;
    if (!ok)
        tut::hint("const std::string grade = [score] { if (score >= 90) return \"A\"; ... }();");

    return tut::lesson_end(2, lastLesson);
}

} // namespace l02
