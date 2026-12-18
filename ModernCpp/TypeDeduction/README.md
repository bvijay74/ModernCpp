# TypeDeduction: learn type deduction by fixing and completing code

A hands-on tutorial on type deduction, from C++11 to C++20. You don't read about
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
| 1 | C++11 | `auto`: what it deduces, references and `const` | [docs/Lesson01_Auto.md](docs/Lesson01_Auto.md) |
| 2 | C++11 | `decltype`, `decltype((x))` and trailing return types | [docs/Lesson02_Decltype.md](docs/Lesson02_Decltype.md) |
| 3 | C++14 | return type deduction and `decltype(auto)` | [docs/Lesson03_ReturnTypeDeduction.md](docs/Lesson03_ReturnTypeDeduction.md) |
| 4 | C++17 | structured bindings | [docs/Lesson04_StructuredBindings.md](docs/Lesson04_StructuredBindings.md) |
| 5 | C++17 | class template argument deduction and deduction guides | [docs/Lesson05_CTAD.md](docs/Lesson05_CTAD.md) |
| 6 | C++20 | abbreviated function templates and constrained `auto` | [docs/Lesson06_AbbreviatedTemplates.md](docs/Lesson06_AbbreviatedTemplates.md) |
| 7 | C++17 | **Capstone:** league points, the highest note, an average for any numbers | [docs/Lesson07_Capstone.md](docs/Lesson07_Capstone.md) |

A lesson that needs a newer standard than the one you build with prints
"Not available" in yellow instead of failing.

Related lessons elsewhere: generic lambdas (`auto` parameters) are in the
Lambdas tutorial, forwarding references (`auto&&`, `T&&`) in MoveSemantics.

## How type deduction evolved

| Standard | What changed |
|---|---|
| C++11 | `auto` variables, `decltype`, trailing return types, `auto&&` forwarding references |
| C++14 | Return type deduction for functions, `decltype(auto)`, generic lambdas |
| C++17 | Structured bindings, class template argument deduction and deduction guides, `auto` non-type template parameters, `auto x{5}` is an `int` |
| C++20 | Abbreviated function templates (`auto` parameters), constrained `auto` (`std::integral auto`), CTAD for aggregates and alias templates, structured bindings in lambda captures |
| C++23 | `auto(x)` / `auto{x}` for an explicit copy (decay-copy) |

Type deduction moved from a convenience for long iterator types to a way of
writing generic code without the `template` line - and, with concepts, of
checking the deduced types instead of just accepting them.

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
