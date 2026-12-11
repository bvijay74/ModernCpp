// =============================================================================
// CurrentLesson.h  --  the ONE line you change
// =============================================================================
// Pick the lesson to work on. Only that lesson is compiled and run, so an
// unsolved lesson never stops you from working on another one.
//
//   1 .. 13   work on that lesson (in order, or any one you like)
//   0         compile and run every lesson (once you have solved them all)
//
// A lesson needs at least the C++ standard shown in [ ]. Set it in Project
// Properties > C/C++ > Language > C++ Language Standard (or pick a CMake
// preset). Visual Studio has no C++11 setting: C++11 lessons build as C++14.
//
// Lessons
//   1  [C++11]  const vs constexpr
//   2  [C++11]  constexpr functions
//   3  [C++11]  constexpr constructors
//   4  [C++14]  relaxed constexpr functions
//   5  [C++17]  if constexpr
//   6  [C++17]  constexpr lambdas, std::array, std::string_view
//   7  [C++20]  consteval
//   8  [C++20]  constinit
//   9  [C++20]  std::is_constant_evaluated()
//   10 [C++20]  std::vector and std::string at compile time
//   11 [C++23]  if consteval
//   12 [C++23]  static constexpr locals, constexpr std::unique_ptr
//   13 [C++17]  capstone: compile-time lookup tables
// =============================================================================
#pragma once

#define LESSON 1
