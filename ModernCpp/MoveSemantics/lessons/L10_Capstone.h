// =============================================================================
// LESSON 10 [C++11]  capstone: moving big data instead of copying it
// =============================================================================
// Three small, independent programs. In each one, big data should change
// owners without being copied. How can the program tell? A std::vector that
// is moved keeps its memory: data() still points to the same block. A copy
// gets a new block.
//
//   10.1  Music        an audio processing chain
//   10.2  Games        handing items between two players' inventories
//   10.3  Mathematics  swapping two large matrices
//
// It uses: std::move (lesson 3), pass-by-value sink parameters (lesson 3),
// move-only types (lesson 3), and move-friendly std::swap.
//
// YOUR TASKS: complete all three.
//
// Explanations and solutions: docs/Lesson10_Capstone.md
// =============================================================================
#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "../Tutorial.h"

namespace l10 {

// -----------------------------------------------------------------------------
// EXERCISE 10.1  [complete the code]  Music: an audio processing chain
// -----------------------------------------------------------------------------
// Each stage takes the samples BY VALUE, changes them and returns them.
// That costs nothing when the caller passes an rvalue: the vector's memory
// flows from stage to stage. Passing the named `recording` copies it.
// Hand the recording to the chain without a copy (it isn't needed afterwards).
using Samples = std::vector<float>;

inline Samples amplify(Samples s, float gain)
{
    for (float& x : s)
        x *= gain;
    return s;
}

inline Samples clip(Samples s, float limit)
{
    for (float& x : s)
        x = x > limit ? limit : (x < -limit ? -limit : x);
    return s;
}

inline Samples master(Samples& recording)
{
    return clip(amplify(recording, 4.0f), 1.0f);   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 10.2  [complete the code]  Games: trading an item
// -----------------------------------------------------------------------------
// Items are owned through unique_ptr. give() hands the item at `index` from
// one inventory to the end of the other: the same Item object, now owned by
// `to`, and removed from `from`.
struct Item {
    std::string name;
    int power;
};

using Inventory = std::vector<std::unique_ptr<Item>>;

inline void give(Inventory& from, Inventory& to, std::size_t index)
{
    // TODO: move from[index] to the end of `to`, then erase it from `from`
    (void)from;
    (void)to;
    (void)index;
}

// -----------------------------------------------------------------------------
// EXERCISE 10.3  [complete the code]  Mathematics: swapping two matrices
// -----------------------------------------------------------------------------
// swap_matrices() exchanges two 100 x 100 matrices. It copies 30,000 numbers.
// Rewrite it with three moves (or simply std::swap, which moves).
struct Matrix {
    std::size_t rows;
    std::size_t cols;
    std::vector<double> cells;
};

inline void swap_matrices(Matrix& a, Matrix& b)
{
    Matrix tmp = a;   // TODO
    a = b;            // TODO
    b = tmp;          // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(10, 11, "capstone: moving big data instead of copying it");

    tut::exercise("10.1", "Music: an audio processing chain");
    {
        Samples recording = {0.1f, -0.2f, 0.3f, -0.4f};
        recording.resize(48000, 0.05f);   // one second at 48 kHz
        const float* memory = recording.data();
        Samples out = master(recording);
        bool ok = tut::check("output uses the recording's memory", out.data() == memory ? "yes" : "no", "yes");
        ok = tut::check_near("out[0]", out.empty() ? 0.0 : out[0], 0.4, 1e-6) && ok;
        ok = tut::check_near("out[3] (clipped)", out.size() < 4 ? 0.0 : out[3], -1.0, 1e-6) && ok;
        if (!ok)
            tut::hint("clip(amplify(std::move(recording), 4.0f), 1.0f)");
    }

    tut::exercise("10.2", "Games: trading an item");
    {
        Inventory alice;
        Inventory bob;
        alice.push_back(std::unique_ptr<Item>(new Item{"shield", 5}));
        alice.push_back(std::unique_ptr<Item>(new Item{"sword", 9}));
        const Item* sword = alice[1].get();
        give(alice, bob, 1);
        bool ok = tut::check("alice's items", int(alice.size()), 1);
        ok = tut::check("bob's items", int(bob.size()), 1) && ok;
        ok = tut::check("bob holds the same sword object", !bob.empty() && bob[0].get() == sword ? "yes" : "no", "yes") && ok;
        if (!ok)
            tut::hint("to.push_back(std::move(from[index])); from.erase(from.begin() + index);");
    }

    tut::exercise("10.3", "Mathematics: swapping two matrices");
    {
        Matrix a{100, 100, std::vector<double>(100 * 100, 1.0)};
        Matrix b{100, 100, std::vector<double>(100 * 100, 2.0)};
        const double* memA = a.cells.data();
        const double* memB = b.cells.data();
        swap_matrices(a, b);
        bool ok = tut::check_near("a.cells[0]", a.cells[0], 2.0);
        ok = tut::check_near("b.cells[0]", b.cells[0], 1.0) && ok;
        ok = tut::check("a now owns b's memory", a.cells.data() == memB ? "yes" : "no", "yes") && ok;
        ok = tut::check("b now owns a's memory", b.cells.data() == memA ? "yes" : "no", "yes") && ok;
        if (!ok)
            tut::hint("Matrix tmp = std::move(a); a = std::move(b); b = std::move(tmp);  - or std::swap(a, b);");
    }

    return tut::lesson_end(10, lastLesson);
}

} // namespace l10
