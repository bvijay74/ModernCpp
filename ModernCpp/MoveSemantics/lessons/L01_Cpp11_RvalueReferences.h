// =============================================================================
// LESSON 1 [C++11]  lvalues, rvalues and rvalue references
// =============================================================================
// Every expression is either
//   an LVALUE  - it names an object that lives on:   x, name, v[0], *p
//   an RVALUE  - a temporary that is about to vanish: 10, x + 1, std::string("hi")
//
// A reference binds to one of them:
//   int&        lvalue reference        binds to lvalues only
//   const int&  const lvalue reference  binds to both (can't modify)
//   int&&       RVALUE reference (C++11) binds to rvalues only - and CAN
//               modify them. Nobody else can see a temporary, so it is safe
//               to take things from it. That is the whole idea behind moving.
//
// Overloading on const T& and T&& lets a function tell the two apart.
//
// YOUR TASKS
//   1.1, 1.2  fix the compile errors (the lesson builds only after both)
//   1.3       complete the code
//
// Explanations and solutions: docs/Lesson01_RvalueReferences.md
// =============================================================================
#pragma once

#include <string>
#include <utility>

#include "../Tutorial.h"

namespace l01 {

// -----------------------------------------------------------------------------
// EXERCISE 1.1  [fix the compile error]
// -----------------------------------------------------------------------------
// r should refer to the temporary 10 and then change it.
// Fix the declaration of r - keep the initialiser 10.
int exercise_1_1()
{
    int& r = 10;
    r += 5;
    return r;
}

// -----------------------------------------------------------------------------
// EXERCISE 1.2  [fix the compile error]
// -----------------------------------------------------------------------------
// rx should be another name for x, so that changing rx changes x.
// Fix the declaration of rx.
int exercise_1_2()
{
    int x = 7;
    int&& rx = x;
    rx = 8;
    return x;
}

// -----------------------------------------------------------------------------
// EXERCISE 1.3  [complete the code]
// -----------------------------------------------------------------------------
// kind() should say whether its argument is an lvalue or an rvalue.
// The const& overload accepts both, so right now everything is "lvalue".
std::string kind(const std::string&) { return "lvalue"; }

// TODO: add an overload  std::string kind(std::string&&)  that returns "rvalue"

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(1, 11, "lvalues, rvalues and rvalue references");

    tut::exercise("1.1", "fix the compile error");
    tut::fixed("an rvalue reference kept the temporary alive and changed it: r = " + tut::str(exercise_1_1()));

    tut::exercise("1.2", "fix the compile error");
    tut::fixed("rx is another name for x: x = " + tut::str(exercise_1_2()));

    tut::exercise("1.3", "complete the code");
    std::string name = "Ada";
    bool ok = tut::check("kind(name)", kind(name), "lvalue");
    ok = tut::check("kind(std::string(\"temp\"))", kind(std::string("temp")), "rvalue") && ok;
    ok = tut::check("kind(name + \"!\")", kind(name + "!"), "rvalue") && ok;
    ok = tut::check("kind(std::move(name))", kind(std::move(name)), "rvalue") && ok;
    if (!ok)
        tut::hint("std::string kind(std::string&&) { return \"rvalue\"; }");
    else
        tut::note("std::move(name) doesn't move anything: it only turns name into an rvalue.");

    return tut::lesson_end(1, lastLesson);
}

} // namespace l01
