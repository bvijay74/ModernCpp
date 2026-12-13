// =============================================================================
// LESSON 5 [C++17]  class template argument deduction (CTAD)
// =============================================================================
// Before C++17, a class template needed its arguments spelled out - or a
// make_ function (std::make_pair) that deduced them. C++17 deduces them from
// the constructor arguments, like for function templates:
//
//   std::pair p{1, 2.5};            // std::pair<int, double>
//   std::vector v{1, 2, 3};         // std::vector<int>
//   std::lock_guard lock(mutex);    // std::lock_guard<std::mutex>
//
// The compiler looks at the constructors. Each template parameter must be
// deduced consistently: if two arguments disagree, deduction fails.
//
// DEDUCTION GUIDES
// When the constructor's parameters don't mention T directly (for example a
// constructor taking two iterators), CTAD can't deduce T. A deduction guide
// tells it how:
//
//   template <class It>
//   Bag(It first, It last) -> Bag<typename std::iterator_traits<It>::value_type>;
//
// YOUR TASKS
//   5.1, 5.2  fix the compile errors (the lesson builds only after both)
//
// Explanations and solutions: docs/Lesson05_CTAD.md
// =============================================================================
#pragma once

#include <cstddef>
#include <iterator>
#include <vector>

#include "../Tutorial.h"

namespace l05 {

template <typename T>
struct Interval {
    Interval(T low, T high) : lo(low), hi(high) {}
    T width() const { return hi - lo; }
    T lo;
    T hi;
};

// -----------------------------------------------------------------------------
// EXERCISE 5.1  [fix the compile error]
// -----------------------------------------------------------------------------
// A temperature interval from 18 to 21.5 degrees. Both constructor arguments
// must deduce the same T. Fix the arguments (not the class).
inline double exercise_5_1()
{
    Interval comfort{18, 21.5};
    return comfort.width();
}

// -----------------------------------------------------------------------------
// EXERCISE 5.2  [fix the compile error]
// -----------------------------------------------------------------------------
// A Bag can be built from any range of iterators. Its constructor never
// mentions T, so `Bag bag(v.begin(), v.end())` can't deduce T.
// Add a deduction guide below the class.
template <typename T>
class Bag {
public:
    template <typename It>
    Bag(It first, It last) : items_(first, last) {}

    std::size_t size() const { return items_.size(); }

private:
    std::vector<T> items_;
};

// (the deduction guide goes here)

inline int exercise_5_2()
{
    std::vector<int> scores = {15, 30, 40};
    Bag bag(scores.begin(), scores.end());
    return static_cast<int>(bag.size());
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(5, 17, "class template argument deduction (CTAD)");

    tut::exercise("5.1", "fix the compile error");
    tut::fixed("Interval<double> was deduced, width = " + tut::str(exercise_5_1()));

    tut::exercise("5.2", "fix the compile error");
    tut::fixed("Bag<int> was deduced from two iterators, size = " + tut::str(exercise_5_2()));

    return tut::lesson_end(5, lastLesson);
}

} // namespace l05
