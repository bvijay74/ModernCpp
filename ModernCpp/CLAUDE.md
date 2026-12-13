# CLAUDE.md — ModernCpp tutorial solution

Guidance for Claude when reviewing or extending this solution. Read it before
changing any lesson.

## What this is

A Visual Studio solution (`ModernCpp.slnx`) for learning Modern C++ (C++11 to
C++23) hands-on. **One project per feature**, each a console program made of
small lessons:

| Project | Feature | Lessons |
|---|---|---|
| `ConstExpr/` | `constexpr`, `consteval`, `constinit`, `if consteval` | 13 (lesson 13 = capstone) |
| `MoveSemantics/` | rvalue references, moves, forwarding, `move_only_function` | 10 (lesson 10 = capstone) |
| `SmartPointers/` | `unique_ptr`, deleters, `shared_ptr`, `weak_ptr`, shared arrays, `out_ptr` | 7 (lesson 7 = capstone) |
| `Lambdas/` | captures, `std::function`, generic/template lambdas, `[*this]`, deducing `this` | 7 (lesson 7 = capstone) |
| `Containers/` | `std::array`, unordered containers, map insertion, `contains`/`erase_if`, `mdspan` | 5 (lesson 5 = capstone) |
| `TypeDeduction/` | `auto`, `decltype`, return type deduction, structured bindings, CTAD, constrained `auto` | 7 (lesson 7 = capstone) |
| `VocabularyTypes/` | `optional`, `variant`, `string_view`, `any`, `span`, `expected` | 6 (lesson 6 = capstone) |
| `ClassDesign/` | `= default`/`= delete`, `override`/`final`, constructors, `enum class`, `<=>`, designated initialisers | 7 (lesson 7 = capstone) |

The repository root (one level above this folder) holds the only README for
the whole repository: the project list, build steps and test commands. Each
project has its own README as well.

The learner learns by **fixing compile errors** and **completing code**. The
program reports progress in colour. Documentation explains the concept and
gives the solutions.

The owner (Vijay) builds with **Visual Studio 2026, LLVM clang-cl (toolset
v145)** on Windows. He also uses VS Code + CMake, and will test on macOS.

## Layout of a project

```
<Project>/
  <Project>.cpp        main(): includes and runs the selected lesson(s)
  CurrentLesson.h      #define LESSON n  - the ONE line the learner changes
  Tutorial.h           shared helpers (namespace tut) - identical in every project
  Tracked.h            MoveSemantics only: tut::Tracked counts copies and moves
  Alive.h              SmartPointers only: tut::Alive counts living objects
  lessons/Lnn_CppXX_Topic.h   one lesson per header, namespace lnn, run(lastLesson)
  docs/LessonNN_Topic.md      concept + error messages + solutions, per lesson
  README.md            how it works, lesson table, how the feature evolved, compilers
  CMakeLists.txt, CMakePresets.json   CMake build (VS Code, macOS, Linux)
  <Project>.vcxproj(.filters)         lists every lesson header and doc
tools/check_lessons.py, tools/specs/<Project>.py   automated lesson tests
```

## The rules of a lesson

**Selecting lessons**
- `CurrentLesson.h` picks one lesson. **Only that lesson is compiled**, so an
  unsolved lesson never blocks another. `LESSON 0` compiles and runs all of them.
  The learner may take lessons in any order.
- `<Project>.cpp` includes each lesson under
  `#if (LESSON == 0 || LESSON == n) && TUTORIAL_COMPILER_STD >= std`. A standard
  that is too old prints `tut::unavailable(...)` (yellow "Not available")
  instead of failing.
- New library or language features are also guarded with feature-test macros
  inside the lesson (`#if defined(__cpp_if_consteval) ...`), with a
  `tut::unavailable` or per-exercise "Not available" fallback.

**Two kinds of exercise.** Each is headed by a banner comment
`// EXERCISE n.m  [fix the compile error]` or `[complete the code]`.
1. **Fix the compile error.** The lesson as shipped must **not** build. The
   error must point at the exercise, and the comment says what to change and
   what to keep. After the fix, `run()` confirms it with `tut::fixed("...")`
   (green PASS).
2. **Complete the code.** The lesson builds from the start. A placeholder
   marked `// TODO` gives a wrong result. `run()` checks the result with
   `tut::check(label, got, expected)`, which prints a red `TODO` line, and calls
   `tut::hint(...)` (yellow) while it is wrong. A correct answer prints a green
   PASS.
