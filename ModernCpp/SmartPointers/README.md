# SmartPointers: learn smart pointers by fixing and completing code

A hands-on tutorial on smart pointers, from C++11 to C++23. You don't read about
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
| 1 | C++11 | `std::unique_ptr`: one owner, arrays | [docs/Lesson01_UniquePtr.md](docs/Lesson01_UniquePtr.md) |
| 2 | C++11 | custom deleters for files, connections and C handles | [docs/Lesson02_CustomDeleters.md](docs/Lesson02_CustomDeleters.md) |
| 3 | C++11 | `std::shared_ptr`: shared ownership, `make_shared`, `use_count` | [docs/Lesson03_SharedPtr.md](docs/Lesson03_SharedPtr.md) |
| 4 | C++11 | `std::weak_ptr`, breaking cycles, `enable_shared_from_this` | [docs/Lesson04_WeakPtr.md](docs/Lesson04_WeakPtr.md) |
| 5 | C++17 | `shared_ptr` to arrays; `make_shared<T[]>` (C++20) | [docs/Lesson05_SharedArrays.md](docs/Lesson05_SharedArrays.md) |
| 6 | C++23 | `std::out_ptr` and `std::inout_ptr` for C APIs | [docs/Lesson06_OutPtr.md](docs/Lesson06_OutPtr.md) |
| 7 | C++14 | **Capstone:** who owns what - a homing missile, loot, a sample cache | [docs/Lesson07_Capstone.md](docs/Lesson07_Capstone.md) |

A lesson that needs a newer standard than the one you build with prints
"Not available" in yellow instead of failing. Lessons 5 and 6 also check that
your standard library supports the feature.

Many exercises use `tut::Alive` (in `Alive.h`), a small type that counts how
many of its objects exist, so the program can tell you whether your code
destroyed or leaked an object.

## How smart pointers evolved

| Standard | What changed |
|---|---|
| C++98 | `std::auto_ptr`: a "moving copy" that surprised everyone; deprecated in C++11, removed in C++17 |
| C++11 | `std::unique_ptr` (move-only), `std::shared_ptr`, `std::weak_ptr`, `std::make_shared`, custom deleters, `enable_shared_from_this` |
| C++14 | `std::make_unique` |
| C++17 | `shared_ptr<T[]>` with `operator[]`; `weak_from_this()`; `shared_from_this()` throws `bad_weak_ptr` when misused |
| C++20 | `std::make_shared<T[]>`; `std::atomic<std::shared_ptr<T>>`; `make_unique_for_overwrite` |
| C++23 | `std::out_ptr` / `std::inout_ptr`; `constexpr std::unique_ptr` |

The direction: ownership should be visible in the types. A raw `new` and
`delete` in application code is now rare - `make_unique` and `make_shared`
create the object and its owner in one step.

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
- **C++23 lesson 6** needs `std::out_ptr`: GCC 14+ (or Clang with GCC 14's
  library) or a recent Visual Studio with the "Preview - Latest Working Draft"
  standard, or the libc++ of Apple Clang 17 / Homebrew Clang 23 on macOS.
  libc++ 18 doesn't have it yet.
