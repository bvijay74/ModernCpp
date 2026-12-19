# Concepts: learn concepts by fixing and completing code

A hands-on tutorial on constraining templates, from C++11's SFINAE to C++20
concepts. You don't read about each feature: you fix code that doesn't
compile, or complete code that gives the wrong answer, and the program tells
you when you got it right.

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
| 1 | C++11 | before concepts: SFINAE, `std::enable_if`, the detection idiom | [docs/Lesson01_Sfinae.md](docs/Lesson01_Sfinae.md) |
| 2 | C++20 | concepts and requires clauses; the standard concepts | [docs/Lesson02_RequiresClauses.md](docs/Lesson02_RequiresClauses.md) |
| 3 | C++20 | requires expressions: writing your own concepts | [docs/Lesson03_RequiresExpressions.md](docs/Lesson03_RequiresExpressions.md) |
| 4 | C++20 | overloading on concepts: subsumption | [docs/Lesson04_Subsumption.md](docs/Lesson04_Subsumption.md) |
| 5 | C++20 | **Capstone:** a generic shape library with clear error messages | [docs/Lesson05_Capstone.md](docs/Lesson05_Capstone.md) |

A lesson that needs a newer standard than the one you build with prints
"Not available" in yellow instead of failing.

Related lessons elsewhere: constrained `auto` and abbreviated function
templates are in TypeDeduction lesson 6; a requires clause that stops a
forwarding constructor from hijacking copies is in MoveSemantics lesson 8.

## How constraining templates evolved

| Standard | What changed |
|---|---|
| C++98/03 | SFINAE exists, used through hand-written `enable_if` and overload tricks |
| C++11 | `std::enable_if`, type traits in `<type_traits>`, `decltype` and `std::declval` for detecting expressions; `static_assert` for clearer errors |
| C++14 | `std::enable_if_t`, variable templates |
| C++17 | `std::void_t` for the detection idiom, `_v` traits, `if constexpr` as an alternative to overloading |
| C++20 | Concepts: `concept`, requires clauses and expressions, standard concepts in `<concepts>`, `<iterator>` and `<ranges>`, constrained `auto`, subsumption-based overloading |
| C++26 | Concept and variable-template template parameters |

The goal stayed the same - "this template only accepts these types" - but the
code moved from tricks that happen to work (substitution failures) to
declarations that say what they mean, with error messages that name the
missing requirement.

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
