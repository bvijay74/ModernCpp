// =============================================================================
// LESSON 3 [C++11]  member initialisers, delegating and inheriting constructors
// =============================================================================
// DEFAULT MEMBER INITIALISERS: give a member its default value where it is
// declared. Every constructor that doesn't set the member uses it:
//   struct Clock { int hours = 0; int minutes = 0; };
//
// DELEGATING CONSTRUCTORS: one constructor hands the work to another, in its
// initialiser list:
//   Clock(int h) : Clock(h, 0) {}
// Writing Clock(h, 0); INSIDE the body does something else entirely: it
// creates and throws away a temporary Clock.
//
// INHERITING CONSTRUCTORS: a derived class doesn't get its base class's
// constructors automatically. `using Base::Base;` brings them all in.
//
// YOUR TASKS
//   3.2  fix the compile error
//   3.1  complete the code
//
// Explanations and solutions: docs/Lesson03_Constructors.md
// =============================================================================
#pragma once

#include <string>

#include "../Tutorial.h"

namespace l03 {

// -----------------------------------------------------------------------------
// EXERCISE 3.1  [complete the code]
// -----------------------------------------------------------------------------
// Clock(h) should mean "h o'clock": the same as Clock(h, 0). It compiles,
// but the clock stays at 0:00. Make it delegate to the two-argument
// constructor.
class Clock {
public:
    Clock(int h, int m) : hours_(h), minutes_(m) {}

    explicit Clock(int h)
    {
        Clock(h, 0);   // TODO
    }

    int hours() const { return hours_; }
    int minutes() const { return minutes_; }

private:
    int hours_ = 0;
    int minutes_ = 0;
};

// -----------------------------------------------------------------------------
// EXERCISE 3.2  [fix the compile error]
// -----------------------------------------------------------------------------
// A Waypoint is a Point with a name that is set later. It should be
// constructible exactly like a Point. Inherit Point's constructors.
struct Point {
    Point(int px, int py) : x(px), y(py) {}
    int x;
    int y;
};

struct Waypoint : Point {
    std::string name = "unnamed";
};

inline std::string exercise_3_2()
{
    Waypoint summit(4, 7);
    summit.name = "summit";
    return summit.name + " at (" + tut::str(summit.x) + ", " + tut::str(summit.y) + ")";
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(3, 11, "member initialisers, delegating and inheriting constructors");

    tut::exercise("3.1", "complete the code");
    Clock seven(7);
    bool ok = tut::check("Clock(7).hours()", seven.hours(), 7);
    ok = tut::check("Clock(7).minutes()", seven.minutes(), 0) && ok;
    if (!ok)
        tut::hint("explicit Clock(int h) : Clock(h, 0) {}");

    tut::exercise("3.2", "fix the compile error");
    tut::fixed("a Waypoint built with Point's constructor: " + exercise_3_2());

    return tut::lesson_end(3, lastLesson);
}

} // namespace l03
