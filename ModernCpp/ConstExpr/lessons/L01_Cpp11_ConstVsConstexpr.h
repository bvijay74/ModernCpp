// =============================================================================
// LESSON 1 [C++11]  const vs constexpr
// =============================================================================
// const      "This variable won't change after it is initialised."
//            Its value may be worked out at RUNTIME.
//
// constexpr  "This value is known at COMPILE time." (It is also const.)
//            The compiler computes it while building, and refuses to build
//            if it can't.
//
// The difference matters wherever C++ needs a value WHILE compiling:
// static_assert, array sizes, template arguments such as std::array<T, N>,
// case labels and enum values.
//
// YOUR TASKS
//   1.1 - 1.3  fix the compile errors (the lesson builds only after all three)
//   1.4        complete the code, then run the program
//
// Explanations and solutions: docs/Lesson01_ConstVsConstexpr.md
// =============================================================================
#pragma once

#include <array>
#include <ctime>

#include "../Tutorial.h"

namespace l01 {

// A value the compiler can't know: it comes from the clock when the program
// runs, just like a value typed by a user or read from a file would.
inline int read_number() { return 1 + static_cast<int>(std::time(nullptr) % 9); }

// -----------------------------------------------------------------------------
// EXERCISE 1.1  [fix the compile error]
// -----------------------------------------------------------------------------
// The build stops at the static_assert on g. Fix the DECLARATION of g and
// leave the static_assert as it is.
constexpr float pi = 3.14159265358979323846f;
const float g = 9.81f;

static_assert(pi > 3.14f, "pi is not greater than 3.14f");
static_assert(g > 9.80f, "g is not greater than 9.80f");

// -----------------------------------------------------------------------------
// EXERCISE 1.2  [fix the compile error]
// -----------------------------------------------------------------------------
// x gets its value when the program runs. Fix the declaration of x and keep
// read_number() as it is.
constexpr int x = read_number();

// -----------------------------------------------------------------------------
// EXERCISE 1.3  [fix the compile error]
// -----------------------------------------------------------------------------
// A std::array's size must be known at compile time. Fix the declaration
// of size; keep its value 5.
int size = 5;
const std::array<int, size> values = {};

// -----------------------------------------------------------------------------
// EXERCISE 1.4  [complete the code]
// -----------------------------------------------------------------------------
// Replace 0 so that area is computed by the compiler from width and height.
constexpr int width = 4;
constexpr int height = 3;
constexpr int area = 0;   // TODO

// area is used as an array size, so it has to be a compile-time constant.
const std::array<char, area> cells = {};

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(1, 11, "const vs constexpr");

    tut::exercise("1.1", "fix the compile error");
    tut::fixed("g is constexpr, so static_assert can read it: g = " + tut::str(double(g)));

    tut::exercise("1.2", "fix the compile error");
    tut::fixed("x is const, set at runtime: x = " + tut::str(x) + " (run again and it may change)");

    tut::exercise("1.3", "fix the compile error");
    if (values.size() == 5)
        tut::fixed("size is a compile-time constant: values has 5 elements");
    else
        tut::fail("values.size()", tut::str(int(values.size())), "5");

    tut::exercise("1.4", "complete the code");
    if (tut::check("area", area, 12))
        tut::note("cells, sized by area, has " + tut::str(int(cells.size())) + " elements");
    else
        tut::hint("multiply width by height");

    return tut::lesson_end(1, lastLesson);
}

} // namespace l01
