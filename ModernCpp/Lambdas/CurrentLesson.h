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
//   1  [C++11]  lambda expressions and captures
//   2  [C++11]  lambdas are objects: types, std::function, mutable
//   3  [C++14]  generic lambdas and init-capture
//   4  [C++17]  capturing *this, and the overloaded pattern
//   5  [C++20]  template lambdas and stateless lambdas as types
//   6  [C++23]  recursive lambdas with deducing this
//   7  [C++17]  capstone: passing behaviour around
// =============================================================================
#pragma once

#define LESSON 1
