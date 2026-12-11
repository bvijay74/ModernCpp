// =============================================================================
// LESSON 3 [C++11]  constexpr constructors: your own types at compile time
// =============================================================================
// A class can be used at compile time if it is a LITERAL TYPE:
//   * it has a constexpr constructor (that isn't the copy/move constructor)
//   * its destructor is trivial (C++20 also allows a constexpr destructor)
//   * all its data members are literal types (int, double, other literal
//     classes ...)
//
// Then you can create constexpr objects and call their constexpr member
// functions inside static_assert, array sizes and other constant expressions.
//
// C++11 rules: a constexpr constructor's BODY must be empty (initialise the
// members in the initialiser list), and a constexpr member function is
// implicitly const.
//
// YOUR TASKS
//   3.1, 3.2  fix the compile errors (the lesson builds only after both)
//   3.3       complete the code
//
// Explanations and solutions: docs/Lesson03_LiteralTypes.md
// =============================================================================
#pragma once

#include "../Tutorial.h"

namespace l03 {

class Size {
public:
    // -------------------------------------------------------------------------
    // EXERCISE 3.1  [fix the compile error]
    // -------------------------------------------------------------------------
    // kScreen below is a constexpr object, but the build fails. Fix this
    // constructor.
    Size(int width, int height) : width_(width), height_(height) {}

    constexpr int width() const { return width_; }
    constexpr int height() const { return height_; }
    constexpr int area() const { return width_ * height_; }

    // -------------------------------------------------------------------------
    // EXERCISE 3.2  [fix the compile error]
    // -------------------------------------------------------------------------
    // The static_assert on perimeter() fails. Fix this member function.
    int perimeter() const { return 2 * (width_ + height_); }

    // -------------------------------------------------------------------------
    // EXERCISE 3.3  [complete the code]
    // -------------------------------------------------------------------------
    // Return a new Size with both sides multiplied by `factor`.
    constexpr Size scaled(int factor) const
    {
        return *this;   // TODO
    }

private:
    int width_;
    int height_;
};

constexpr Size kScreen(1920, 1080);

static_assert(kScreen.area() == 2073600, "1920 x 1080 pixels");
static_assert(kScreen.perimeter() == 6000, "2 * (1920 + 1080)");

constexpr Size kTile(3, 4);
constexpr Size kBigTile = kTile.scaled(2);   // computed by the compiler

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(3, 11, "constexpr constructors");

    tut::exercise("3.1", "fix the compile error");
    tut::fixed("kScreen was built by the compiler: " + tut::str(kScreen.width()) + " x " +
               tut::str(kScreen.height()));

    tut::exercise("3.2", "fix the compile error");
    tut::fixed("kScreen.perimeter() was checked by the compiler: " + tut::str(kScreen.perimeter()));

    tut::exercise("3.3", "complete the code");
    bool ok = tut::check("kTile.scaled(2).width()", kBigTile.width(), 6);
    ok = tut::check("kTile.scaled(2).height()", kBigTile.height(), 8) && ok;
    if (!ok)
        tut::hint("return Size(width_ * factor, ...);");

    return tut::lesson_end(3, lastLesson);
}

} // namespace l03
