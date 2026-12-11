// =============================================================================
// LESSON 5 [C++17]  shared_ptr to arrays
// =============================================================================
// Until C++17, std::shared_ptr<int> holding `new int[3]` was a classic bug:
// the default deleter calls `delete`, not `delete[]` (undefined behaviour),
// and there is no operator[].
//
//   C++17  std::shared_ptr<int[]> p(new int[3]);   // delete[], and p[i] works
//   C++20  auto q = std::make_shared<int[]>(3);    // one allocation, zeroed
//          auto r = std::make_shared<double[]>(n, 0.5);   // all elements 0.5
//
// Often a std::vector (or std::shared_ptr<std::vector<T>>) is simpler;
// shared arrays are for code that needs exactly a shared block of memory.
//
// YOUR TASKS
//   5.1  fix the compile error
//   5.2  complete the code (needs C++20)
//
// Explanations and solutions: docs/Lesson05_SharedArrays.md
// =============================================================================
#pragma once

#include <cstddef>
#include <memory>

#include "../Tutorial.h"

#if defined(__cpp_lib_shared_ptr_arrays) && __cpp_lib_shared_ptr_arrays >= 201707L
#define L05_MAKE_SHARED_ARRAYS 1
#else
#define L05_MAKE_SHARED_ARRAYS 0
#endif

namespace l05 {

// -----------------------------------------------------------------------------
// EXERCISE 5.1  [fix the compile error]
// -----------------------------------------------------------------------------
// scores owns an array of three ints. Fix its type (the error is about
// operator[], but the type is wrong in a second way too: think delete[]).
inline int exercise_5_1()
{
    std::shared_ptr<int> scores(new int[3]{15, 30, 40});
    return scores[2];
}

#if L05_MAKE_SHARED_ARRAYS
// -----------------------------------------------------------------------------
// EXERCISE 5.2  [complete the code]
// -----------------------------------------------------------------------------
// Return a shared array of n doubles, every element 0.5 - with one call to
// std::make_shared.
inline std::shared_ptr<double[]> make_levels(std::size_t n)
{
    (void)n;
    return nullptr;   // TODO
}
#endif

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(5, 17, "shared_ptr to arrays");

    tut::exercise("5.1", "fix the compile error");
    tut::fixed("scores[2] = " + tut::str(exercise_5_1()) + ", and the array is freed with delete[]");

    tut::exercise("5.2", "complete the code");
#if L05_MAKE_SHARED_ARRAYS
    {
        std::shared_ptr<double[]> levels = make_levels(4);
        bool ok = tut::check("make_levels(4)", levels ? "an array" : "nullptr", "an array");
        if (levels) {
            ok = tut::check_near("levels[0]", levels[0], 0.5) && ok;
            ok = tut::check_near("levels[3]", levels[3], 0.5) && ok;
        }
        if (!ok)
            tut::hint("return std::make_shared<double[]>(n, 0.5);");
    }
#else
    tut::note(std::string(tut::YELLOW) + "Not available: needs C++20 std::make_shared for arrays" + tut::RESET);
#endif

    return tut::lesson_end(5, lastLesson);
}

} // namespace l05
