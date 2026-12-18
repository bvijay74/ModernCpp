# MoveSemantics: learn move semantics by fixing and completing code

A hands-on tutorial on move semantics, from C++11 to C++23. You don't read about
each feature: you fix code that doesn't compile, or complete code that gives
the wrong answer, and the program tells you when you got it right.

## How it works

1. **Pick a lesson** in `CurrentLesson.h`:

   ```cpp
   #define LESSON 1
   ```

   Only that lesson is compiled and run, so you can take lessons in order or
   pick any single one, and an unsolved lesson never blocks another.
   `LESSON 0` compiles and runs every lesson.

2. **Build.** A lesson may start with compile errors on purpose. Read the
   messages in the Error List, find the exercise in `lessons/Lxx_*.h`, and fix
   the code. The comments say what to change and what to leave alone.

3. **Run.** Once the lesson builds, every exercise reports its result:

   | Colour | Meaning |
   |---|---|
   | green `PASS` | solved |
   | red `TODO` | not solved yet - shows your value and the expected one |
   | yellow `Hint` | a nudge for an exercise that is still red |

   When everything is green the lesson prints **Lesson N complete!** and tells
   you which lesson to set next.

## Two kinds of exercise

- **Fix the compile error.** The lesson won't build until you understand the
  rule the compiler is enforcing. Once it builds, the program runs and
  confirms the fix.
- **Complete the code.** The lesson builds from the start. Replace the
  `// TODO` placeholder; the program checks your result each time you run it.

## Lessons

| Lesson | Standard | Topic | Concept and solutions |
|---|---|---|---|
| 1 | C++11 | lvalues, rvalues and rvalue references | [docs/Lesson01_RvalueReferences.md](docs/Lesson01_RvalueReferences.md) |
| 2 | C++11 | move constructor and move assignment; rule of zero/five | [docs/Lesson02_MoveOperations.md](docs/Lesson02_MoveOperations.md) |
| 3 | C++11 | `std::move` and move-only types (`std::unique_ptr`) | [docs/Lesson03_StdMove.md](docs/Lesson03_StdMove.md) |
| 4 | C++11 | `noexcept` moves, `std::vector` growth, `emplace_back` | [docs/Lesson04_NoexceptAndVector.md](docs/Lesson04_NoexceptAndVector.md) |
| 5 | C++11 | forwarding references and `std::forward` | [docs/Lesson05_PerfectForwarding.md](docs/Lesson05_PerfectForwarding.md) |
| 6 | C++14 | init-capture and `std::exchange` | [docs/Lesson06_InitCaptureExchange.md](docs/Lesson06_InitCaptureExchange.md) |
| 7 | C++17 | guaranteed copy elision and node handles | [docs/Lesson07_GuaranteedElision.md](docs/Lesson07_GuaranteedElision.md) |
| 8 | C++20 | constraining forwarding constructors, pack init-capture | [docs/Lesson08_ConstrainedForwarding.md](docs/Lesson08_ConstrainedForwarding.md) |
| 9 | C++23 | `std::move_only_function` and deducing `this` | [docs/Lesson09_MoveOnlyFunction.md](docs/Lesson09_MoveOnlyFunction.md) |
| 10 | C++11 | **Capstone:** moving big data - an audio chain, a game inventory, matrices | [docs/Lesson10_Capstone.md](docs/Lesson10_Capstone.md) |

A lesson that needs a newer standard than the one you build with prints
"Not available" in yellow instead of failing. Lesson 9 also checks that your
compiler and library support each feature.

Many exercises use `tut::Tracked` (in `Tracked.h`), a small type that counts
its copies and moves, so the program can tell you whether your code copied.

Each lesson's document explains the concept, the error messages you will
meet, and the solutions. Try the exercises before you read it.

## How move semantics evolved

| Standard | What changed |
|---|---|
| C++11 | Rvalue references `T&&`, move constructor/assignment, `std::move`, `std::forward` and forwarding references, `noexcept`; move-aware library: `std::unique_ptr`, `emplace_back`, movable containers and streams |
| C++14 | Init-capture `[x = std::move(x)]`, `std::exchange`, `std::make_unique` |
| C++17 | Guaranteed copy elision for prvalues; node handles (`extract`/`insert`) for maps and sets |
| C++20 | Concepts to constrain forwarding constructors; pack init-capture `[...args = std::forward<Args>(args)]`; more implicit moves on `return` and `throw` (P1825) |
| C++23 | `std::move_only_function`; deducing `this` (one function for `&` and `&&`); simpler implicit move (P2266) |

The idea stayed the same since C++11: copying is for when both objects must
live on; when the source is about to vanish, take its resources instead. Later
standards made moves happen automatically in more places and removed
boilerplate.

## Compilers

- **Visual Studio:** set the standard in Project Properties > C/C++ >
  Language > C++ Language Standard. Visual Studio has no C++11 setting, so
  the C++11 lessons build as C++14 there. Their exercises are still written
  the C++11 way.
- **CMake / VS Code:** the presets in `CMakePresets.json` pick the compiler
  and standard, e.g. `windows-clang-cpp20`, or `clang-cpp11` on macOS, WSL or
  Linux. In VS Code, use the CMake side panel's Build and Launch buttons.
- **Xcode (macOS):** open `ModernCpp.xcworkspace` (next to `ModernCpp.slnx`),
  pick this project's scheme and press Cmd+R. Debug builds as C++23, Release as
  C++20; change it in Build Settings > C++ Language Dialect.
- **C++23 lesson** needs a recent compiler: Clang 18+ or GCC 14+ with
  `-std=c++2b`; in Visual Studio, the "Preview - Latest Working Draft" standard.
