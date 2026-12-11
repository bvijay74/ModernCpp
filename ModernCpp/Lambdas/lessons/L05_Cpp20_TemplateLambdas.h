// =============================================================================
// LESSON 5 [C++20]  template lambdas and stateless lambdas as types
// =============================================================================
// TEMPLATE LAMBDAS
// A generic lambda's `auto` parameter has no name for its type. C++20 lets
// you write a template parameter list:
//   auto sum = []<typename T>(const std::vector<T>& v) { T total{}; ... };
// Now the lambda only accepts vectors, and the body can use T.
//
// STATELESS LAMBDAS AS TYPES
// Since C++20 a lambda WITHOUT captures can be default-constructed and
// assigned, and a lambda may appear in decltype. So its type can be a
// template argument:
//   auto by_length = [](const std::string& a, const std::string& b) { ... };
//   std::set<std::string, decltype(by_length)> words;   // no object needed
//
// Also C++20: [=, this] instead of the deprecated implicit this in [=];
// lambdas in constant expressions and unevaluated contexts.
//
// YOUR TASKS
//   5.1  fix the compile error
//   5.2  complete the code
//
// Explanations and solutions: docs/Lesson05_TemplateLambdas.md
// =============================================================================
#pragma once

#include <set>
#include <string>
#include <vector>

#include "../Tutorial.h"

namespace l05 {

// -----------------------------------------------------------------------------
// EXERCISE 5.1  [fix the compile error]
// -----------------------------------------------------------------------------
// total() adds up a vector of any element type. The body needs the element
// type T, but `auto` gives it no name. Turn the lambda into a template lambda
// that takes const std::vector<T>&.
inline double exercise_5_1()
{
    auto total = [](const auto& values) {
        T sum{};
        for (const T& v : values)
            sum += v;
        return sum;
    };
    return total(std::vector<int>{1, 2, 3}) + total(std::vector<double>{0.5, 0.25});
}

// -----------------------------------------------------------------------------
// EXERCISE 5.2  [complete the code]
// -----------------------------------------------------------------------------
// words should be ordered by length (shortest first), not alphabetically.
// Use the lambda's type as the set's comparison type.
inline std::vector<std::string> sorted_by_length()
{
    auto by_length = [](const std::string& a, const std::string& b) { return a.size() < b.size(); };
    (void)by_length;

    std::set<std::string> words;   // TODO
    words.insert("banana");
    words.insert("fig");
    words.insert("cherry!");
    return std::vector<std::string>(words.begin(), words.end());
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(5, 20, "template lambdas and stateless lambdas as types");

    tut::exercise("5.1", "fix the compile error");
    tut::fixed("total() of an int and a double vector: " + tut::str(exercise_5_1()));

    tut::exercise("5.2", "complete the code");
    std::vector<std::string> words = sorted_by_length();
    bool ok = tut::check("first word", words.front(), "fig");
    ok = tut::check("last word", words.back(), "cherry!") && ok;
    if (!ok)
        tut::hint("std::set<std::string, decltype(by_length)> words;");

    return tut::lesson_end(5, lastLesson);
}

} // namespace l05
