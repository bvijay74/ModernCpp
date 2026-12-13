// =============================================================================
// LESSON 1 [C++17]  std::optional: a value, or nothing
// =============================================================================
// std::optional<T> (in <optional>) holds either a T or nothing. It replaces
// "magic" values such as -1, "" or nullptr that mean "no result":
//
//   std::optional<int> find_age(const std::string& name);
//   return 36;               // an optional holding 36
//   return std::nullopt;     // an empty optional
//
//   if (auto age = find_age("Ana"))    // true if it holds a value
//       use(*age);                     // *age: the value (only if present!)
//   int a = find_age("Zoe").value_or(0);   // the value, or 0 if empty
//   find_age("Zoe").value()                // throws std::bad_optional_access if empty
//
// An optional<T> is NOT a T: it doesn't convert to int implicitly. You must
// say what to do when it is empty.
//
// YOUR TASKS
//   1.1       fix the compile error
//   1.2, 1.3  complete the code
//
// Explanations and solutions: docs/Lesson01_Optional.md
// =============================================================================
#pragma once

#include <map>
#include <optional>
#include <string>

#include "../Tutorial.h"

namespace l01 {

using Ages = std::map<std::string, int>;

// -----------------------------------------------------------------------------
// EXERCISE 1.2  [complete the code]
// -----------------------------------------------------------------------------
// find_age() returns the player's age - or NOTHING if the player isn't in
// the map. Right now a missing player gets the age 0.
inline std::optional<int> find_age(const Ages& ages, const std::string& name)
{
    auto it = ages.find(name);
    if (it == ages.end())
        return 0;   // TODO
    return it->second;
}

// -----------------------------------------------------------------------------
// EXERCISE 1.1  [fix the compile error]
// -----------------------------------------------------------------------------
// age should be Zoe's age, or 0 if she isn't in the map. An optional doesn't
// turn into an int by itself. Fix the initialisation of age.
inline int exercise_1_1(const Ages& ages)
{
    int age = find_age(ages, "Zoe");
    return age;
}

// -----------------------------------------------------------------------------
// EXERCISE 1.3  [complete the code]
// -----------------------------------------------------------------------------
// describe() returns "score 30" when there is a score, and "no score" when
// the optional is empty.
inline std::string describe(const std::optional<int>& score)
{
    (void)score;
    return "?";   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(1, 17, "std::optional: a value, or nothing");
    Ages ages = {{"Ana", 36}, {"Ben", 29}};

    tut::exercise("1.1", "fix the compile error");
    tut::fixed("Zoe's age, or 0 if unknown: " + tut::str(exercise_1_1(ages)));

    tut::exercise("1.2", "complete the code");
    bool ok = tut::check("find_age(ages, \"Ana\")", find_age(ages, "Ana").value_or(-1), 36);
    ok = tut::check("find_age(ages, \"Zoe\").has_value()", find_age(ages, "Zoe").has_value() ? "true" : "false", "false") && ok;
    if (!ok)
        tut::hint("return std::nullopt;");

    tut::exercise("1.3", "complete the code");
    ok = tut::check("describe(30)", describe(30), "score 30");
    ok = tut::check("describe(std::nullopt)", describe(std::nullopt), "no score") && ok;
    if (!ok)
        tut::hint("if (score) return \"score \" + std::to_string(*score); return \"no score\";");

    return tut::lesson_end(1, lastLesson);
}

} // namespace l01
