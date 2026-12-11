// =============================================================================
// LESSON 3 [C++11]  std::move and move-only types
// =============================================================================
// std::move(x) MOVES NOTHING. It is a cast: "treat x as an rvalue". The move
// happens only if the receiving side (a constructor or an assignment) has a
// T&& overload. Afterwards x is "moved-from": valid, but with no useful value
// until you assign a new one.
//
// When do you need it?
//   * to pass or store a NAMED object you no longer need:  v.push_back(std::move(s));
//   * to move out of a member or a reference parameter:    return std::move(member_);
// When not?
//   * return local;   - the compiler moves (or elides) a returned local
//                       automatically. return std::move(local) can even
//                       prevent copy elision.
//
// MOVE-ONLY types such as std::unique_ptr can't be copied at all, so a missing
// std::move is a compile error instead of a silent copy.
//
// A const object can't be moved from: std::move(const T) gives const T&&, which
// only matches the COPY constructor - a silent copy.
//
// YOUR TASKS
//   3.1, 3.2  fix the compile errors (the lesson builds only after both)
//   3.3, 3.4  complete the code
//
// Explanations and solutions: docs/Lesson03_StdMove.md
// =============================================================================
#pragma once

#include <memory>
#include <utility>

#include "../Tracked.h"
#include "../Tutorial.h"

namespace l03 {

inline int keep(std::unique_ptr<int> p) { return *p; }   // takes ownership

// -----------------------------------------------------------------------------
// EXERCISE 3.1  [fix the compile error]
// -----------------------------------------------------------------------------
// Hand the box over to keep(). A unique_ptr can't be copied.
int exercise_3_1()
{
    std::unique_ptr<int> box(new int(42));
    int value = keep(box);
    return value + (box ? 1000 : 0);   // box should be empty afterwards
}

// -----------------------------------------------------------------------------
// EXERCISE 3.2  [fix the compile error]
// -----------------------------------------------------------------------------
// release() should hand the stored unique_ptr to the caller. A member isn't
// moved automatically when returned (only locals are). Fix release().
class Locker {
public:
    Locker() : item_(new int(7)) {}

    std::unique_ptr<int> release() { return item_; }

    bool empty() const { return !item_; }

private:
    std::unique_ptr<int> item_;
};

// -----------------------------------------------------------------------------
// EXERCISE 3.3  [complete the code]
// -----------------------------------------------------------------------------
// Track takes its sample BY VALUE (a "sink" parameter) and stores it.
// The parameter s is a named object - an lvalue - so sample_(s) copies.
class Track {
public:
    explicit Track(tut::Tracked s) : sample_(s) {}   // TODO: move s into sample_

    const tut::Tracked& sample() const { return sample_; }

private:
    tut::Tracked sample_;
};

// -----------------------------------------------------------------------------
// EXERCISE 3.4  [complete the code]
// -----------------------------------------------------------------------------
// make_moved() should MOVE a into b, but the "move" is a silent copy.
inline tut::Tracked make_moved()
{
    const tut::Tracked a("melody");   // TODO
    tut::Tracked b = std::move(a);
    return b;
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(3, 11, "std::move and move-only types");

    tut::exercise("3.1", "fix the compile error");
    tut::fixed("keep() received the box: " + tut::str(exercise_3_1()) + " (and box is now empty)");

    tut::exercise("3.2", "fix the compile error");
    Locker locker;
    std::unique_ptr<int> got = locker.release();
    tut::fixed("release() handed over " + tut::str(*got) + "; the locker is " + (locker.empty() ? "empty" : "NOT empty"));

    tut::exercise("3.3", "complete the code");
    tut::Tracked::reset();
    Track track{tut::Tracked("kick")};
    bool ok = tut::check("copies while building a Track", tut::Tracked::copies(), 0);
    ok = tut::check("track.sample().name()", track.sample().name(), "kick") && ok;
    if (!ok)
        tut::hint("sample_(std::move(s))");

    tut::exercise("3.4", "complete the code");
    tut::Tracked::reset();
    tut::Tracked b = make_moved();
    ok = tut::check("copies in make_moved()", tut::Tracked::copies(), 0);
    ok = tut::check("b.name()", b.name(), "melody") && ok;
    if (!ok)
        tut::hint("std::move of a const object can only copy - a must not be const");

    return tut::lesson_end(3, lastLesson);
}

} // namespace l03
