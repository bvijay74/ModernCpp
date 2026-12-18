# VocabularyTypes: learn vocabulary types by fixing and completing code

A hands-on tutorial on vocabulary types, from C++17 to C++23. You don't read about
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
| 1 | C++17 | `std::optional`: a value or nothing | [docs/Lesson01_Optional.md](docs/Lesson01_Optional.md) |
| 2 | C++17 | `std::variant` and `std::visit` | [docs/Lesson02_Variant.md](docs/Lesson02_Variant.md) |
| 3 | C++17 | `std::string_view` and `std::any` | [docs/Lesson03_StringViewAny.md](docs/Lesson03_StringViewAny.md) |
| 4 | C++20 | `std::span` | [docs/Lesson04_Span.md](docs/Lesson04_Span.md) |
| 5 | C++23 | `std::expected` and monadic `transform` | [docs/Lesson05_Expected.md](docs/Lesson05_Expected.md) |
| 6 | C++17 | **Capstone:** a checkout with discounts, game events, notes in a chord | [docs/Lesson06_Capstone.md](docs/Lesson06_Capstone.md) |

A lesson that needs a newer standard than the one you build with prints
"Not available" in yellow instead of failing. Lesson 5 also checks that your
standard library has `std::expected`.

The vocabulary types start in C++17, so this tutorial needs at least C++17.

## How vocabulary types evolved

| Standard | What changed |
|---|---|
| C++11/14 | No vocabulary types yet: magic values (`-1`, `nullptr`), output parameters, `union`s, `void*`, `const std::string&` parameters, pointer + size pairs; Boost offered `optional`, `variant` and `any` |
| C++17 | `std::optional`, `std::variant` + `std::visit`, `std::any`, `std::string_view` |
| C++20 | `std::span`; `starts_with`/`ends_with` for `string_view` |
| C++23 | `std::expected`; monadic operations (`transform`, `and_then`, `or_else`) for `optional` and `expected`; `string_view::contains` |

Each type replaces an informal convention with a type the compiler checks:
"maybe a value", "one of these", "just looking at this text", "a value or an
error".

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
- **C++23 lesson 5** needs `std::expected` with `transform`: GCC 13+, Clang
  with libc++ 17+ (macOS), or a recent Visual Studio with the "Preview -
  Latest Working Draft" standard. Clang 18 with GCC's library doesn't offer
  it.
