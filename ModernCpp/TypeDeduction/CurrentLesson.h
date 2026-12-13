// =============================================================================
// CurrentLesson.h  --  the ONE line you change
// =============================================================================
// Pick the lesson to work on. Only that lesson is compiled and run, so an
// unsolved lesson never stops you from working on another one.
//
//   1 .. 7    work on that lesson (in order, or any one you like)
//   0         compile and run every lesson (once you have solved them all)
//
// A lesson needs at least the C++ standard shown in [ ]. Set it in Project
// Properties > C/C++ > Language > C++ Language Standard (or pick a CMake
// preset). Visual Studio has no C++11 setting: C++11 lessons build as C++14.
//
// Lessons
//   1  [C++11]  auto: let the compiler work out the type
//   2  [C++11]  decltype and trailing return types
//   3  [C++14]  return type deduction and decltype(auto)
//   4  [C++17]  structured bindings
//   5  [C++17]  class template argument deduction (CTAD)
//   6  [C++20]  abbreviated function templates and constrained auto
//   7  [C++17]  capstone: let the types follow the data
// =============================================================================
#pragma once

#define LESSON 1
