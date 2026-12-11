// =============================================================================
// CurrentLesson.h  --  the ONE line you change
// =============================================================================
// Pick the lesson to work on. Only that lesson is compiled and run, so an
// unsolved lesson never stops you from working on another one.
//
//   1 .. 5    work on that lesson (in order, or any one you like)
//   0         compile and run every lesson (once you have solved them all)
//
// A lesson needs at least the C++ standard shown in [ ]. Set it in Project
// Properties > C/C++ > Language > C++ Language Standard (or pick a CMake
// preset). Visual Studio has no C++11 setting: C++11 lessons build as C++14.
//
// Lessons
//   1  [C++11]  std::array and the unordered containers
//   2  [C++17]  inserting into maps, and structured bindings
//   3  [C++20]  contains(), std::erase and std::erase_if
//   4  [C++23]  std::mdspan: a multi-dimensional view of flat data
//   5  [C++17]  capstone: choosing the container
// =============================================================================
#pragma once

#define LESSON 1
