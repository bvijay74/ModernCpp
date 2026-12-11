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
//   1  [C++11]  std::unique_ptr: one owner
//   2  [C++11]  custom deleters: more than memory
//   3  [C++11]  std::shared_ptr: shared ownership
//   4  [C++11]  std::weak_ptr and enable_shared_from_this
//   5  [C++17]  shared_ptr to arrays
//   6  [C++23]  std::out_ptr and std::inout_ptr
//   7  [C++14]  capstone: who owns what?
// =============================================================================
#pragma once

#define LESSON 1
