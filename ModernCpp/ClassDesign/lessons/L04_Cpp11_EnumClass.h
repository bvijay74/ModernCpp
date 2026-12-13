// =============================================================================
// LESSON 4 [C++11]  enum class: scoped, strongly typed enumerations
// =============================================================================
// An old-style (unscoped) enum has two problems:
//   * its names leak into the surrounding scope: two enums can't both have
//     a Red;
//   * it converts silently to int: Color::Red == 0, Red + 1, Red < Club ...
//
// enum class fixes both:
//   enum class Light { Red, Yellow, Green };
//   Light l = Light::Red;            // the name must be qualified
//   int n = static_cast<int>(l);     // converting to int must be explicit
//
// The underlying type can be chosen:  enum class Suit : char { ... };
// (an enum class uses int by default).
//
// YOUR TASKS
//   4.1, 4.2  fix the compile errors (the lesson builds only after both)
//   4.3       complete the code
//
// Explanations and solutions: docs/Lesson04_EnumClass.md
// =============================================================================
#pragma once

#include <string>

#include "../Tutorial.h"

namespace l04 {

// -----------------------------------------------------------------------------
// EXERCISE 4.1  [fix the compile error]
// -----------------------------------------------------------------------------
// Two unscoped enums both declare Red - a clash. Make both of them scoped.
// (The code below already writes Light::Red and Card::Red.)
enum Light { Red, Yellow, Green };
enum Card { Red, Black };

inline std::string exercise_4_1()
{
    Light stop = Light::Red;
    Card hearts = Card::Red;
    return (stop == Light::Red && hearts == Card::Red) ? "both Reds can coexist" : "?";
}

// -----------------------------------------------------------------------------
// EXERCISE 4.2  [fix the compile error]
// -----------------------------------------------------------------------------
// The level is stored in a file as a number. An enum class doesn't convert to
// int by itself. Fix the initialisation of code.
enum class Level { Easy = 1, Medium = 2, Hard = 3 };

inline int exercise_4_2()
{
    Level chosen = Level::Hard;
    int code = chosen;
    return code;
}

// -----------------------------------------------------------------------------
// EXERCISE 4.3  [complete the code]
// -----------------------------------------------------------------------------
// Return the name of the suit: "clubs", "diamonds", "hearts" or "spades".
enum class Suit : char { Clubs, Diamonds, Hearts, Spades };

inline std::string suit_name(Suit suit)
{
    (void)suit;
    return "?";   // TODO: a switch over the enumerators
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(4, 11, "enum class: scoped, strongly typed enumerations");

    tut::exercise("4.1", "fix the compile error");
    tut::fixed(exercise_4_1());

    tut::exercise("4.2", "fix the compile error");
    tut::fixed("Level::Hard stored as " + tut::str(exercise_4_2()));

    tut::exercise("4.3", "complete the code");
    bool ok = tut::check("suit_name(Suit::Hearts)", suit_name(Suit::Hearts), "hearts");
    ok = tut::check("suit_name(Suit::Spades)", suit_name(Suit::Spades), "spades") && ok;
    if (!ok)
        tut::hint("switch (suit) { case Suit::Clubs: return \"clubs\"; ... }");

    return tut::lesson_end(4, lastLesson);
}

} // namespace l04