- No macro switches to force errors (the old `TUTORIAL_FORCE_ERRORS` design is
  gone). No separate pitfalls file: pitfalls are notes inside the lessons.

**Shape of `run()`**
```cpp
inline bool run(int lastLesson)
{
    tut::lesson_start(n, std, "title");
    tut::exercise("n.1", "fix the compile error");  tut::fixed("...");
    tut::exercise("n.2", "complete the code");
    bool ok = tut::check("label", got, expected);
    if (!ok) tut::hint("...");
    return tut::lesson_end(n, lastLesson);  // green "Lesson n complete!" + next step, or red count
}
```

**`Tutorial.h` helpers** (C++11-compatible; keep both copies identical):
- `enable_colours`, `lesson_start`, `exercise`, `note`, `hint`, `fixed`, `pass`, `fail`
- `check(label, int|const char*|std::string, expected)`, `check_near(label, double, double, tol)`
- `str(...)`, `unavailable(n, std, title, why)`, `lesson_end(n, last)`
- `TUTORIAL_COMPILER_STD`: 11/14/17/20/23/26, from `_MSVC_LANG` or `__cplusplus`

## Content guidelines (from the owner)

- **Keep domains light.** Use plain variables (`x`, `size`, `width * height`)
  whenever the concept allows it. Don't make the learner solve physics or
  finance formulas. Use one domain per example; never force several domains
  into one.
- The **capstone** may use real-world domains (music frequencies, tennis,
  games, maths, economics, physics), one per part, kept simple.
- Each lesson is a short concept comment at the top, then 2–4 exercises.
- Every lesson has a `docs/LessonNN_*.md`, structured as:
  - The concept, including what each function or member used in the lesson
    **returns** and how it behaves in the edge cases (key already present,
    empty pointer, ...), not just what it is for
  - per exercise:
    - a 1–3 sentence note on the exercise: the situation and the task, without
      giving the answer away
    - **What you see** (the exact Clang message, or the red TODO line)
    - **Why** (for compile errors)
    - the solution, hidden in a collapsible block that GitHub and VS Code
      render closed:
      ```
      <details>
      <summary><b>Solution</b></summary>

      ...solution text and code...

      </details>
      ```
      The blank lines after `<summary>` and before `</details>` are required,
      or the Markdown inside isn't rendered.
  - Takeaways
  - Capstones instead have one section per part: a short background, a
    `**Your task:**` paragraph saying exactly what to complete and what the
    test checks, the hidden solution; and "Ideas to extend it" at the end.
- Each README has a short "how the feature evolved" table, but none for the
  capstone.
- Write for a learner: short sentences, no jargon without a definition.

## Compiler caveats

- **Visual Studio has no C++11 mode**: C++11 lessons build as C++14 there and
  must still compile. Microsoft's standard library itself doesn't compile at
  `-std=c++11` (it fails inside `<type_traits>`), even with clang++ on Windows.
  So test true C++11 with Clang or GCC on Linux, macOS or WSL, using libstdc++
  or libc++.
- **MSVC skips templates used only from unused inline functions**: an error
  inside such a template may never appear. Make sure every error exercise is
  instantiated or used from `run()`.
- **Feature-test macros lie by omission**: Clang 18 supports deducing `this`
  but doesn't define `__cpp_explicit_this_parameter` (Clang 22 does); GCC 13 lacks deducing
  `this` and P2564 consteval propagation. Guard with the macro *or* a compiler
  version check, as `MoveSemantics/lessons/L09_*.h` does.
- Testing that a `consteval` call is *rejected* (ConstExpr 7.3) uses a
  concept with `std::integral_constant<int, f(P)>`. That works on Clang and
  GCC 13+; GCC 11/12 and MSVC make it a hard error, so the lesson falls back
  to a "check it yourself" note there.
- `-Wall` must stay clean in the fixed and solved states (e.g. avoid
  `x = std::move(x)`, which triggers `-Wself-move`; use a reference alias).
  Exception: when the unsolved code is *meant* to make the compiler warn
  (ClassDesign 2.2: a function that hides a virtual function instead of
  overriding it), list the warning in the spec's `fixed_warnings`. It is then
  allowed in the fixed state only; the solved state must still be clean.
