// =============================================================================
// LESSON 4 [C++20]  std::span: a view of contiguous elements
// =============================================================================
// std::span<T> (in <span>) is to arrays what string_view is to strings: a
// non-owning view of elements stored next to each other - a pointer and a
// count. One function taking a span accepts a std::vector, a std::array, a
// C array or part of any of them:
//
//   double average(std::span<const double> values);
//   average(vec);  average(arr);  average(c_array);
//
//   s.size()        number of elements
//   s[i]            element i (no bounds check)
//   s.first(n)      a span of the first n elements
//   s.last(n)       a span of the last n elements
//   s.subspan(i, n) n elements starting at i
//
// std::span<T> lets the function CHANGE the elements; std::span<const T>
// only reads them - and only that one accepts a const container. Like any
// view, a span must not outlive the data it points to.
//
// YOUR TASKS
//   4.1  fix the compile error
//   4.2  complete the code
//
// Explanations and solutions: docs/Lesson04_Span.md
// =============================================================================
#pragma once

#include <array>
#include <span>
#include <vector>

#include "../Tutorial.h"

namespace l04 {

// -----------------------------------------------------------------------------
// EXERCISE 4.1  [fix the compile error]
// -----------------------------------------------------------------------------
// average() only reads the values, and is called with a const vector.
// Fix the parameter type.
inline double average(std::span<double> values)
{
    double sum = 0.0;
    for (double v : values)
        sum += v;
    return values.empty() ? 0.0 : sum / values.size();
}

inline double exercise_4_1()
{
    const std::vector<double> lap_times = {61.5, 60.25, 59.75};
    return average(lap_times);
}

// -----------------------------------------------------------------------------
// EXERCISE 4.2  [complete the code]
// -----------------------------------------------------------------------------
// Return the sum of the last three elements (the whole span if it is
// shorter). Use the span's last() or subspan().
inline int sum_of_last_three(std::span<const int> values)
{
    (void)values;
    return 0;   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(4, 20, "std::span: a view of contiguous elements");

    tut::exercise("4.1", "fix the compile error");
    tut::fixed("average lap time: " + tut::str(exercise_4_1()));

    tut::exercise("4.2", "complete the code");
    std::vector<int> scores = {10, 20, 30, 40, 50};
    std::array<int, 2> short_list = {7, 8};
    bool ok = tut::check("sum_of_last_three(vector {10 .. 50})", sum_of_last_three(scores), 120);
    ok = tut::check("sum_of_last_three(array {7, 8})", sum_of_last_three(short_list), 15) && ok;
    if (!ok)
        tut::hint("auto tail = values.size() > 3 ? values.last(3) : values; then add up tail");

    return tut::lesson_end(4, lastLesson);
}

} // namespace l04
