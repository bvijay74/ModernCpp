// =============================================================================
// LESSON 7 [C++17]  capstone: let the types follow the data
// =============================================================================
// Type deduction keeps code short without losing type safety: the compiler
// works out the types, and you name the values.
//
//   7.1  Sports       a team's league points from a results string
//   7.2  Music        the highest note in a table of frequencies
//   7.3  Mathematics  an average that works for ints and doubles
//
// YOUR TASKS: complete all three.
//
// Explanations and solutions: docs/Lesson07_Capstone.md
// =============================================================================
#pragma once

#include <map>
#include <string>
#include <tuple>
#include <vector>

#include "../Tutorial.h"

namespace l07 {

// -----------------------------------------------------------------------------
// EXERCISE 7.1  [complete the code]  Sports: league points
// -----------------------------------------------------------------------------
// tally("WWDLW") counts wins, draws and losses. A win is worth 3 points, a
// draw 1, a loss 0. Unpack the tuple with a structured binding and return the
// points.
inline std::tuple<int, int, int> tally(const std::string& results)
{
    int wins = 0, draws = 0, losses = 0;
    for (char r : results) {
        if (r == 'W')
            ++wins;
        else if (r == 'D')
            ++draws;
        else
            ++losses;
    }
    return {wins, draws, losses};
}

inline int league_points(const std::string& results)
{
    (void)results;
    return 0;   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 7.2  [complete the code]  Music: the highest note
// -----------------------------------------------------------------------------
// Return the name of the note with the highest frequency.
inline std::string highest_note(const std::map<std::string, double>& notes)
{
    (void)notes;
    return "?";   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 7.3  [complete the code]  Mathematics: an average for any numbers
// -----------------------------------------------------------------------------
// average() should return a double for any element type: average of {1, 2}
// is 1.5, not 1. It currently returns the first element.
template <typename T>
auto average(const std::vector<T>& values)
{
    return values.empty() ? T{} : values[0];   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(7, 17, "capstone: let the types follow the data");

    tut::exercise("7.1", "Sports: league points");
    bool ok = tut::check("league_points(\"WWDLW\")", league_points("WWDLW"), 10);
    ok = tut::check("league_points(\"DDL\")", league_points("DDL"), 2) && ok;
    if (!ok)
        tut::hint("auto [wins, draws, losses] = tally(results); return 3 * wins + draws;");

    tut::exercise("7.2", "Music: the highest note");
    std::map<std::string, double> notes = {{"A4", 440.0}, {"C5", 523.25}, {"E4", 329.63}};
    if (!tut::check("highest_note(notes)", highest_note(notes), "C5"))
        tut::hint("for (const auto& [name, hz] : notes) ...  keep the name with the largest hz");

    tut::exercise("7.3", "Mathematics: an average for any numbers");
    ok = tut::check_near("average<int>({1, 2})", average(std::vector<int>{1, 2}), 1.5);
    ok = tut::check_near("average<double>({0.5, 1.0, 1.5})", average(std::vector<double>{0.5, 1.0, 1.5}), 1.0) && ok;
    if (!ok)
        tut::hint("double sum = 0; for (const auto& v : values) sum += v; return values.empty() ? 0.0 : sum / values.size();");

    return tut::lesson_end(7, lastLesson);
}

} // namespace l07
