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
| [Concepts](ModernCpp/Concepts/README.md) | SFINAE and `enable_if`, concepts, requires clauses and expressions, subsumption | 4 + capstone (a generic shape library) | C++11 – C++20 |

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
| `clang-cpp11` … `clang-cpp23` | macOS, Linux, WSL: clang++ + Ninja | C++11 – C++23 |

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

Tested on macOS 15 (Apple silicon), 2026-12-18: all eight projects pass the
lesson tests at C++11 – C++23 with Apple Clang 17 (Xcode 26.2) and with
Homebrew's Clang 23.1, and build in Xcode (see below).

1. Install a compiler. Either one works:
   - **Apple Clang** (`/usr/bin/clang++`): comes with Xcode or the Command Line
     Tools (`xcode-select --install`).
   - **Homebrew Clang** (`brew install llvm`): newer. It is the only one of the
     two with deducing `this` (Lambdas lesson 6, MoveSemantics lesson 9).
2. Install CMake and Ninja. The presets use Ninja, and CMake stops with
   "unable to find a build program corresponding to Ninja" without it:

   ```
   brew install cmake ninja
   ```
3. Build with a `clang-cpp*` preset, as in the commands above.

The presets call `clang++`, which is Apple Clang unless Homebrew's LLVM comes
first on your `PATH`. To use Homebrew Clang, add this to `~/.zshrc`, then
delete the project's `build/` folder so CMake picks up the new compiler:

```
export PATH="/opt/homebrew/opt/llvm/bin:$PATH"
```

Lessons that show "Not available" on macOS:

| Lesson | Apple Clang 17 | Homebrew Clang 23 |
|---|---|---|
| Lambdas 6 (deducing `this`) | Not available | runs |
| MoveSemantics 9 (`std::move_only_function`, deducing `this`) | Not available | runs; the `move_only_function` exercise shows "Not available" (libc++ doesn't have it yet) |

**VS Code on macOS:** install the **CMake Tools**, **clangd** and **CodeLLDB**
extensions. Open a project folder, pick a `clang-cpp*` preset (C++23 runs the
most lessons), build with the CMake panel or F7, and debug with CodeLLDB.
Program output uses ANSI colours, so run it in the integrated terminal rather
than the Debug Console.

### Xcode (macOS)

`ModernCpp/ModernCpp.xcworkspace` is the Xcode counterpart of the Visual
Studio solution: one Xcode project per tutorial (`<Project>/<Project>.xcodeproj`),
each with a shared scheme of the same name.

1. Open `ModernCpp/ModernCpp.xcworkspace` in Xcode (tested with Xcode 26.2).
2. Choose a project's scheme in the toolbar (e.g. **ConstExpr**), with
   **My Mac** as the destination.
3. Edit `CurrentLesson.h`, then **Product > Run** (Cmd+R). Compile errors
   appear in the Issue navigator (Cmd+5) and inline in the editor.

| Configuration | Standard | Notes |
|---|---|---|
| Debug (used by Run) | C++23 | runs every lesson Apple Clang supports |
| Release | C++20 | the C++23 lessons show "Not available" |

To build at another standard, change **Build Settings > Apple Clang -
Language - C++ > C++ Language Dialect** in the project. Both configurations
use `-Wall`, libc++, and macOS 13 or later.

Xcode always uses Apple Clang, so Lambdas lesson 6 and MoveSemantics lesson 9
show "Not available" (see the table above). Xcode's console doesn't show colours: the lines start with
codes such as `[32m`. For colours, run the program in Terminal: the built
program is in **Product > Show Build Folder in Finder**, under
`Products/Debug/`.

The Xcode projects are generated from the project folders. After adding or
renaming a lesson, regenerate them from the `ModernCpp` folder:

```
python3 tools/make_xcode.py
```

### Compiler versions for the newest lessons

| Lessons | Needs |
|---|---|
| C++20 lessons | Clang 16+, GCC 12+, or Visual Studio 2022+ |
| ConstExpr 11–12, MoveSemantics 9, Lambdas 6 (C++23) | Clang 18+ or GCC 14+ (`-std=c++2b`), or Visual Studio with `/std:c++latest`. On macOS, both need Homebrew Clang, and MoveSemantics 9's `std::move_only_function` exercise isn't available yet (libc++ lacks it) |
| SmartPointers 6 (`std::out_ptr`) | GCC 14+ (or Clang with GCC 14's library), libc++ on macOS (Apple Clang 17 and Homebrew Clang 23 both have it), or Visual Studio with `/std:c++latest`; not libc++ 18 |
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
  ModernCpp.xcworkspace     Xcode workspace (macOS)
  CLAUDE.md                 conventions for reviewing and extending the tutorials with Claude
  ConstExpr/                constexpr tutorial        (each project: see its README)
  MoveSemantics/            move semantics tutorial
  SmartPointers/            smart pointers tutorial
  Lambdas/                  lambdas tutorial
  Containers/               containers tutorial
  TypeDeduction/            type deduction tutorial
  VocabularyTypes/          vocabulary types tutorial
  ClassDesign/              class design tutorial
  Concepts/                 concepts tutorial
  tools/                    lesson test script and its specs, Xcode project generator
```
