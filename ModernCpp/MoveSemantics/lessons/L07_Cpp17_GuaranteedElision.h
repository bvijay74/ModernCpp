// =============================================================================
// LESSON 7 [C++17]  guaranteed copy elision and node handles
// =============================================================================
// GUARANTEED COPY ELISION
// Since C++17 a prvalue (a temporary like T(5) or make()) is not an object
// that gets copied or moved: it initialises its final destination directly.
//     T t = T(5);          // no copy, no move - not even required to exist
//     T make() { return T(5); }
// So a type with NO copy and NO move constructor can still be returned from
// a function - if you return a prvalue.
// Returning a NAMED local (NRVO) is still only an allowed optimisation: it
// needs an accessible copy or move constructor.
//
// NODE HANDLES (std::map, std::set, unordered_*)
// extract(key) unlinks a node from a container and returns it as a move-only
// node handle; insert(std::move(handle)) links it into another container.
// The element itself is never copied or moved.
//
// YOUR TASKS
//   7.1  fix the compile error
//   7.2  complete the code
//
// Explanations and solutions: docs/Lesson07_GuaranteedElision.md
// =============================================================================
#pragma once

#include <map>
#include <string>
#include <utility>

#include "../Tracked.h"
#include "../Tutorial.h"

namespace l07 {

// A Court can't be copied or moved (think: a type holding a std::mutex).
class Court {
public:
    explicit Court(int number) : number_(number) {}
    Court(const Court&) = delete;
    Court(Court&&) = delete;

    int number() const { return number_; }

private:
    int number_;
};

// -----------------------------------------------------------------------------
// EXERCISE 7.1  [fix the compile error]
// -----------------------------------------------------------------------------
// make_court() returns a named local, which needs a copy or move constructor.
// Fix it so that C++17 guaranteed elision applies.
inline Court make_court(int number)
{
    Court court(number);
    return court;
}

// -----------------------------------------------------------------------------
// EXERCISE 7.2  [complete the code]
// -----------------------------------------------------------------------------
// Move the entry with key 1 from `from` to `to` WITHOUT copying or moving the
// Tracked value. Use the node handle returned by extract().
inline void transfer(std::map<int, tut::Tracked>& from, std::map<int, tut::Tracked>& to)
{
    to.insert(std::make_pair(1, from.at(1)));   // TODO
    from.erase(1);                              // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(7, 17, "guaranteed copy elision and node handles");

    tut::exercise("7.1", "fix the compile error");
    Court centre = make_court(1);
    tut::fixed("a Court that can't be copied or moved was returned: court " + tut::str(centre.number()));

    tut::exercise("7.2", "complete the code");
    std::map<int, tut::Tracked> waiting;
    std::map<int, tut::Tracked> playing;
    waiting.emplace(1, "player one");
    tut::Tracked::reset();
    transfer(waiting, playing);
    bool ok = tut::check("copies", tut::Tracked::copies(), 0);
    ok = tut::check("moves", tut::Tracked::moves(), 0) && ok;
    ok = tut::check("waiting.size()", int(waiting.size()), 0) && ok;
    ok = tut::check("playing.at(1).name()", playing.count(1) ? playing.at(1).name() : std::string("?"), "player one") && ok;
    if (!ok)
        tut::hint("to.insert(from.extract(1));");

    return tut::lesson_end(7, lastLesson);
}

} // namespace l07
