// =============================================================================
// LESSON 9 [C++23]  std::move_only_function and deducing this
// =============================================================================
// std::function requires the callable it stores to be COPYABLE. A lambda that
// owns a unique_ptr is move-only, so it can't go into a std::function.
// C++23 std::move_only_function (in <functional>) stores move-only callables.
//
// DEDUCING THIS (explicit object parameter)
//     template <typename Self> auto get(this Self&& self);
// The object the function is called on becomes an ordinary (forwarding)
// parameter. One function can then MOVE out of the object when it is called
// on an rvalue (Box{}.get(), std::move(box).get()) and copy otherwise -
// where C++11 needed two overloads: get() & and get() &&.
//
// Also C++23: `return x;` moves in more cases (P2266, "simpler implicit move"),
// e.g. when x is an rvalue-reference parameter.
//
// YOUR TASKS
//   9.1  fix the compile error
//   9.2  complete the code
//
// Explanations and solutions: docs/Lesson09_MoveOnlyFunction.md
// =============================================================================
#pragma once

#include <functional>
#include <memory>
#include <utility>

#include "../Tracked.h"
#include "../Tutorial.h"

#if defined(__cpp_lib_move_only_function) && __cpp_lib_move_only_function >= 202110L
#define L09_MOVE_ONLY_FUNCTION 1
#else
#define L09_MOVE_ONLY_FUNCTION 0
#endif

// Clang 18 supports deducing this but doesn't define the feature-test macro.
#if (defined(__cpp_explicit_this_parameter) && __cpp_explicit_this_parameter >= 202110L) || \
    (defined(__clang__) && __clang_major__ >= 18 && TUTORIAL_CPLUSPLUS > 202002L)
#define L09_DEDUCING_THIS 1
#else
#define L09_DEDUCING_THIS 0
#endif

namespace l09 {

#if L09_MOVE_ONLY_FUNCTION
// -----------------------------------------------------------------------------
// EXERCISE 9.1  [fix the compile error]
// -----------------------------------------------------------------------------
// The callback owns its data through a unique_ptr, so it can't be copied -
// and std::function insists on copyable callables. Fix the declaration of
// on_point (the type only).
inline int exercise_9_1()
{
    std::function<int()> on_point = [score = std::make_unique<int>(30)] { return *score; };
    return on_point();
}
#endif

#if L09_DEDUCING_THIS
// -----------------------------------------------------------------------------
// EXERCISE 9.2  [complete the code]
// -----------------------------------------------------------------------------
// get() returns the item. Called on an lvalue Box it must copy (the box keeps
// its item); called on an rvalue Box it should MOVE the item out.
struct Box {
    tut::Tracked item{"trophy"};

    template <typename Self>
    tut::Tracked get(this Self&& self)
    {
        return self.item;   // TODO
    }
};
#endif

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
#if L09_MOVE_ONLY_FUNCTION || L09_DEDUCING_THIS
    tut::lesson_start(9, 23, "std::move_only_function and deducing this");

    tut::exercise("9.1", "fix the compile error");
#if L09_MOVE_ONLY_FUNCTION
    tut::fixed("a move-only lambda stored in a function wrapper returned " + tut::str(exercise_9_1()));
#else
    tut::note(std::string(tut::YELLOW) + "Not available: the library has no std::move_only_function" + tut::RESET);
#endif

    tut::exercise("9.2", "complete the code");
#if L09_DEDUCING_THIS
    Box box;
    tut::Tracked::reset();
    tut::Tracked a = box.get();
    bool ok = tut::check("box.get(): copies", tut::Tracked::copies(), 1);
    tut::Tracked::reset();
    tut::Tracked b = Box{}.get();
    ok = tut::check("Box{}.get(): copies", tut::Tracked::copies(), 0) && ok;
    ok = tut::check("box still has its item", box.item.name(), "trophy") && ok;
    if (!ok)
        tut::hint("return std::forward<Self>(self).item;");
#else
    tut::note(std::string(tut::YELLOW) + "Not available: the compiler doesn't support deducing this" + tut::RESET);
#endif

    return tut::lesson_end(9, lastLesson);
#else
    (void)lastLesson;
    return tut::unavailable(9, 23, "std::move_only_function and deducing this",
                            "needs std::move_only_function or deducing this");
#endif
}

} // namespace l09
