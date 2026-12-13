// =============================================================================
// LESSON 2 [C++11]  decltype and trailing return types
// =============================================================================
// decltype(e) gives the type of an expression WITHOUT evaluating it, and -
// unlike auto - it keeps references and const:
//
//   int x = 0;  int& r = x;  const int c = 1;
//   decltype(x)    // int        the declared type of the name x
//   decltype(r)    // int&
//   decltype(c)    // const int
//   decltype((x))  // int&  !    extra parentheses: (x) is an lvalue
//                  //            EXPRESSION, and lvalue expressions give T&
//   decltype(x + 1)// int        a prvalue expression gives T
//
// TRAILING RETURN TYPES
// A return type that depends on the parameters can't be written in front of
// the function: the parameters aren't declared yet. Write `auto` in front and
// the real type after the parameter list:
//
//   template <typename T, typename U>
//   auto add(T a, U b) -> decltype(a + b);
//
// YOUR TASKS
//   2.1, 2.2  fix the compile errors (the lesson builds only after both)
//
// Explanations and solutions: docs/Lesson02_Decltype.md
// =============================================================================
#pragma once

#include <type_traits>

#include "../Tutorial.h"

namespace l02 {

// -----------------------------------------------------------------------------
// EXERCISE 2.1  [fix the compile error]
// -----------------------------------------------------------------------------
// add() returns whatever type a + b has (int + double -> double).
// The return type uses a and b before they are declared. Move it behind the
// parameter list.
template <typename T, typename U>
decltype(a + b) add(T a, U b)
{
    return a + b;
}

// -----------------------------------------------------------------------------
// EXERCISE 2.2  [fix the compile error]
// -----------------------------------------------------------------------------
// The static_asserts state what decltype gives. The first is right; the
// second expects the wrong type. Fix the EXPECTED type, not the expression.
inline int exercise_2_2()
{
    int x = 7;
    static_assert(std::is_same<decltype(x), int>::value, "decltype(x)");
    static_assert(std::is_same<decltype((x)), int>::value, "decltype((x))");
    decltype((x)) alias = x;   // the same type as in the second static_assert
    alias = 8;
    return x;
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(2, 11, "decltype and trailing return types");

    tut::exercise("2.1", "fix the compile error");
    tut::fixed("add(2, 0.5) returns a double: " + tut::str(add(2, 0.5)));

    tut::exercise("2.2", "fix the compile error");
    tut::fixed("decltype((x)) is a reference: changing alias changed x to " + tut::str(exercise_2_2()));

    return tut::lesson_end(2, lastLesson);
}

} // namespace l02
