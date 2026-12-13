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
//   1  [C++11]  = default and = delete
//   2  [C++11]  override and final
//   3  [C++11]  member initialisers, delegating and inheriting constructors
//   4  [C++11]  enum class: scoped, strongly typed enumerations
//   5  [C++20]  the three-way comparison operator <=>
//   6  [C++20]  designated initialisers and using enum
//   7  [C++20]  capstone: classes that say what they mean
// =============================================================================
#pragma once

#define LESSON 1
