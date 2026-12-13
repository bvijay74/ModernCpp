// =============================================================================
// LESSON 3 [C++17]  std::string_view and std::any
// =============================================================================
// std::string_view (in <string_view>) is a read-only VIEW of characters that
// live somewhere else: a pointer and a length. It never owns or copies.
//
//   void greet(std::string_view name);   // accepts std::string, "literals",
//                                        // and parts of strings - no copies
//   sv.substr(0, 5)       // another view, no allocation
//   sv.find(' ')          // position, or std::string_view::npos
//   sv.remove_prefix(n)   // shrinks the view
//
// Rules: the characters must outlive the view (never return a view of a local
// std::string), and a view is not necessarily null-terminated (don't pass
// sv.data() to C functions). Turning a view back into a std::string copies,
// so it must be written explicitly: std::string s(sv);
//
// std::any (in <any>) holds a value of ANY copyable type and remembers which:
//   std::any a = 42;
//   std::any_cast<int>(a)     // 42; throws std::bad_any_cast for a wrong type
//   std::any_cast<int>(&a)    // pointer to the int, or nullptr - no exception
// Prefer variant when the possible types are known in advance.
//
// YOUR TASKS
//   3.1       fix the compile error
//   3.2, 3.3  complete the code
//
// Explanations and solutions: docs/Lesson03_StringViewAny.md
// =============================================================================
#pragma once

#include <any>
#include <string>
#include <string_view>

#include "../Tutorial.h"

namespace l03 {

// -----------------------------------------------------------------------------
// EXERCISE 3.1  [fix the compile error]
// -----------------------------------------------------------------------------
// The player list keeps its own copy of the name, so it needs a std::string.
// Fix the declaration of copy.
inline std::string exercise_3_1(std::string_view name)
{
    std::string copy = name;
    return copy;
}

// -----------------------------------------------------------------------------
// EXERCISE 3.2  [complete the code]
// -----------------------------------------------------------------------------
// Return the first word of the text (everything before the first space, or
// the whole text if there is no space) - as a view, without copying.
inline std::string_view first_word(std::string_view text)
{
    return text;   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 3.3  [complete the code]
// -----------------------------------------------------------------------------
// Return the int held by the std::any, or -1 if it holds something else.
// Use the pointer form of std::any_cast, which doesn't throw.
inline int as_int(const std::any& value)
{
    (void)value;
    return -1;   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(3, 17, "std::string_view and std::any");

    tut::exercise("3.1", "fix the compile error");
    tut::fixed("copied the view into a std::string: " + exercise_3_1("Serena"));

    tut::exercise("3.2", "complete the code");
    bool ok = tut::check("first_word(\"hello world\")", std::string(first_word("hello world")), "hello");
    ok = tut::check("first_word(\"single\")", std::string(first_word("single")), "single") && ok;
    if (!ok)
        tut::hint("return text.substr(0, text.find(' '));   - npos means \"to the end\"");

    tut::exercise("3.3", "complete the code");
    ok = tut::check("as_int(std::any(42))", as_int(std::any(42)), 42);
    ok = tut::check("as_int(std::any(2.5))", as_int(std::any(2.5)), -1) && ok;
    if (!ok)
        tut::hint("if (const int* p = std::any_cast<int>(&value)) return *p; return -1;");

    return tut::lesson_end(3, lastLesson);
}

} // namespace l03
