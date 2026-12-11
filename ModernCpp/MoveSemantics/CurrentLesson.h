// =============================================================================
// CurrentLesson.h  --  the ONE line you change
// =============================================================================
// Pick the lesson to work on. Only that lesson is compiled and run, so an
// unsolved lesson never stops you from working on another one.
//
//   1 .. 10   work on that lesson (in order, or any one you like)
//   0         compile and run every lesson (once you have solved them all)
//
// A lesson needs at least the C++ standard shown in [ ]. Set it in Project
// Properties > C/C++ > Language > C++ Language Standard (or pick a CMake
// preset). Visual Studio has no C++11 setting: C++11 lessons build as C++14.
//
// Lessons
//   1  [C++11]  lvalues, rvalues and rvalue references
//   2  [C++11]  the move constructor and move assignment
//   3  [C++11]  std::move and move-only types
//   4  [C++11]  noexcept moves, std::vector growth and emplace_back
//   5  [C++11]  forwarding references and std::forward
//   6  [C++14]  init-capture and std::exchange
//   7  [C++17]  guaranteed copy elision and node handles
//   8  [C++20]  constraining forwarding constructors, pack init-capture
//   9  [C++23]  std::move_only_function and deducing this
//   10 [C++11]  capstone: moving big data instead of copying it
// =============================================================================
#pragma once

#define LESSON 1
