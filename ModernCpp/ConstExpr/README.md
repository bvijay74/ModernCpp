# ConstExpr: learn `constexpr` by fixing and completing code

A hands-on tutorial on `constexpr`, from C++11 to C++23. You don't read about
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
| 1 | C++11 | `const` vs `constexpr` | [docs/Lesson01_ConstVsConstexpr.md](docs/Lesson01_ConstVsConstexpr.md) |
| 2 | C++11 | `constexpr` functions | [docs/Lesson02_ConstexprFunctions.md](docs/Lesson02_ConstexprFunctions.md) |
| 3 | C++11 | `constexpr` constructors, literal types | [docs/Lesson03_LiteralTypes.md](docs/Lesson03_LiteralTypes.md) |
| 4 | C++14 | relaxed `constexpr` functions (loops, locals) | [docs/Lesson04_RelaxedConstexpr.md](docs/Lesson04_RelaxedConstexpr.md) |
| 5 | C++17 | `if constexpr` | [docs/Lesson05_IfConstexpr.md](docs/Lesson05_IfConstexpr.md) |
| 6 | C++17 | `constexpr` lambdas, `std::array`, `std::string_view` | [docs/Lesson06_ConstexprLambdas.md](docs/Lesson06_ConstexprLambdas.md) |
| 7 | C++20 | `consteval` | [docs/Lesson07_Consteval.md](docs/Lesson07_Consteval.md) |
| 8 | C++20 | `constinit` | [docs/Lesson08_Constinit.md](docs/Lesson08_Constinit.md) |
| 9 | C++20 | `std::is_constant_evaluated()` | [docs/Lesson09_IsConstantEvaluated.md](docs/Lesson09_IsConstantEvaluated.md) |
| 10 | C++20 | `std::vector` / `std::string` at compile time | [docs/Lesson10_ConstexprAllocation.md](docs/Lesson10_ConstexprAllocation.md) |
| 11 | C++23 | `if consteval` | [docs/Lesson11_IfConsteval.md](docs/Lesson11_IfConsteval.md) |
| 12 | C++23 | `static constexpr` locals, `constexpr std::unique_ptr` | [docs/Lesson12_RelaxedRules.md](docs/Lesson12_RelaxedRules.md) |
| 13 | C++17 | **Capstone:** compile-time tables - piano frequencies, primes, tennis scores | [docs/Lesson13_Capstone.md](docs/Lesson13_Capstone.md) |

A lesson that needs a newer standard than the one you build with prints
"Not available" in yellow instead of failing. Lessons 10-12 also check that
your compiler and library support the feature.

Each lesson's document explains the concept, the error messages you will
meet, and the solutions. Try the exercises before you read it.

## How `constexpr` evolved

| Standard | What changed |
|---|---|
| C++11 | `constexpr` variables, functions (one `return` statement) and constructors (empty body); literal types |
| C++14 | Loops, local variables, `if`/`switch` and mutation inside `constexpr` functions; member functions no longer implicitly `const` |
| C++17 | `if constexpr`; lambdas implicitly `constexpr`; `inline` variables; more of the library (`std::array`, `std::string_view`) |
| C++20 | `consteval`, `constinit`, `std::is_constant_evaluated()`; transient allocation, so `std::vector`/`std::string` work at compile time; virtual calls, `try` blocks |
| C++23 | `if consteval`; `static constexpr` locals; `constexpr std::unique_ptr`; `consteval` propagation for templates and lambdas |

The direction is consistent: each standard lets more ordinary C++ run inside
the compiler, while `consteval` and `constinit` let you *require* compile-time
evaluation where it matters.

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
- **C++23 lessons** need a recent compiler: Clang 16+ or GCC 13+ with
  `-std=c++2b`; in Visual Studio, the "Preview - Latest Working Draft" standard.
