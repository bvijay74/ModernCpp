// =============================================================================
// LESSON 1 [C++11]  auto: let the compiler work out the type
// =============================================================================
// `auto` declares a variable whose type is deduced from its initialiser:
//
//   auto count = 0;                 // int
//   auto ratio = 0.5;               // double
//   auto it = names.begin();        // std::vector<std::string>::iterator
//
// The rules are those of template argument deduction, so `auto` on its own
// DROPS references and top-level const - it always makes a new object:
//
//   const std::string& best = names[0];
//   auto a = best;          // std::string - a copy, not const
//   auto& b = names[0];     // std::string& - refers to the element
//   const auto& c = best;   // const std::string& - read-only, no copy
//
// Two traps:
//   * `auto` needs an initialiser - the type comes from it.
//   * A string literal is a `const char*` (array of char), not a std::string.
//
// YOUR TASKS
//   1.1, 1.3  fix the compile errors (the lesson builds only after both)
//   1.2       complete the code
//
// Explanations and solutions: docs/Lesson01_Auto.md
// =============================================================================
#pragma once

#include <string>
#include <vector>

#include "../Tutorial.h"

namespace l01 {

// -----------------------------------------------------------------------------
// EXERCISE 1.1  [fix the compile error]
// -----------------------------------------------------------------------------
// count should be an int that starts at 0. Fix its declaration (keep auto).
int exercise_1_1()
{
    auto count;
    count = 0;
    for (int i = 0; i < 4; ++i)
        ++count;
    return count;
}

// -----------------------------------------------------------------------------
// EXERCISE 1.2  [complete the code]
// -----------------------------------------------------------------------------
// rename_first() should rename the FIRST player in the vector. It changes a
// copy instead. Fix the declaration of first (keep auto).
inline void rename_first(std::vector<std::string>& players, const std::string& name)
{
    auto first = players[0];   // TODO
    first = name;
}

// -----------------------------------------------------------------------------
// EXERCISE 1.3  [fix the compile error]
// -----------------------------------------------------------------------------
// greeting should be a std::string so that text can be appended to it.
// Fix its declaration.
inline std::string exercise_1_3()
{
    auto greeting = "Hello";
    greeting += ", world";
    return greeting;
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(1, 11, "auto: let the compiler work out the type");

    tut::exercise("1.1", "fix the compile error");
    tut::fixed("count was deduced as int and counted to " + tut::str(exercise_1_1()));

    tut::exercise("1.2", "complete the code");
    std::vector<std::string> players = {"Ana", "Ben"};
    rename_first(players, "Zoe");
    if (!tut::check("players[0] after rename_first(players, \"Zoe\")", players[0], "Zoe"))
        tut::hint("auto& first = players[0];   - auto alone makes a copy");

    tut::exercise("1.3", "fix the compile error");
    tut::fixed("greeting is a std::string: \"" + exercise_1_3() + "\"");

    return tut::lesson_end(1, lastLesson);
}

} // namespace l01
