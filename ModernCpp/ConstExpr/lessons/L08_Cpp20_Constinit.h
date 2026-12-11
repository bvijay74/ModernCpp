// =============================================================================
// LESSON 8 [C++20]  constinit: compile-time start value, changeable later
// =============================================================================
// constexpr  known at compile time, and const: can never change
// constinit  INITIALISED at compile time, but NOT const: the program may
//            change it while it runs
//
// Why? Global variables whose start value is computed at runtime are set up
// in an unspecified order across .cpp files. If one global's initialiser reads
// another that isn't set up yet, you get the "static initialisation order
// fiasco". constinit guarantees the start value is baked into the program,
// ready before any code runs - and the compiler refuses to build otherwise.
//
// constinit only applies to variables that live for the whole program:
// globals, namespace-scope and static variables.
//
// YOUR TASKS
//   8.1, 8.2  fix the compile errors (the lesson builds only after both)
//
// Explanations and solutions: docs/Lesson08_Constinit.md
// =============================================================================
#pragma once

#include "../Tutorial.h"

namespace l08 {

// -----------------------------------------------------------------------------
// EXERCISE 8.1  [fix the compile error]
// -----------------------------------------------------------------------------
// visits must start at 0 when the program starts and count up while it runs.
// Fix its declaration (one keyword).
constexpr int visits = 0;

inline void record_visit() { ++visits; }

// -----------------------------------------------------------------------------
// EXERCISE 8.2  [fix the compile error]
// -----------------------------------------------------------------------------
// limit must be set at compile time, so it is constinit. Its initialiser
// default_limit() could run at compile time, but isn't allowed to.
// Fix default_limit() - leave the declaration of limit as it is.
inline int default_limit() { return 10 * 10; }

constinit int limit = default_limit();

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(8, 20, "constinit");

    tut::exercise("8.1", "fix the compile error");
    record_visit();
    record_visit();
    record_visit();
    tut::fixed("visits started at 0 and was changed at runtime: visits = " + tut::str(visits));

    tut::exercise("8.2", "fix the compile error");
    tut::fixed("limit was set by the compiler: " + tut::str(limit));
    limit = 50;
    tut::note("...and constinit still lets the program change it: limit = " + tut::str(limit));
    limit = default_limit();

    visits = 0;   // so running the lesson twice prints the same
    return tut::lesson_end(8, lastLesson);
}

} // namespace l08
