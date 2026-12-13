// =============================================================================
// LESSON 7 [C++20]  capstone: classes that say what they mean
// =============================================================================
// Each modern class feature replaces a convention with something the compiler
// checks: override instead of "I hope the signature matches", enum class
// instead of int codes, <=> instead of six hand-written operators.
//
//   7.1  Sports     points for a win, different in each sport (override)
//   7.2  Music      sorting notes by octave and pitch (<=>)
//   7.3  Economics  adding up prices in one currency (enum class)
//
// YOUR TASKS: complete all three.
//
// Explanations and solutions: docs/Lesson07_Capstone.md
// =============================================================================
#pragma once

#include <algorithm>
#include <compare>
#include <memory>
#include <vector>

#include "../Tutorial.h"

namespace l07 {

// -----------------------------------------------------------------------------
// EXERCISE 7.1  [complete the code]  Sports: points for a win
// -----------------------------------------------------------------------------
// By default a win is worth 2 points. In football it is worth 3: give Football
// an override of points_for_win().
struct Sport {
    virtual ~Sport() = default;
    virtual int points_for_win() const { return 2; }
};

struct Basketball : Sport {};

struct Football : Sport {
    // TODO
};

// -----------------------------------------------------------------------------
// EXERCISE 7.2  [complete the code]  Music: sorting notes
// -----------------------------------------------------------------------------
// A note is an octave and a semitone within it (0 = C ... 11 = B). Notes are
// ordered by octave first, then semitone. The hand-written operator< only
// looks at the semitone. Replace it with a defaulted <=>.
struct Note {
    int octave;
    int semitone;

    bool operator<(const Note& other) const { return semitone < other.semitone; }   // TODO
};

// -----------------------------------------------------------------------------
// EXERCISE 7.3  [complete the code]  Economics: one currency
// -----------------------------------------------------------------------------
// Return the sum of the prices in the given currency; prices in other
// currencies are skipped.
enum class Currency { EUR, USD, INR };

struct Price {
    Currency currency;
    long cents;
};

inline long total_in(const std::vector<Price>& prices, Currency currency)
{
    (void)prices;
    (void)currency;
    return 0;   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(7, 20, "capstone: classes that say what they mean");

    tut::exercise("7.1", "Sports: points for a win");
    std::vector<std::unique_ptr<Sport>> season;
    season.push_back(std::make_unique<Football>());
    season.push_back(std::make_unique<Basketball>());
    season.push_back(std::make_unique<Football>());
    int points = 0;
    for (const auto& sport : season)
        points += sport->points_for_win();
    if (!tut::check("points for 2 football and 1 basketball wins", points, 8))
        tut::hint("int points_for_win() const override { return 3; }");

    tut::exercise("7.2", "Music: sorting notes");
    std::vector<Note> melody = {{5, 0}, {4, 9}, {4, 4}, {5, 2}};
    std::sort(melody.begin(), melody.end());
    bool ok = tut::check("lowest note (octave 4, semitone 4)", melody[0].octave * 100 + melody[0].semitone, 404);
    ok = tut::check("highest note (octave 5, semitone 2)", melody[3].octave * 100 + melody[3].semitone, 502) && ok;
    if (!ok)
        tut::hint("auto operator<=>(const Note&) const = default;");

    tut::exercise("7.3", "Economics: one currency");
    std::vector<Price> basket = {{Currency::EUR, 1250}, {Currency::USD, 999}, {Currency::EUR, 300}};
    ok = tut::check("total_in(basket, Currency::EUR)", static_cast<int>(total_in(basket, Currency::EUR)), 1550);
    ok = tut::check("total_in(basket, Currency::INR)", static_cast<int>(total_in(basket, Currency::INR)), 0) && ok;
    if (!ok)
        tut::hint("for (const Price& p : prices) if (p.currency == currency) sum += p.cents;");

    return tut::lesson_end(7, lastLesson);
}

} // namespace l07
