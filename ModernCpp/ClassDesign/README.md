# ClassDesign: learn class design by fixing and completing code

A hands-on tutorial on class design, from C++11 to C++20. You don't read about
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
| 1 | C++11 | `= default` and `= delete` | [docs/Lesson01_DefaultDelete.md](docs/Lesson01_DefaultDelete.md) |
| 2 | C++11 | `override` and `final` | [docs/Lesson02_OverrideFinal.md](docs/Lesson02_OverrideFinal.md) |
| 3 | C++11 | default member initialisers, delegating and inheriting constructors | [docs/Lesson03_Constructors.md](docs/Lesson03_Constructors.md) |
| 4 | C++11 | `enum class` | [docs/Lesson04_EnumClass.md](docs/Lesson04_EnumClass.md) |
| 5 | C++20 | the three-way comparison `<=>` and defaulted `==` | [docs/Lesson05_Spaceship.md](docs/Lesson05_Spaceship.md) |
| 6 | C++20 | designated initialisers and `using enum` | [docs/Lesson06_DesignatedInit.md](docs/Lesson06_DesignatedInit.md) |
| 7 | C++20 | **Capstone:** points per sport, sorting notes, prices in one currency | [docs/Lesson07_Capstone.md](docs/Lesson07_Capstone.md) |

A lesson that needs a newer standard than the one you build with prints
"Not available" in yellow instead of failing.

Related lessons elsewhere: move constructors and the rule of five are in the
MoveSemantics tutorial, `constexpr` constructors in ConstExpr, explicit object
parameters (deducing `this`) in MoveSemantics and Lambdas.

## How class design evolved

| Standard | What changed |
|---|---|
| C++11 | `= default`, `= delete`, `override`, `final`, default member initialisers, delegating and inheriting constructors, `enum class`, `explicit` conversion operators, move operations |
| C++14 | Default member initialisers allowed in aggregates |
| C++17 | Aggregates may have base classes; `[[nodiscard]]` on types and constructors; inline static data members |
| C++20 | Three-way comparison `<=>`, defaulted `==`, designated initialisers, `using enum`, aggregate initialisation with parentheses, `explicit(bool)`, `[[no_unique_address]]` |
| C++23 | Explicit object parameters (deducing `this`), `std::to_underlying` for enums, `static operator()` |

The common thread: say what you mean in code the compiler checks -
`override` instead of a hopeful signature, `= delete` instead of a private
declaration, `enum class` instead of int codes, `<=>` instead of six operators
that must agree.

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
