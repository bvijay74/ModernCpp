// =============================================================================
// LESSON 2 [C++17]  std::variant: one of several types
// =============================================================================
// std::variant<A, B, C> (in <variant>) holds exactly ONE value, whose type is
// one of A, B or C - a type-safe union. It knows which type it holds:
//
//   using Shape = std::variant<Circle, Square>;
//   Shape s = Circle{2.0};
//   s.index()                             // 0: the position of the held type
//   std::holds_alternative<Circle>(s)     // true
//   std::get<Circle>(s)                   // the Circle; throws
//                                         // std::bad_variant_access otherwise
//   std::get_if<Square>(&s)               // pointer to the Square, or nullptr
//   s = Square{3.0};                      // now it holds a Square
//
// std::visit(visitor, s) calls the visitor with whatever s holds. The visitor
// must accept EVERY alternative - otherwise the program doesn't compile. That
// is the big advantage over a hand-written switch: a new alternative can't be
// forgotten. The `overloaded` helper below combines one lambda per type (see
// the Lambdas tutorial, lesson 4).
//
// YOUR TASKS
//   2.1       fix the compile error
//   2.2, 2.3  complete the code
//
// Explanations and solutions: docs/Lesson02_Variant.md
// =============================================================================
#pragma once

#include <variant>
#include <vector>

#include "../Tutorial.h"

namespace l02 {

template <class... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};
template <class... Ts>
overloaded(Ts...) -> overloaded<Ts...>;

struct Circle {
    double radius;
};

struct Square {
    double side;
};

using Shape = std::variant<Circle, Square>;

// -----------------------------------------------------------------------------
// EXERCISE 2.1  [fix the compile error]
// -----------------------------------------------------------------------------
// area() must handle every shape. The visitor only knows circles.
// Add a lambda for Square (area: side * side).
inline double area(const Shape& shape)
{
    return std::visit(overloaded{
                          [](const Circle& c) { return 3.14159 * c.radius * c.radius; },
                      },
                      shape);
}

// -----------------------------------------------------------------------------
// EXERCISE 2.2  [complete the code]
// -----------------------------------------------------------------------------
// Count how many of the shapes are circles.
inline int count_circles(const std::vector<Shape>& shapes)
{
    (void)shapes;
    return 0;   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 2.3  [complete the code]
// -----------------------------------------------------------------------------
// Return the side of the shape if it is a Square, and 0 otherwise - without
// risking an exception (use std::get_if).
inline double side_or_zero(const Shape& shape)
{
    (void)shape;
    return 0.0;   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(2, 17, "std::variant: one of several types");

    tut::exercise("2.1", "fix the compile error");
    tut::fixed("the area of a 3 x 3 square: " + tut::str(area(Square{3.0})));

    tut::exercise("2.2", "complete the code");
    std::vector<Shape> shapes = {Circle{1.0}, Square{2.0}, Circle{0.5}};
    if (!tut::check("count_circles(shapes)", count_circles(shapes), 2))
        tut::hint("std::holds_alternative<Circle>(shape) for each shape");

    tut::exercise("2.3", "complete the code");
    bool ok = tut::check_near("side_or_zero(Square{3})", side_or_zero(Square{3.0}), 3.0);
    ok = tut::check_near("side_or_zero(Circle{1})", side_or_zero(Circle{1.0}), 0.0) && ok;
    if (!ok)
        tut::hint("if (const Square* s = std::get_if<Square>(&shape)) return s->side; return 0.0;");

    return tut::lesson_end(2, lastLesson);
}

} // namespace l02
