// =============================================================================
// LESSON 7 [C++17]  capstone: passing behaviour around
// =============================================================================
// Lambdas let you hand a piece of behaviour to code that calls it later:
// a formula to evaluate, a rule to sort by, a reaction to an event.
//
//   7.1  Mathematics  numerical integration of a function given as a lambda
//   7.2  Sports       a tennis scoreboard that notifies its listeners
//   7.3  Music        sorting a playlist by two keys
//
// YOUR TASKS: complete all three.
//
// Explanations and solutions: docs/Lesson07_Capstone.md
// =============================================================================
#pragma once

#include <algorithm>
#include <functional>
#include <map>
#include <string>
#include <vector>

#include "../Tutorial.h"

namespace l07 {

// -----------------------------------------------------------------------------
// EXERCISE 7.1  [complete the code]  Mathematics: integration
// -----------------------------------------------------------------------------
// integrate() approximates the area under f between a and b (the trapezoid
// rule). It accepts any callable. Pass it lambdas for
//     f(x) = x * x            on [0, 1]  (exact area: 1/3)
//     f(x) = slope * x        on [0, 2]  with slope captured (exact: 2 * slope)
template <typename F>
double integrate(F f, double a, double b, int steps = 1000)
{
    const double h = (b - a) / steps;
    double area = (f(a) + f(b)) / 2;
    for (int i = 1; i < steps; ++i)
        area += f(a + i * h);
    return area * h;
}

inline double area_of_square_curve()
{
    return integrate([](double x) { return 0 * x; }, 0.0, 1.0);   // TODO
}

inline double area_of_line(double slope)
{
    (void)slope;
    return integrate([](double x) { return 0 * x; }, 0.0, 2.0);   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 7.2  [complete the code]  Sports: a scoreboard with listeners
// -----------------------------------------------------------------------------
// The scoreboard calls every listener with the winner of each point.
// Subscribe a lambda that counts the points per player in `points`.
class Scoreboard {
public:
    using Listener = std::function<void(const std::string& winner)>;

    void subscribe(Listener listener) { listeners_.push_back(std::move(listener)); }

    void point_won_by(const std::string& player)
    {
        for (const Listener& listener : listeners_)
            listener(player);
    }

private:
    std::vector<Listener> listeners_;
};

inline void count_points(Scoreboard& board, std::map<std::string, int>& points)
{
    // TODO: board.subscribe(...) a lambda that adds 1 to points[winner]
    (void)board;
    (void)points;
}

// -----------------------------------------------------------------------------
// EXERCISE 7.3  [complete the code]  Music: sorting a playlist
// -----------------------------------------------------------------------------
// Sort by artist (A to Z); songs by the same artist: shortest first.
struct Song {
    std::string artist;
    std::string title;
    int seconds;
};

inline void sort_playlist(std::vector<Song>& playlist)
{
    std::sort(playlist.begin(), playlist.end(),
              [](const Song& a, const Song& b) { return a.title < b.title; });   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(7, 17, "capstone: passing behaviour around");

    tut::exercise("7.1", "Mathematics: integration");
    bool ok = tut::check_near("area under x*x on [0, 1]", area_of_square_curve(), 1.0 / 3, 1e-5);
    ok = tut::check_near("area under 3x on [0, 2]", area_of_line(3.0), 6.0, 1e-9) && ok;
    if (!ok)
        tut::hint("[](double x) { return x * x; }   and   [slope](double x) { return slope * x; }");

    tut::exercise("7.2", "Sports: a scoreboard with listeners");
    Scoreboard board;
    std::map<std::string, int> points;
    count_points(board, points);
    board.point_won_by("Serena");
    board.point_won_by("Venus");
    board.point_won_by("Serena");
    ok = tut::check("points[\"Serena\"]", points["Serena"], 2);
    ok = tut::check("points[\"Venus\"]", points["Venus"], 1) && ok;
    if (!ok)
        tut::hint("board.subscribe([&points](const std::string& winner) { ++points[winner]; });");

    tut::exercise("7.3", "Music: sorting a playlist");
    std::vector<Song> playlist = {
        {"Queen", "Bohemian Rhapsody", 354},
        {"ABBA", "Waterloo", 166},
        {"Queen", "Radio Ga Ga", 343},
        {"ABBA", "Dancing Queen", 230},
    };
    sort_playlist(playlist);
    ok = tut::check("1st", playlist[0].title, "Waterloo");
    ok = tut::check("2nd", playlist[1].title, "Dancing Queen") && ok;
    ok = tut::check("3rd", playlist[2].title, "Radio Ga Ga") && ok;
    if (!ok)
        tut::hint("if (a.artist != b.artist) return a.artist < b.artist; return a.seconds < b.seconds;");

    return tut::lesson_end(7, lastLesson);
}

} // namespace l07
