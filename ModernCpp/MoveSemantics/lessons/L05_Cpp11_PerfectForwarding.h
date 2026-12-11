// =============================================================================
// LESSON 5 [C++11]  forwarding references and std::forward
// =============================================================================
// In a template, T&& with a DEDUCED T is not an rvalue reference but a
// FORWARDING reference ("universal reference"). It binds to anything:
//     add(a)            T = Tracked&   -> parameter is Tracked&   (lvalue)
//     add(Tracked("b")) T = Tracked    -> parameter is Tracked&&  (rvalue)
// (Reference collapsing: & && -> &,  && && -> &&.)
//
// Inside the function the parameter has a name, so it is always an lvalue.
// std::forward<T>(x) restores what the caller passed:
//     an lvalue stays an lvalue (copy), an rvalue becomes an rvalue (move).
//
// Rule of thumb: std::move for T&& of a known type, std::forward<T> for a
// forwarding reference. emplace_back and std::make_unique work this way.
//
// YOUR TASKS
//   5.1  fix the compile error
//   5.2  complete the code
//
// Explanations and solutions: docs/Lesson05_PerfectForwarding.md
// =============================================================================
#pragma once

#include <utility>
#include <vector>

#include "../Tracked.h"
#include "../Tutorial.h"

namespace l05 {

// -----------------------------------------------------------------------------
// EXERCISE 5.1  [fix the compile error]
// -----------------------------------------------------------------------------
// put_first() should forward item into the store. std::forward can't deduce
// what to restore on its own - fix the call.
template <typename T>
void put_first(std::vector<tut::Tracked>& store, T&& item)
{
    store.insert(store.begin(), std::forward(item));
}

// -----------------------------------------------------------------------------
// EXERCISE 5.2  [complete the code]
// -----------------------------------------------------------------------------
// add() should COPY lvalues and MOVE rvalues into the store.
// Right now item is always treated as an lvalue, so everything is copied.
template <typename T>
void add(std::vector<tut::Tracked>& store, T&& item)
{
    store.push_back(item);   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(5, 11, "forwarding references and std::forward");

    std::vector<tut::Tracked> store;
    store.reserve(10);

    tut::exercise("5.1", "fix the compile error");
    put_first(store, tut::Tracked("intro"));
    tut::fixed("put_first() stored " + tut::str(store.front().name()));
    store.clear();

    tut::exercise("5.2", "complete the code");
    tut::Tracked verse("verse");
    tut::Tracked::reset();
    add(store, verse);   // lvalue: must copy (verse is used again below)
    bool ok = tut::check("copies for add(store, verse)", tut::Tracked::copies(), 1);
    tut::Tracked::reset();
    add(store, tut::Tracked("chorus"));   // rvalue: may move
    ok = tut::check("copies for add(store, Tracked(\"chorus\"))", tut::Tracked::copies(), 0) && ok;
    ok = tut::check("verse.name() is unchanged", verse.name(), "verse") && ok;
    if (!ok)
        tut::hint("store.push_back(std::forward<T>(item));");

    return tut::lesson_end(5, lastLesson);
}

} // namespace l05