- The vcxproj `LanguageStandard` values are the owner's choice: stdcpp20, and
  stdcpp23 for Debug|x64. Don't change them.

## Testing (do this after every lesson change)

```
python3 tools/check_lessons.py ConstExpr
python3 tools/check_lessons.py MoveSemantics
python3 tools/check_lessons.py ConstExpr --lessons 7 --std 20 23 --show-errors
python3 tools/check_lessons.py Lambdas --compilers clang++ g++-14 "clang++ -stdlib=libc++"
```
A compiler entry may carry flags. `"clang++ -stdlib=libc++"` tests against
libc++ (the macOS library) on Linux.
For every lesson × compiler (clang++, g++) × standard (C++11–23) the script
checks three states, built from `tools/specs/<Project>.py`:
- **start** fails to build if the lesson has fix exercises (and builds if not);
- **fixed** (only the compile fixes applied) builds warning-free and shows
  exactly `todo` red exercises;
- **solved** builds warning-free and prints "Lesson N complete!".

It also checks that `LESSON 0` solves everything. **When you add or change an
exercise, update the spec**: each `(old, new)` pair must match exactly once in
the lesson file. The script works on a temporary copy and never modifies the
project. It runs on Linux, macOS and WSL, and on Windows with the clang++
bundled with Visual Studio on the PATH; there, pass `--std 14 17 20 23` (see
the C++11 caveat above).

**Fix exercises behind a feature-test macro.** If a lesson's compile-error
exercise sits inside an `#if __cpp_lib_...` guard, a compiler or library
without the feature preprocesses the broken line away, and the start state
builds. Mark such lessons `conditional_fixes=True` in the spec. The script then
accepts a start state that builds and prints "Not available". (Example:
MoveSemantics lesson 9, where libc++ lacks `std::move_only_function`.)

Exercises a compiler can't do or can't check print "Not available" or "Check it
yourself"; the script then accepts fewer red exercises than `todo`.

Last runs (2026-12-11), all passing:
- all five projects, full matrix (C++11–23), on Linux with four toolchains:
  Clang 18.1 + libstdc++ 14, Clang 18.1 + libc++ 18 (as on macOS),
  GCC 13.3 and GCC 14.2;
- GCC 11.4 at C++11/17/20, ConstExpr and MoveSemantics, in the owner's Cowork
  Linux VM;
- Visual Studio 2026's bundled Clang 22 on Windows at C++14–23, ConstExpr and
  MoveSemantics
  (`LESSON 0`: 13 of 13 and 10 of 10). C++11 fails there for every lesson
  because of Microsoft's library, as expected.

SmartPointers, Lambdas and Containers have not been built in Visual Studio
yet. macOS (Apple Clang) has not been run through the script; libc++ on Linux
is the closest test so far.

## Working on the owner's files

- **Never delete** lesson files or the owner's edits without asking. The owner
  keeps backups of superseded versions outside the repository (the first
  versions of ConstExpr and MoveSemantics were handled this way). A local
  `_archive*/` folder, if one is used, is git-ignored.
- Before overwriting a file, check whether the owner edited it since it was
  last generated, and keep his changes.
- Preserve the project files' encoding: `.vcxproj` is UTF-8 without BOM,
  `.vcxproj.filters` has a BOM; both use CRLF. Add new lessons to
  the `ClInclude` group (filter `Header Files\Lessons`) and new docs to the
  `None` group (filter `Docs`).
- Adding a lesson touches:
  - `lessons/` and `docs/`
  - `<Project>.cpp`: `kLastLesson`, the include block, the run block
  - `CurrentLesson.h` (lesson list)
  - the README lesson table
  - the vcxproj and filters
  - `tools/specs/<Project>.py`
- Keep `.vscode/` (launch.json, tasks.json) as the owner set it up. It is
  personal and git-ignored.
- `.gitignore` (repository root) hides build output (`build/`, `x64/`, `.vs/`,
  `*.exe`, ...), IDE settings and `__pycache__/`. Never commit those.
- Adding a **project** touches, besides its own files (copy the structure of
  an existing project, new GUID):
  - `ModernCpp.slnx`
  - the repository README's project table and compiler table
  - this file's project table
  - `tools/specs/<Project>.py`
- The git repository is the folder above this one. Git stores LF line endings
  (Windows checks out CRLF): when committing from Linux/WSL, use
  `git -c core.autocrlf=true`, so CRLF files don't enter the history.
