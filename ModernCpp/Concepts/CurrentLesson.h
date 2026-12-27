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
//   1  [C++11]  before concepts: SFINAE and std::enable_if
//   2  [C++20]  concepts and requires clauses
//   3  [C++20]  requires expressions: writing your own concepts
//   4  [C++20]  overloading on concepts: subsumption
//   5  [C++20]  capstone: a generic shape library
// =============================================================================
#pragma once

#define LESSON 1
