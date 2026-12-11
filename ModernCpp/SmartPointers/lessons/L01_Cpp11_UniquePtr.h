// =============================================================================
// LESSON 1 [C++11]  std::unique_ptr: one owner
// =============================================================================
// A raw pointer from `new` must be deleted by hand - exactly once, on every
// path, including when an exception is thrown. std::unique_ptr (in <memory>)
// does it for you: it OWNS the object and deletes it when the unique_ptr is
// destroyed or reset. No overhead compared with a raw pointer.
//
//   std::unique_ptr<int> p(new int(5));   // C++11
//   auto q = std::make_unique<int>(5);    // C++14 - preferred
//   p.reset();                            // delete the object now; p is empty
//   p.get()                               // the raw pointer, still owned by p
//
// There is only ever ONE owner: a unique_ptr can be moved, never copied
// (see the MoveSemantics tutorial). For arrays use std::unique_ptr<T[]>,
// which calls delete[] and offers operator[].
//
// YOUR TASKS
//   1.1       fix the compile error
//   1.2, 1.3  complete the code
//
// Explanations and solutions: docs/Lesson01_UniquePtr.md
// =============================================================================
#pragma once

#include <memory>

#include "../Alive.h"
#include "../Tutorial.h"

namespace l01 {

// -----------------------------------------------------------------------------
// EXERCISE 1.1  [fix the compile error]
// -----------------------------------------------------------------------------
// score should own the int created by new. Fix the declaration of score -
// keep `new int(42)`.
int exercise_1_1()
{
    std::unique_ptr<int> score = new int(42);
    return *score;
}

// -----------------------------------------------------------------------------
// EXERCISE 1.2  [complete the code]
// -----------------------------------------------------------------------------
// discard() must destroy the object p owns right now, and leave p empty.
inline void discard(std::unique_ptr<tut::Alive>& p)
{
    // TODO: destroy the object p owns
    (void)p;
}

// -----------------------------------------------------------------------------
// EXERCISE 1.3  [complete the code]
// -----------------------------------------------------------------------------
// make_squares(n) returns an owned array of n ints: 0, 1, 4, 9, ...
inline std::unique_ptr<int[]> make_squares(int n)
{
    // TODO: allocate n ints and store i * i in element i
    (void)n;
    return nullptr;
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(1, 11, "std::unique_ptr: one owner");

    tut::exercise("1.1", "fix the compile error");
    tut::fixed("score owns the int: " + tut::str(exercise_1_1()) + " - and deletes it automatically");

    tut::exercise("1.2", "complete the code");
    {
        const int before = tut::Alive::count();
        std::unique_ptr<tut::Alive> p(new tut::Alive("ghost"));
        discard(p);
        bool ok = tut::check("objects still alive after discard(p)", tut::Alive::count() - before, 0);
        ok = tut::check("p after discard(p)", p ? "owns an object" : "empty", "empty") && ok;
        if (!ok)
            tut::hint("p.reset();");
    }

    tut::exercise("1.3", "complete the code");
    {
        std::unique_ptr<int[]> squares = make_squares(5);
        bool ok = tut::check("make_squares(5)", squares ? "an array" : "nullptr", "an array");
        if (squares) {
            ok = tut::check("squares[0]", squares[0], 0) && ok;
            ok = tut::check("squares[4]", squares[4], 16) && ok;
        }
        if (!ok)
            tut::hint("std::unique_ptr<int[]> a(new int[n]); then a loop: a[i] = i * i; return a;");
    }

    return tut::lesson_end(1, lastLesson);
}

} // namespace l01
