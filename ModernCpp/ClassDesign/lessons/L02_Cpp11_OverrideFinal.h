// =============================================================================
// LESSON 2 [C++11]  override and final
// =============================================================================
// A derived class overrides a virtual function only if the signature matches
// EXACTLY - same parameters, same const. A tiny difference silently creates
// a NEW function instead, and calls through the base class still reach the
// base version. C++11 adds two context keywords:
//
//   std::string sound() const override;   // error if it doesn't override
//   class Piano final : public Instrument;  // no class may derive from Piano
//   void tune() final;                      // no derived class may override it
//
// Write `override` on every overriding function: the compiler then checks
// what you meant. (`virtual` is not needed on overrides.)
//
// YOUR TASKS
//   2.1, 2.3  fix the compile errors (the lesson builds only after both)
//   2.2       complete the code
//
// Explanations and solutions: docs/Lesson02_OverrideFinal.md
// =============================================================================
#pragma once

#include <string>

#include "../Tutorial.h"

namespace l02 {

struct Instrument {
    virtual ~Instrument() = default;
    virtual std::string sound() const { return "..."; }
    virtual std::string name() const { return "instrument"; }
};

// -----------------------------------------------------------------------------
// EXERCISE 2.1  [fix the compile error]
// -----------------------------------------------------------------------------
// Drum::sound() should override Instrument::sound(), and `override` says so.
// The compiler disagrees. Fix Drum::sound() (not the base class).
struct Drum : Instrument {
    std::string sound() override { return "boom"; }
};

// -----------------------------------------------------------------------------
// EXERCISE 2.2  [complete the code]
// -----------------------------------------------------------------------------
// Guitar::name() was meant to override Instrument::name(), but it doesn't:
// called through an Instrument&, the base version runs. Make it override -
// and add `override` so the compiler checks it from now on.
struct Guitar : Instrument {
    std::string name() { return "guitar"; }   // TODO
};

// -----------------------------------------------------------------------------
// EXERCISE 2.3  [fix the compile error]
// -----------------------------------------------------------------------------
// Piano is final by design. GrandPiano doesn't need anything from Piano -
// make it derive directly from Instrument instead.
struct Piano final : Instrument {
    std::string sound() const override { return "plink"; }
};

struct GrandPiano : Piano {
    std::string sound() const override { return "PLONK"; }
};

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(2, 11, "override and final");

    tut::exercise("2.1", "fix the compile error");
    Drum drum;
    const Instrument& as_drum = drum;
    tut::fixed("through an Instrument&, the drum says " + as_drum.sound());

    tut::exercise("2.2", "complete the code");
    Guitar guitar;
    const Instrument& as_guitar = guitar;
    if (!tut::check("as_guitar.name()", as_guitar.name(), "guitar"))
        tut::hint("std::string name() const override { ... }   - the base version is const");

    tut::exercise("2.3", "fix the compile error");
    GrandPiano grand;
    const Instrument& as_grand = grand;
    tut::fixed("the grand piano says " + as_grand.sound());

    return tut::lesson_end(2, lastLesson);
}

} // namespace l02
