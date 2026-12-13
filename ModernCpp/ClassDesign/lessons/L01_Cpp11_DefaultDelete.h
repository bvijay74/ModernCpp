// =============================================================================
// LESSON 1 [C++11]  = default and = delete
// =============================================================================
// The compiler writes some member functions for you (the default constructor,
// copy and move operations, destructor). C++11 lets you say explicitly what
// you want:
//
//   Point() = default;                        // "generate it as usual"
//   Ticket(const Ticket&) = delete;           // "this must not exist"
//   void set_volume(double) = delete;         // works for ANY function
//
// = default  brings back a function the compiler stopped generating - e.g.
//            the default constructor disappears as soon as you write any
//            other constructor.
// = delete   makes every call a compile error, with a clear message. A
//            deleted function still takes part in overload resolution: if it
//            is the best match, the call fails instead of silently converting
//            to another overload. (Before C++11: declare it private and never
//            define it.)
//
// YOUR TASKS
//   1.1, 1.2  fix the compile errors (the lesson builds only after both)
//   1.3       complete the code
//
// Explanations and solutions: docs/Lesson01_DefaultDelete.md
// =============================================================================
#pragma once

#include <string>
#include <type_traits>
#include <utility>

#include "../Tutorial.h"

namespace l01 {

// -----------------------------------------------------------------------------
// EXERCISE 1.1  [fix the compile error]
// -----------------------------------------------------------------------------
// A Ticket must never be copied (each one is unique). print() only needs to
// look at it, but it takes the ticket by value. Fix print()'s parameter.
class Ticket {
public:
    explicit Ticket(int number) : number_(number) {}
    Ticket(const Ticket&) = delete;
    Ticket& operator=(const Ticket&) = delete;

    int number() const { return number_; }

private:
    int number_;
};

inline std::string print(Ticket ticket) { return "ticket #" + tut::str(ticket.number()); }

inline std::string exercise_1_1()
{
    Ticket concert(42);
    return print(concert);
}

// -----------------------------------------------------------------------------
// EXERCISE 1.2  [fix the compile error]
// -----------------------------------------------------------------------------
// `Point origin;` needs a default constructor. Point has another constructor,
// so the compiler no longer generates one. Bring it back with = default (the
// members already have default values).
struct Point {
    Point(int px, int py) : x(px), y(py) {}

    int x = 0;
    int y = 0;
};

inline int exercise_1_2()
{
    Point origin;
    Point corner(3, 4);
    return origin.x + origin.y + corner.x + corner.y;
}

// -----------------------------------------------------------------------------
// EXERCISE 1.3  [complete the code]
// -----------------------------------------------------------------------------
// set_volume() takes whole steps 0..10. Calling it with 7.5 should not
// compile - but right now 7.5 is silently converted to 7. Add a deleted
// overload for double.
struct Speaker {
    int volume = 0;
    void set_volume(int v) { volume = v; }
    // TODO: forbid set_volume(double)
};

// can_set_volume<T>::value: does speaker.set_volume(T) compile?
template <typename T, typename = void>
struct can_set_volume : std::false_type {};
template <typename T>
struct can_set_volume<T, decltype(std::declval<Speaker&>().set_volume(std::declval<T>()), void())> : std::true_type {};

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(1, 11, "= default and = delete");

    tut::exercise("1.1", "fix the compile error");
    tut::fixed("printed without copying: " + exercise_1_1());

    tut::exercise("1.2", "fix the compile error");
    tut::fixed("origin and corner built: 0 + 0 + 3 + 4 = " + tut::str(exercise_1_2()));

    tut::exercise("1.3", "complete the code");
    bool ok = tut::check("set_volume(7) compiles?", can_set_volume<int>::value ? "yes" : "no", "yes");
    ok = tut::check("set_volume(7.5) compiles?", can_set_volume<double>::value ? "yes" : "no", "no") && ok;
    if (!ok)
        tut::hint("void set_volume(double) = delete;");

    return tut::lesson_end(1, lastLesson);
}

} // namespace l01
