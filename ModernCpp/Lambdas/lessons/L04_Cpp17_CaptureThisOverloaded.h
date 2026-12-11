// =============================================================================
// LESSON 4 [C++17]  capturing *this, and the "overloaded" pattern
// =============================================================================
// CAPTURING *this
//   [this]   captures the POINTER: the lambda reads the members as they are
//            when it RUNS - and dangles if the object is gone by then.
//   [*this]  (C++17) captures a COPY of the whole object: the lambda keeps a
//            snapshot, independent of the original.
//
// THE "overloaded" PATTERN
// A struct can inherit from several lambdas and pull in all their
// operator()s - one object, several overloads. Ideal for std::visit on a
// std::variant:
//
//   template <class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
//   template <class... Ts> overloaded(Ts...) -> overloaded<Ts...>;   // C++17 guide
//
//   std::visit(overloaded{ [](int i) {...}, [](const std::string& s) {...} }, value);
//
// (Pack expansion in a using-declaration and the deduction guide are C++17;
// C++20 no longer needs the guide.)
//
// YOUR TASKS
//   4.1, 4.2  complete the code
//
// Explanations and solutions: docs/Lesson04_CaptureThisOverloaded.md
// =============================================================================
#pragma once

#include <functional>
#include <string>
#include <variant>

#include "../Tutorial.h"

namespace l04 {

// -----------------------------------------------------------------------------
// EXERCISE 4.1  [complete the code]
// -----------------------------------------------------------------------------
// snapshot() returns a function that reports the score AT THE TIME OF THE
// SNAPSHOT - even after the score changes later.
class Match {
public:
    void win_point() { points_ += 15; }

    std::function<int()> snapshot() const
    {
        return [this] { return points_; };   // TODO
    }

private:
    int points_ = 0;
};

// -----------------------------------------------------------------------------
// EXERCISE 4.2  [complete the code]
// -----------------------------------------------------------------------------
// describe() names the type stored in the variant. The double overload is
// missing, so a double is converted to int and described as "int".
// Add a lambda for double that returns "double".
template <class... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};
template <class... Ts>
overloaded(Ts...) -> overloaded<Ts...>;

using Value = std::variant<int, double, std::string>;

inline std::string describe(const Value& value)
{
    return std::visit(overloaded{
                          [](int) { return std::string("int"); },
                          [](const std::string&) { return std::string("string"); },
                          // TODO: a lambda for double
                      },
                      value);
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(4, 17, "capturing *this, and the \"overloaded\" pattern");

    tut::exercise("4.1", "complete the code");
    Match match;
    match.win_point();
    std::function<int()> at_15 = match.snapshot();
    match.win_point();
    match.win_point();
    if (!tut::check("snapshot taken at 15, read after two more points", at_15(), 15))
        tut::hint("[*this] { return points_; }");

    tut::exercise("4.2", "complete the code");
    bool ok = tut::check("describe(7)", describe(Value(7)), "int");
    double half = 0.5;
    ok = tut::check("describe(0.5)", describe(Value(half)), "double") && ok;
    ok = tut::check("describe(\"ace\")", describe(Value(std::string("ace"))), "string") && ok;
    if (!ok)
        tut::hint("[](double) { return std::string(\"double\"); },");

    return tut::lesson_end(4, lastLesson);
}

} // namespace l04
