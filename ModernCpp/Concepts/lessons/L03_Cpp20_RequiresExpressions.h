// =============================================================================
// LESSON 3 [C++20]  requires expressions: writing your own concepts
// =============================================================================
// A requires-expression lists what a type must support. It is true when every
// requirement compiles - nothing in it is ever executed:
//
//   template <typename T>
//   concept Shape = requires(const T& s) {      // s: an imaginary object to talk about
//       s.area();                               // simple: this must compile
//       { s.perimeter() } -> std::convertible_to<double>;
//                                               // compound: compiles, AND the
//                                               // result satisfies the concept
//       typename T::value_type;                 // type: this type must exist
//       requires sizeof(T) <= 64;               // nested: this must be true
//   };
//
// After -> comes a CONCEPT, not a type: the compiler checks
// std::convertible_to<decltype((s.perimeter())), double>. Writing just
// `-> double` was the syntax of the experimental Concepts TS; C++20 rejects it.
//
// YOUR TASKS
//   3.1       fix the compile error
//   3.2, 3.3  complete the code
//
// Explanations and solutions: docs/Lesson03_RequiresExpressions.md
// =============================================================================
#pragma once

#include <concepts>
#include <string>
#include <vector>

#include "../Tutorial.h"

namespace l03 {

struct Circle {
    double radius;
    double area() const { return 3.14159 * radius * radius; }
    double perimeter() const { return 2 * 3.14159 * radius; }
};

struct Label {   // has an area() - but it returns text
    std::string text;
    std::string area() const { return "header"; }
};

// -----------------------------------------------------------------------------
// EXERCISE 3.1  [fix the compile error]
// -----------------------------------------------------------------------------
// HasPerimeter: s.perimeter() compiles and gives something convertible to
// double. After -> C++20 expects a concept. Fix the requirement.
template <typename T>
concept HasPerimeter = requires(const T& s) {
    { s.perimeter() } -> double;
};

// -----------------------------------------------------------------------------
// EXERCISE 3.2  [complete the code]
// -----------------------------------------------------------------------------
// HasArea: s.area() compiles and gives something convertible to double.
template <typename T>
concept HasArea = true;   // TODO

// -----------------------------------------------------------------------------
// EXERCISE 3.3  [complete the code]
// -----------------------------------------------------------------------------
// Container: the type has a nested type value_type, and c.size() and
// c.begin() compile for a const T& c.
template <typename T>
concept Container = true;   // TODO

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(3, 20, "requires expressions: writing your own concepts");

    tut::exercise("3.1", "fix the compile error");
    tut::fixed(std::string("HasPerimeter<Circle> = ") + (HasPerimeter<Circle> ? "true" : "false") +
               ", HasPerimeter<int> = " + (HasPerimeter<int> ? "true" : "false"));

    tut::exercise("3.2", "complete the code");
    bool ok = tut::check("HasArea<Circle>", HasArea<Circle> ? "true" : "false", "true");
    ok = tut::check("HasArea<int>", HasArea<int> ? "true" : "false", "false") && ok;
    ok = tut::check("HasArea<Label> (area() returns text)", HasArea<Label> ? "true" : "false", "false") && ok;
    if (!ok)
        tut::hint("requires(const T& s) { { s.area() } -> std::convertible_to<double>; }");

    tut::exercise("3.3", "complete the code");
    ok = tut::check("Container<std::vector<int>>", Container<std::vector<int>> ? "true" : "false", "true");
    ok = tut::check("Container<std::string>", Container<std::string> ? "true" : "false", "true") && ok;
    ok = tut::check("Container<Circle>", Container<Circle> ? "true" : "false", "false") && ok;
    ok = tut::check("Container<int>", Container<int> ? "true" : "false", "false") && ok;
    if (!ok)
        tut::hint("requires(const T& c) { typename T::value_type; c.size(); c.begin(); }");

    return tut::lesson_end(3, lastLesson);
}

} // namespace l03
