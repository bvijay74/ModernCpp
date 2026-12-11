// =============================================================================
// LESSON 6 [C++14]  init-capture and std::exchange
// =============================================================================
// C++11 lambdas capture by copy [x] or by reference [&x] - nothing else. So a
// move-only object (a unique_ptr) couldn't be moved into a lambda.
// C++14 init-capture creates a new member with any initialiser:
//     [p = std::move(p)] { ... }      [total = a + b] { ... }
//
// std::exchange(obj, new_value) (in <utility>) sets obj to new_value and
// returns the OLD value - one line for "take the value and reset the source",
// exactly what a move constructor does:
//     Handle(Handle&& o) noexcept : fd_(std::exchange(o.fd_, -1)) {}
//
// Also C++14: std::make_unique.
//
// YOUR TASKS
//   6.1  fix the compile error
//   6.2  complete the code
//
// Explanations and solutions: docs/Lesson06_InitCaptureExchange.md
// =============================================================================
#pragma once

#include <memory>
#include <utility>

#include "../Tutorial.h"

namespace l06 {

// -----------------------------------------------------------------------------
// EXERCISE 6.1  [fix the compile error]
// -----------------------------------------------------------------------------
// The lambda should OWN the score: move the unique_ptr into it.
// Fix the capture list.
int exercise_6_1()
{
    std::unique_ptr<int> score = std::make_unique<int>(15);
    auto announce = [score] { return *score; };
    return announce() + (score ? 1000 : 0);   // score should be empty now
}

// -----------------------------------------------------------------------------
// EXERCISE 6.2  [complete the code]
// -----------------------------------------------------------------------------
// A Handle owns an id (think file or window id); -1 means "nothing".
// The move constructor must take the id and leave -1 behind.
class Handle {
public:
    explicit Handle(int id) : id_(id) {}
    Handle(Handle&& other) noexcept : id_(other.id_) {}   // TODO: use std::exchange
    Handle(const Handle&) = delete;

    int id() const { return id_; }

private:
    int id_;
};

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(6, 14, "init-capture and std::exchange");

    tut::exercise("6.1", "fix the compile error");
    tut::fixed("the lambda owns the score: " + tut::str(exercise_6_1()));

    tut::exercise("6.2", "complete the code");
    Handle a(3);
    Handle b(std::move(a));
    bool ok = tut::check("b.id()", b.id(), 3);
    ok = tut::check("a.id() after the move", a.id(), -1) && ok;
    if (!ok)
        tut::hint("id_(std::exchange(other.id_, -1))");

    return tut::lesson_end(6, lastLesson);
}

} // namespace l06
