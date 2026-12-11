// =============================================================================
// LESSON 8 [C++20]  constraining forwarding constructors, pack init-capture
// =============================================================================
// THE GREEDY FORWARDING CONSTRUCTOR
//     template <typename T> explicit Wrapper(T&& x);
// accepts ANY argument - including a non-const Wrapper lvalue. For
//     Wrapper copy(original);      // original is a non-const lvalue
// the template (T = Wrapper&) is a better match than the copy constructor
// Wrapper(const Wrapper&), which needs a const conversion. The template is
// chosen and then fails to compile, or silently does the wrong thing.
// C++20 fix: a requires-clause (concepts) that limits what T can be.
// (Before C++20: std::enable_if.)
//
// PACK INIT-CAPTURE (C++20)
// C++14 init-capture works for one variable; C++20 also allows a whole pack:
//     [...args = std::forward<Args>(args)] { ... }
// so a lambda can MOVE all its arguments in instead of copying them.
//
// YOUR TASKS
//   8.1  fix the compile error
//   8.2  complete the code
//
// Explanations and solutions: docs/Lesson08_ConstrainedForwarding.md
// =============================================================================
#pragma once

#include <concepts>
#include <string>
#include <utility>

#include "../Tracked.h"
#include "../Tutorial.h"

namespace l08 {

// -----------------------------------------------------------------------------
// EXERCISE 8.1  [fix the compile error]
// -----------------------------------------------------------------------------
// Copying a non-const Wrapper picks the forwarding constructor, which then
// tries to build a Tracked from a Wrapper. Add a requires-clause so the
// template only accepts arguments a Tracked can be built from:
//     requires std::constructible_from<tut::Tracked, T>
class Wrapper {
public:
    template <typename T>   // <- the requires-clause goes on the next line
    explicit Wrapper(T&& x) : item_(std::forward<T>(x))
    {
    }

    const tut::Tracked& item() const { return item_; }

private:
    tut::Tracked item_;
};

// -----------------------------------------------------------------------------
// EXERCISE 8.2  [complete the code]
// -----------------------------------------------------------------------------
// later() packs its arguments into a lambda to be called later.
// The capture [args...] COPIES every argument. Move them in instead.
inline std::string join(const tut::Tracked& a, const tut::Tracked& b) { return a.name() + " + " + b.name(); }

template <typename... Args>
auto later(Args&&... args)
{
    return [args...] { return join(args...); };   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(8, 20, "constraining forwarding constructors, pack init-capture");

    tut::exercise("8.1", "fix the compile error");
    Wrapper original(tut::Tracked("bass"));
    Wrapper copy(original);   // must use the copy constructor
    tut::fixed("Wrapper copy(original) used the copy constructor: " + tut::str(copy.item().name()));

    tut::exercise("8.2", "complete the code");
    tut::Tracked::reset();
    auto task = later(tut::Tracked("guitar"), tut::Tracked("drums"));
    bool ok = tut::check("copies while packing the lambda", tut::Tracked::copies(), 0);
    ok = tut::check("task()", task(), "guitar + drums") && ok;
    if (!ok)
        tut::hint("[...args = std::forward<Args>(args)] { ... }");

    return tut::lesson_end(8, lastLesson);
}

} // namespace l08
