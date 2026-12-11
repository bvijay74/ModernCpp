// =============================================================================
// LESSON 4 [C++11]  noexcept moves, std::vector growth and emplace_back
// =============================================================================
// When a std::vector runs out of room it allocates a bigger block and
// transfers every element. It MOVES them only if the move constructor is
// noexcept (or the type can't be copied). Otherwise it COPIES them, because a
// move that throws halfway would leave both blocks broken, while a copy that
// throws leaves the old block intact (the "strong exception guarantee").
//
// So: mark move constructors and move assignments noexcept. The compiler
// generated ones are noexcept automatically when every member's are.
//
// push_back(T(args))   builds a temporary, then moves it into the vector
// emplace_back(args)   builds the element directly inside the vector
//
// YOUR TASKS
//   4.1, 4.2  complete the code
//
// Explanations and solutions: docs/Lesson04_NoexceptAndVector.md
// =============================================================================
#pragma once

#include <string>
#include <utility>
#include <vector>

#include "../Tracked.h"
#include "../Tutorial.h"

namespace l04 {

// -----------------------------------------------------------------------------
// EXERCISE 4.1  [complete the code]
// -----------------------------------------------------------------------------
// Note has a hand-written move constructor. When the vector grows it copies
// every Note instead of moving it. Fix the move constructor's declaration.
class Note {
public:
    explicit Note(const char* name) : sound_(name) {}
    Note(const Note& other) = default;
    Note(Note&& other) : sound_(std::move(other.sound_)) {}   // TODO

private:
    tut::Tracked sound_;
};

// -----------------------------------------------------------------------------
// EXERCISE 4.2  [complete the code]
// -----------------------------------------------------------------------------
// Each push_back builds a temporary Tracked and then moves it into the vector.
// Build the elements in place instead.
inline void fill(std::vector<tut::Tracked>& v)
{
    v.push_back(tut::Tracked("do"));   // TODO
    v.push_back(tut::Tracked("re"));   // TODO
    v.push_back(tut::Tracked("mi"));   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(4, 11, "noexcept moves, std::vector growth and emplace_back");

    tut::exercise("4.1", "complete the code");
    {
        std::vector<Note> melody;   // no reserve(): the vector grows several times
        const char* names[] = {"C", "D", "E", "F", "G", "A", "B"};
        tut::Tracked::reset();
        for (const char* n : names)
            melody.emplace_back(n);
        bool ok = tut::check("copies while the vector grew", tut::Tracked::copies(), 0);
        if (!ok)
            tut::hint("Note(Note&& other) noexcept : ...");
        else
            tut::note("Elements moved during growth: " + tut::str(tut::Tracked::moves()));
    }

    tut::exercise("4.2", "complete the code");
    {
        std::vector<tut::Tracked> scale;
        scale.reserve(3);   // no growth, so only push_back/emplace_back are measured
        tut::Tracked::reset();
        fill(scale);
        bool ok = tut::check("moves while filling", tut::Tracked::moves(), 0);
        ok = tut::check("copies while filling", tut::Tracked::copies(), 0) && ok;
        ok = tut::check("scale[2].name()", scale.size() == 3 ? scale[2].name() : std::string("?"), "mi") && ok;
        if (!ok)
            tut::hint("v.emplace_back(\"do\");");
    }

    return tut::lesson_end(4, lastLesson);
}

} // namespace l04
