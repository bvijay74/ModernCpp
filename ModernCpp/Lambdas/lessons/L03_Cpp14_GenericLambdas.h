// =============================================================================
// LESSON 3 [C++14]  generic lambdas and init-capture
// =============================================================================
// GENERIC LAMBDAS: a parameter declared `auto` makes operator() a template.
//   auto twice = [](auto x) { return x + x; };
//   twice(21)                    // 42
//   twice(std::string("ab"))     // "abab"
//
// INIT-CAPTURE: create a new captured variable with any initialiser.
//   [total = a + b]              a value computed once
//   [name = std::move(name)]     move into the lambda (see MoveSemantics)
//   [&out = std::cout]           a reference with a new name
//
// Also C++14: return type deduction for normal functions (auto f() {...}),
// so a function can return a lambda without std::function.
//
// YOUR TASKS
//   3.1       fix the compile error
//   3.2, 3.3  complete the code
//
// Explanations and solutions: docs/Lesson03_GenericLambdas.md
// =============================================================================
#pragma once

#include <string>

#include "../Tutorial.h"

namespace l03 {

// -----------------------------------------------------------------------------
// EXERCISE 3.1  [fix the compile error]
// -----------------------------------------------------------------------------
// twice should work for numbers and for strings. Fix its parameter.
inline std::string exercise_3_1()
{
    auto twice = [](int x) { return x + x; };
    return tut::str(twice(21)) + " and " + twice(std::string("ab"));
}

// -----------------------------------------------------------------------------
// EXERCISE 3.2  [complete the code]
// -----------------------------------------------------------------------------
// larger() returns the larger of two values of the same type - any type with
// operator<.
const auto larger = [](auto a, auto b) {
    (void)b;
    return a;   // TODO
};

// -----------------------------------------------------------------------------
// EXERCISE 3.3  [complete the code]
// -----------------------------------------------------------------------------
// make_tagger() returns a lambda that puts the tag in front of a text:
// make_tagger("[info] ")("ready") -> "[info] ready". The lambda must own its
// copy of the tag - use an init-capture that moves it in.
inline auto make_tagger(std::string tag)
{
    (void)tag;
    return [](const std::string& text) { return text; };   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(3, 14, "generic lambdas and init-capture");

    tut::exercise("3.1", "fix the compile error");
    tut::fixed("twice() works for both: " + exercise_3_1());

    tut::exercise("3.2", "complete the code");
    bool ok = tut::check("larger(3, 7)", larger(3, 7), 7);
    ok = tut::check_near("larger(2.5, 1.5)", larger(2.5, 1.5), 2.5) && ok;
    ok = tut::check("larger(\"apple\"s, \"pear\"s)", larger(std::string("apple"), std::string("pear")), "pear") && ok;
    if (!ok)
        tut::hint("return a < b ? b : a;");

    tut::exercise("3.3", "complete the code");
    auto info = make_tagger("[info] ");
    if (!tut::check("make_tagger(\"[info] \")(\"ready\")", info("ready"), "[info] ready"))
        tut::hint("return [tag = std::move(tag)](const std::string& text) { return tag + text; };");

    return tut::lesson_end(3, lastLesson);
}

} // namespace l03
