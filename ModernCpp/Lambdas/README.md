# Lambdas: learn lambdas by fixing and completing code

A hands-on tutorial on lambdas, from C++11 to C++23. You don't read about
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
| 1 | C++11 | lambda expressions and captures | [docs/Lesson01_LambdaBasics.md](docs/Lesson01_LambdaBasics.md) |
| 2 | C++11 | lambdas are objects: unique types, `std::function`, `mutable`, immediately invoked lambdas | [docs/Lesson02_LambdaObjects.md](docs/Lesson02_LambdaObjects.md) |
| 3 | C++14 | generic lambdas and init-capture | [docs/Lesson03_GenericLambdas.md](docs/Lesson03_GenericLambdas.md) |
| 4 | C++17 | capturing `*this`; the `overloaded` pattern for `std::visit` | [docs/Lesson04_CaptureThisOverloaded.md](docs/Lesson04_CaptureThisOverloaded.md) |
| 5 | C++20 | template lambdas; capture-less lambdas as types | [docs/Lesson05_TemplateLambdas.md](docs/Lesson05_TemplateLambdas.md) |
| 6 | C++23 | recursive lambdas with deducing `this` | [docs/Lesson06_RecursiveLambdas.md](docs/Lesson06_RecursiveLambdas.md) |
| 7 | C++17 | **Capstone:** passing behaviour around - integration, a scoreboard, a playlist | [docs/Lesson07_Capstone.md](docs/Lesson07_Capstone.md) |

A lesson that needs a newer standard than the one you build with prints
"Not available" in yellow instead of failing. Lesson 6 also checks that your
compiler supports deducing `this`.

## How lambdas evolved

| Standard | What changed |
|---|---|
| C++11 | Lambda expressions, captures by copy/reference, `mutable`, `std::function` |
| C++14 | Generic lambdas (`auto` parameters), init-capture `[x = expr]`, return type deduction for functions returning lambdas |
| C++17 | `constexpr` lambdas, `[*this]`; the `overloaded` pattern becomes possible (`using Ts::operator()...`, CTAD) |
| C++20 | Template lambdas `[]<typename T>`, capture-less lambdas default-constructible and usable in `decltype`, pack init-capture, `[=, this]` |
| C++23 | Deducing `this` (recursive lambdas), `static` lambdas, attributes on lambdas |

Each standard removed a reason to write a separate function-object class:
generic code, state, recursion and use as a type are all lambda features now.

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
- **C++23 lesson 6** needs deducing `this`: Clang 18+, GCC 14+, or a recent
  Visual Studio with the "Preview - Latest Working Draft" standard.
