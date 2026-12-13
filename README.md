# ModernCpp: learn Modern C++ by fixing and completing code

A set of hands-on tutorials on Modern C++ features, from C++11 to C++23. Each
feature is its own project, and each project is a series of short lessons.
You don't just read about a feature. You fix code that doesn't compile, or
complete code that prints the wrong answer, and the program tells you in
colour when you got it right.

## Projects

| Project | Feature | Lessons | Standards |
|---|---|---|---|
| [ConstExpr](ModernCpp/ConstExpr/README.md) | `constexpr`, `consteval`, `constinit`, `if consteval`, compile-time containers | 12 + capstone (piano frequencies, primes, tennis scores) | C++11 – C++23 |
| [MoveSemantics](ModernCpp/MoveSemantics/README.md) | rvalue references, move operations, `std::move`, perfect forwarding, `move_only_function` | 9 + capstone (audio chain, game inventory, matrices) | C++11 – C++23 |
| [SmartPointers](ModernCpp/SmartPointers/README.md) | `unique_ptr`, custom deleters, `shared_ptr`, `weak_ptr`, shared arrays, `out_ptr` | 6 + capstone (homing missile, loot, sample cache) | C++11 – C++23 |
| [Lambdas](ModernCpp/Lambdas/README.md) | captures, `std::function`, generic and template lambdas, `[*this]`, recursive lambdas | 6 + capstone (integration, scoreboard, playlist) | C++11 – C++23 |
| [Containers](ModernCpp/Containers/README.md) | `std::array`, unordered containers, map insertion, `contains`/`erase_if`, `mdspan` | 4 + capstone (inventory, leaderboard, sparse vectors) | C++11 – C++23 |
| [TypeDeduction](ModernCpp/TypeDeduction/README.md) | `auto`, `decltype`, `decltype(auto)`, structured bindings, CTAD, constrained `auto` | 6 + capstone (league points, highest note, generic average) | C++11 – C++20 |
| [VocabularyTypes](ModernCpp/VocabularyTypes/README.md) | `std::optional`, `std::variant`, `std::string_view`, `std::any`, `std::span`, `std::expected` | 5 + capstone (checkout with discounts, game events, chord notes) | C++17 – C++23 |
| [ClassDesign](ModernCpp/ClassDesign/README.md) | `= default`/`= delete`, `override`/`final`, constructors, `enum class`, `<=>`, designated initialisers | 6 + capstone (points per sport, sorting notes, one currency) | C++11 – C++20 |

Each project's README lists its lessons, links each lesson's concept-and-solutions
document in `docs/`, and summarises how the feature evolved from standard to
standard.

## How a lesson works

1. **Pick a lesson**: open the project's `CurrentLesson.h` and set
   `#define LESSON 1`. Only that lesson is compiled, so you can take lessons in
   order or jump to any one; an unsolved lesson never blocks another.
   `LESSON 0` builds and runs all lessons.
2. **Build.** A lesson may fail to compile on purpose. Read the error, find the
   exercise in `lessons/Lnn_*.h`, and fix it. The comments say what to change.
3. **Run.**

   | Colour | Meaning |
   |---|---|
   | green `PASS` | exercise solved |
   | red `TODO` | not yet: your value and the expected one |
   | yellow `Hint` | a nudge for a red exercise |
   | yellow "Not available" | your compiler or standard is too old for this lesson |

   When all exercises are green the program prints **Lesson N complete!** and
   tells you which lesson to set next.
4. **Read** `docs/LessonNN_*.md` for the concept, the error messages and the
   solutions, ideally after trying the exercises.

## Build

### Visual Studio 2026 (Windows)

Requires the **Desktop development with C++** workload and **C++ Clang tools
for Windows** (for LLVM clang-cl).

1. Open `ModernCpp/ModernCpp.slnx`.
2. Right-click the project you want (e.g. ConstExpr) >
   **Set as Startup Project**.
3. Set the C++ standard for the lessons you are doing: Project > Properties >
   C/C++ > Language > **C++ Language Standard**.
   - C++20 covers most lessons.
   - The C++23 lessons need **Preview - Features from the Latest C++ Working
     Draft** (`/std:c++latest`).
   - Visual Studio has no C++11 option, so the C++11 lessons build as C++14.
     They are written the C++11 way all the same.
