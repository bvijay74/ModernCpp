// =============================================================================
// LESSON 6 [C++20]  designated initialisers and using enum
// =============================================================================
// DESIGNATED INITIALISERS name the members of an aggregate (a struct without
// constructors) when you initialise it:
//
//   struct Window { std::string title = "Untitled"; int width = 800;
//                   int height = 600; bool fullscreen = false; };
//   Window w{.title = "Game", .fullscreen = true};   // width, height: defaults
//
// Rules (stricter than C, where this comes from):
//   * only for AGGREGATES: no user-declared constructors, all members public;
//   * the members must appear in DECLARATION order (GCC: error, Clang: warning);
//   * each member at most once, and no mixing with unnamed values;
//   * members you leave out get their default member initialiser (or are
//     value-initialised: 0, false, empty).
//
// USING ENUM brings the enumerators of an enum class into scope - handy in a
// switch that would otherwise repeat the enum's name on every line:
//   switch (s) { using enum Suit; case Clubs: ... case Hearts: ... }
//
// YOUR TASKS
//   6.1  fix the compile error
//   6.2  complete the code
//
// Explanations and solutions: docs/Lesson06_DesignatedInit.md
// =============================================================================
#pragma once

#include <string>

#include "../Tutorial.h"

namespace l06 {

struct Window {
    std::string title = "Untitled";
    int width = 800;
    int height = 600;
    bool fullscreen = false;
};

// -----------------------------------------------------------------------------
// EXERCISE 6.1  [fix the compile error]
// -----------------------------------------------------------------------------
// Camera's constructor only sets default values - but because of it, Camera
// is not an aggregate, and designated initialisers don't work. Replace the
// constructor with default member initialisers (zoom 1.0, angle 0).
struct Camera {
    Camera() : zoom(1.0), angle(0) {}

    double zoom;
    int angle;
};

inline std::string exercise_6_1()
{
    Camera close_up{.zoom = 2.5};
    return "zoom " + tut::str(close_up.zoom) + ", angle " + tut::str(close_up.angle);
}

// -----------------------------------------------------------------------------
// EXERCISE 6.2  [complete the code]
// -----------------------------------------------------------------------------
// Return the settings for the game: the title "Game", full screen, and the
// default width and height. Use designated initialisers.
inline Window game_window()
{
    return Window{};   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(6, 20, "designated initialisers and using enum");

    tut::exercise("6.1", "fix the compile error");
    tut::fixed("the close-up camera: " + exercise_6_1());

    tut::exercise("6.2", "complete the code");
    Window game = game_window();
    bool ok = tut::check("game.title", game.title, "Game");
    ok = tut::check("game.fullscreen", game.fullscreen ? "true" : "false", "true") && ok;
    ok = tut::check("game.width (the default)", game.width, 800) && ok;
    if (!ok)
        tut::hint("return Window{.title = \"Game\", .fullscreen = true};");

    return tut::lesson_end(6, lastLesson);
}

} // namespace l06
