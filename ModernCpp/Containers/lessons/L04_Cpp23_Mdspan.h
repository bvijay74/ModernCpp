// =============================================================================
// LESSON 4 [C++23]  std::mdspan: a multi-dimensional view of flat data
// =============================================================================
// Matrices, images and grids are usually stored in ONE flat block of memory
// (a std::vector), and the program computes row * cols + col by hand.
// std::mdspan (in <mdspan>) is a non-owning VIEW that does that arithmetic:
//
//   std::vector<double> data(3 * 4);
//   std::mdspan grid(data.data(), 3, 4);   // 3 rows, 4 columns
//   grid[1, 2] = 7.0;                      // row 1, column 2
//   grid.extent(0), grid.extent(1)         // 3 and 4
//
// grid[1, 2] uses C++23's multidimensional subscript operator: operator[]
// with several arguments. mdspan doesn't own or copy the data - like
// std::span (C++20) in one dimension.
//
// Also C++23: std::flat_map and std::flat_set - sorted maps stored in
// vectors (fast lookup and iteration, slower insertion). Library support is
// still limited, so this lesson doesn't use them.
//
// YOUR TASKS
//   4.1  fix the compile error
//   4.2  complete the code
//
// Explanations and solutions: docs/Lesson04_Mdspan.md
// =============================================================================
#pragma once

#include <cstddef>
#include <vector>

#include "../Tutorial.h"

#if __has_include(<mdspan>)
#include <mdspan>
#endif

#if defined(__cpp_lib_mdspan) && __cpp_lib_mdspan >= 202207L && defined(__cpp_multidimensional_subscript)
#define L04_AVAILABLE 1
#else
#define L04_AVAILABLE 0
#endif

namespace l04 {

#if L04_AVAILABLE

using Grid = std::mdspan<double, std::dextents<std::size_t, 2>>;

// -----------------------------------------------------------------------------
// EXERCISE 4.1  [fix the compile error]
// -----------------------------------------------------------------------------
// Read row 1, column 2 of the grid. grid[1] isn't a row: mdspan takes all
// indices in ONE subscript. Fix the expression.
inline double exercise_4_1()
{
    std::vector<double> data(3 * 4, 0.0);
    data[1 * 4 + 2] = 7.5;
    Grid grid(data.data(), 3, 4);
    return grid[1][2];
}

// -----------------------------------------------------------------------------
// EXERCISE 4.2  [complete the code]
// -----------------------------------------------------------------------------
// Return the sum of row r. Loop over the columns: grid.extent(1).
inline double row_sum(Grid grid, std::size_t r)
{
    (void)grid;
    (void)r;
    return 0.0;   // TODO
}

#endif

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
#if L04_AVAILABLE
    tut::lesson_start(4, 23, "std::mdspan: a multi-dimensional view of flat data");

    tut::exercise("4.1", "fix the compile error");
    tut::fixed("grid[1, 2] = " + tut::str(exercise_4_1()));

    tut::exercise("4.2", "complete the code");
    std::vector<double> data = {1, 2, 3, 4, 5, 6};   // 2 rows, 3 columns
    Grid grid(data.data(), 2, 3);
    bool ok = tut::check_near("row_sum(grid, 0)", row_sum(grid, 0), 6.0);
    ok = tut::check_near("row_sum(grid, 1)", row_sum(grid, 1), 15.0) && ok;
    if (!ok)
        tut::hint("for (std::size_t c = 0; c < grid.extent(1); ++c) sum += grid[r, c];");

    return tut::lesson_end(4, lastLesson);
#else
    (void)lastLesson;
    return tut::unavailable(4, 23, "std::mdspan: a multi-dimensional view of flat data",
                            "the standard library has no std::mdspan");
#endif
}

} // namespace l04