4. Optional: Properties > General > **Platform Toolset** > LLVM (clang-cl) to
   get Clang's error messages, which the lesson docs quote.
5. Edit `CurrentLesson.h`, then **Build** (Ctrl+Shift+B) and **Start Without
   Debugging** (Ctrl+F5). Compile errors appear in the Error List.

### CMake: VS Code, the command line, Linux / WSL

Each project has a `CMakeLists.txt` and `CMakePresets.json`. The presets pick
the compiler and the standard:

| Preset | Where | Standard |
|---|---|---|
| `windows-clang-cpp14` … `windows-clang-cpp23` | Windows, clang-cl + Ninja | C++14 – C++23 |
| `clang-cpp11` … `clang-cpp23` | Linux / WSL, clang++ + Ninja | C++11 – C++23 |

Command line (from a project folder, e.g. `ModernCpp/ConstExpr`):

```
cmake --preset clang-cpp20
cmake --build --preset clang-cpp20
./build/clang-cpp20/ConstExpr
```

On Windows, run these from a **Developer PowerShell for VS** so that clang-cl and
Ninja are found, and use a `windows-clang-*` preset.

**VS Code:** install the **C/C++** and **CMake Tools** extensions, open a
project folder (e.g. `ConstExpr`), choose a configure preset in the CMake side
panel, then use its **Build** and **Launch** buttons. Prefer the presets over
VS Code's default "build active file" task (Ctrl+Shift+B): that task passes no
`-std=` flag, so clang++ builds at its default (gnu++17) and every C++20/C++23
lesson prints "Not available". To use it anyway, add `-std=c++23` to its `args`
in `.vscode/tasks.json`. `.vscode/` folders hold personal settings and are
not part of the repository.

Without the presets, any C++ compiler works directly:

```
clang++ -std=c++20 -Wall ConstExpr.cpp -o ConstExpr && ./ConstExpr
```

### macOS

Not tested yet. The section will be completed after a test on macOS.

### Compiler versions for the newest lessons

| Lessons | Needs |
|---|---|
| C++20 lessons | Clang 16+, GCC 12+, or Visual Studio 2022+ |
| ConstExpr 11–12, MoveSemantics 9, Lambdas 6 (C++23) | Clang 18+ or GCC 14+ (`-std=c++2b`), or Visual Studio with `/std:c++latest` |
| SmartPointers 6 (`std::out_ptr`) | GCC 14+ (or Clang with GCC 14's library), or Visual Studio with `/std:c++latest`; not yet in libc++ (macOS) |
| Containers 4 (`std::mdspan`) | libc++ 17+ (Clang, macOS), GCC 15+, or Visual Studio 2022 17.9+ with `/std:c++latest` |
| VocabularyTypes 5 (`std::expected`) | GCC 13+, Clang with libc++ 17+ (macOS), or Visual Studio with `/std:c++latest`; not Clang 18 with GCC's library |

A lesson your compiler can't build shows "Not available" instead of failing.

## Testing the lessons

`ModernCpp/tools/check_lessons.py` builds every lesson with clang++ and g++ in every
standard, in three states (as shipped, with only the compile errors fixed, and
fully solved), and checks that each behaves as intended. Python 3.8+ is
required, on Linux, macOS or WSL. Run it from the `ModernCpp` folder:

```
python3 tools/check_lessons.py ConstExpr
python3 tools/check_lessons.py MoveSemantics --compilers clang++ --std 17 20
python3 tools/check_lessons.py Containers --compilers "clang++ -stdlib=libc++"
python3 tools/check_lessons.py --help
```

The fixes and solutions it applies are in `tools/specs/`. They work on a
temporary copy, so your lesson files are never changed. Since they contain the
solutions, try the exercises first.

## Repository layout

```
README.md                   this file
ModernCpp/
  ModernCpp.slnx            Visual Studio solution
  CLAUDE.md                 conventions for reviewing and extending the tutorials with Claude
  ConstExpr/                constexpr tutorial        (each project: see its README)
  MoveSemantics/            move semantics tutorial
  SmartPointers/            smart pointers tutorial
  Lambdas/                  lambdas tutorial
  Containers/               containers tutorial
  TypeDeduction/            type deduction tutorial
  VocabularyTypes/          vocabulary types tutorial
  ClassDesign/              class design tutorial
  tools/                    lesson test script and its specs
```
