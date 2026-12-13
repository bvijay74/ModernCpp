// =============================================================================
// CurrentLesson.h  --  the ONE line you change
// =============================================================================
// Pick the lesson to work on. Only that lesson is compiled and run, so an
// unsolved lesson never stops you from working on another one.
//
//   1 .. 6    work on that lesson (in order, or any one you like)
//   0         compile and run every lesson (once you have solved them all)
//
// A lesson needs at least the C++ standard shown in [ ]. Set it in Project
// Properties > C/C++ > Language > C++ Language Standard (or pick a CMake
// preset). Visual Studio has no C++11 setting: C++11 lessons build as C++14.
//
// Lessons
//   1  [C++17]  std::optional: a value, or nothing
//   2  [C++17]  std::variant: one of several types
//   3  [C++17]  std::string_view and std::any
//   4  [C++20]  std::span: a view of contiguous elements
//   5  [C++23]  std::expected: a value, or the reason why not
//   6  [C++17]  capstone: say what the data really is
// =============================================================================
#pragma once

#define LESSON 1
