# Containers: learn containers by fixing and completing code

A hands-on tutorial on containers, from C++11 to C++23. You don't read about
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
| 1 | C++11 | `std::array`; `std::unordered_map` and hashing your own key type | [docs/Lesson01_ArrayUnorderedMap.md](docs/Lesson01_ArrayUnorderedMap.md) |
| 2 | C++17 | `try_emplace`, `insert_or_assign` and structured bindings | [docs/Lesson02_MapInsertion.md](docs/Lesson02_MapInsertion.md) |
| 3 | C++20 | `contains()`, `std::erase`, `std::erase_if` (and the erase-remove bug) | [docs/Lesson03_ContainsErase.md](docs/Lesson03_ContainsErase.md) |
| 4 | C++23 | `std::mdspan`, multidimensional `operator[]` | [docs/Lesson04_Mdspan.md](docs/Lesson04_Mdspan.md) |
| 5 | C++17 | **Capstone:** choosing the container - an inventory, a leaderboard, sparse vectors | [docs/Lesson05_Capstone.md](docs/Lesson05_Capstone.md) |

A lesson that needs a newer standard than the one you build with prints
"Not available" in yellow instead of failing. Lesson 4 also checks that your
standard library has `std::mdspan`.

Move-related container features (`emplace_back`, `noexcept` and vector
growth, map node handles) are in the MoveSemantics tutorial.

## How containers evolved

| Standard | What changed |
|---|---|
| C++11 | `std::array`, `std::forward_list`, the unordered containers, `emplace`, move-aware containers, initializer lists, `shrink_to_fit` |
| C++14 | Heterogeneous lookup in `map`/`set` (`std::less<>`) |
| C++17 | `try_emplace`, `insert_or_assign`, node handles (`extract`/`merge`), structured bindings, `std::size`/`std::data`, CTAD (`std::array a{1, 2}`), parallel algorithms |
| C++20 | `contains`, `std::erase`/`std::erase_if`, `std::span`, `std::to_array`, `starts_with`/`ends_with` for strings, `constexpr std::vector`/`std::string` |
| C++23 | `std::mdspan`, multidimensional `operator[]`, `std::flat_map`/`flat_set`, ranges constructors (`from_range`) |

Containers changed less than the language around them; most additions remove
boilerplate (`contains`, `erase_if`) or a classic mistake (erase-remove,
`operator[]` overwriting).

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
- **C++23 lesson 4** needs `std::mdspan`: libc++ 17+ (Clang, macOS), a recent
  Visual Studio with the "Preview - Latest Working Draft" standard, or
  GCC 15+.
