// =============================================================================
// LESSON 5 [C++20]  capstone: a generic shape library
// =============================================================================
// A small geometry library that works for ANY shape type - circles,
// rectangles, or shapes someone adds later - without a common base class.
// A concept says what "a shape" means; the functions only accept shapes, and
// passing something else gives one clear error: "constraints not satisfied
// ... Shape<Text>".
//
//   5.1  the Shape concept
//   5.2  total_area(): the sum over a collection of one kind of shape
//   5.3  report(): accept only shapes
//
// YOUR TASKS: complete all three.
//
// Explanations and solutions: docs/Lesson05_Capstone.md
// =============================================================================
#pragma once

#include <concepts>
#include <string>
#include <vector>

#include "../Tutorial.h"

namespace l05 {

struct Circle {
    double radius;
    double area() const { return 3.14159 * radius * radius; }
    double perimeter() const { return 2 * 3.14159 * radius; }
};

struct Rectangle {
    double width;
    double height;
    double area() const { return width * height; }
    double perimeter() const { return 2 * (width + height); }
};

struct Text {   // not a shape: no area(), no perimeter()
    std::string content;
};

struct Window {   // not a shape either: has an area() but no perimeter()
    double area() const { return 2.0; }
};

// -----------------------------------------------------------------------------
// EXERCISE 5.1  [complete the code]
// -----------------------------------------------------------------------------
// A Shape has area() and perimeter(), both giving something convertible to
// double, for a const object.
template <typename T>
concept Shape = true;   // TODO

// -----------------------------------------------------------------------------
// EXERCISE 5.2  [complete the code]
// -----------------------------------------------------------------------------
// Return the sum of the areas of all the shapes.
template <Shape S>
double total_area(const std::vector<S>& shapes)
{
    (void)shapes;
    return 0.0;   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 5.3  [complete the code]
// -----------------------------------------------------------------------------
// report() describes a shape. It must accept only Shapes: constrain it, so
// that report(Text{...}) gives a clear "constraints not satisfied" error
// instead of an error inside the body.
template <typename S>   // TODO
std::string report(const S& s)
{
    return "area " + tut::str(s.area()) + ", perimeter " + tut::str(s.perimeter());
}

// Would report(x) compile for a T? (true or false, never an error)
template <typename T>
constexpr bool report_accepts = requires(const T& x) { report(x); };

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(5, 20, "capstone: a generic shape library");

    tut::exercise("5.1", "the Shape concept");
    bool ok = tut::check("Shape<Circle>", Shape<Circle> ? "true" : "false", "true");
    ok = tut::check("Shape<Rectangle>", Shape<Rectangle> ? "true" : "false", "true") && ok;
    ok = tut::check("Shape<Text>", Shape<Text> ? "true" : "false", "false") && ok;
    ok = tut::check("Shape<Window> (no perimeter)", Shape<Window> ? "true" : "false", "false") && ok;
    if (!ok)
        tut::hint("requires(const T& s) { { s.area() } -> std::convertible_to<double>; { s.perimeter() } -> ... }");

    tut::exercise("5.2", "total_area()");
    std::vector<Rectangle> rooms = {{4.0, 3.0}, {2.5, 2.0}};
    ok = tut::check_near("total_area(rooms) = 12 + 5", total_area(rooms), 17.0);
    if (!ok)
        tut::hint("double sum = 0.0; for (const S& s : shapes) sum += s.area(); return sum;");

    tut::exercise("5.3", "report(): shapes only");
    ok = tut::check("report(Rectangle{3, 2})", report(Rectangle{3.0, 2.0}), "area 6.0, perimeter 10.0");
    ok = tut::check("report accepts Circle", report_accepts<Circle> ? "yes" : "no", "yes") && ok;
    ok = tut::check("report accepts Text", report_accepts<Text> ? "yes" : "no", "no") && ok;
    if (!ok)
        tut::hint("template <Shape S>");

    return tut::lesson_end(5, lastLesson);
}

} // namespace l05
