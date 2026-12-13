// =============================================================================
// Tutorial.h  --  console colours, exercise checks and lesson results
// =============================================================================
// You don't need to edit this file. The lessons use it to report:
//   green  PASS   an exercise is solved
//   red    TODO   an exercise is not solved yet (with what was expected)
//   yellow        hints and notes
//
// Must compile as C++11, so it only uses C++11 features.
// =============================================================================
#pragma once

#include <cmath>
#include <iostream>
#include <string>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

// Which standard is the compiler using? (MSVC and clang-cl report it in
// _MSVC_LANG; __cplusplus stays at 199711L there unless /Zc:__cplusplus.)
#if defined(_MSVC_LANG)
#define TUTORIAL_CPLUSPLUS _MSVC_LANG
#else
#define TUTORIAL_CPLUSPLUS __cplusplus
#endif

#if TUTORIAL_CPLUSPLUS > 202302L
#define TUTORIAL_COMPILER_STD 26
#elif TUTORIAL_CPLUSPLUS > 202002L
#define TUTORIAL_COMPILER_STD 23
#elif TUTORIAL_CPLUSPLUS > 201703L
#define TUTORIAL_COMPILER_STD 20
#elif TUTORIAL_CPLUSPLUS > 201402L
#define TUTORIAL_COMPILER_STD 17
#elif TUTORIAL_CPLUSPLUS > 201103L
#define TUTORIAL_COMPILER_STD 14
#else
#define TUTORIAL_COMPILER_STD 11
#endif

namespace tut {

// ---- colours -----------------------------------------------------------------
const char* const RED = "\x1b[31m";
const char* const GREEN = "\x1b[32m";
const char* const YELLOW = "\x1b[33m";
const char* const CYAN = "\x1b[36m";
const char* const BOLD = "\x1b[1m";
const char* const RESET = "\x1b[0m";

// The Windows console understands colour codes once this mode is switched on.
inline void enable_colours()
{
#if defined(_WIN32)
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (out != INVALID_HANDLE_VALUE && GetConsoleMode(out, &mode))
        SetConsoleMode(out, mode | 0x0004 /* ENABLE_VIRTUAL_TERMINAL_PROCESSING */);
#endif
}

// ---- lesson bookkeeping ------------------------------------------------------
inline int& failures()   // exercises in this lesson that are not solved yet
{
    static int n = 0;
    return n;
}

inline bool& current_exercise_failed()
{
    static bool failed = false;
    return failed;
}

inline void lesson_start(int number, int std_, const char* title)
{
    failures() = 0;
    std::cout << '\n'
              << BOLD << CYAN << "=================================================================\n"
              << " LESSON " << number << "  [C++" << std_ << "]  " << title << '\n'
              << "=================================================================" << RESET << '\n';
}

inline void exercise(const char* id, const char* title)
{
    current_exercise_failed() = false;
    std::cout << '\n' << BOLD << "Exercise " << id << "  " << title << RESET << '\n';
}

inline void note(const std::string& text) { std::cout << "  " << text << '\n'; }

inline void hint(const std::string& text) { std::cout << "  " << YELLOW << "Hint: " << text << RESET << '\n'; }

// A "fix the compile error" exercise: if the program runs, it was fixed.
inline void fixed(const std::string& what) { std::cout << "  " << GREEN << "PASS  " << RESET << what << '\n'; }

// ---- checks for "complete the code" exercises --------------------------------
inline void pass(const std::string& label, const std::string& value)
{
    std::cout << "  " << GREEN << "PASS  " << RESET << label << " = " << value << '\n';
}

inline void fail(const std::string& label, const std::string& got, const std::string& expected)
{
    if (!current_exercise_failed()) {   // count each exercise once, however many checks fail
        current_exercise_failed() = true;
        ++failures();
    }
    std::cout << "  " << RED << "TODO  " << label << " = " << got << ", expected " << expected << RESET << '\n';
}

inline std::string str(const std::string& s) { return "\"" + s + "\""; }
inline std::string str(const char* s) { return s ? str(std::string(s)) : std::string("nullptr"); }
inline std::string str(int v) { return std::to_string(v); }
inline std::string str(long long v) { return std::to_string(v); }
inline std::string str(unsigned long long v) { return std::to_string(v); }
inline std::string str(double v)
{
    std::string s = std::to_string(v);   // 6 decimals
    while (s.size() > 1 && s.back() == '0' && s[s.size() - 2] != '.')
        s.pop_back();
    return s;
}
inline std::string str(bool v) { return v ? "true" : "false"; }

inline bool check(const std::string& label, int got, int expected)
{
    if (got == expected) {
        pass(label, str(got));
        return true;
    }
    fail(label, str(got), str(expected));
    return false;
}

inline bool check(const std::string& label, const char* got, const char* expected)
{
    if (got && std::string(got) == expected) {
        pass(label, str(got));
        return true;
    }
    fail(label, str(got), str(expected));
    return false;
}

inline bool check(const std::string& label, const std::string& got, const char* expected)
{
    return check(label, got.c_str(), expected);
}

// Floating point: equal within a tolerance.
inline bool check_near(const std::string& label, double got, double expected, double tolerance = 1e-6)
{
    if (std::fabs(got - expected) <= tolerance) {
        pass(label, str(got));
        return true;
    }
    fail(label, str(got), str(expected));
    return false;
}

// A lesson the compiler can't build: its C++ standard is too old, or it lacks
// a feature the lesson needs.
inline bool unavailable(int number, int std_, const char* title, const std::string& why)
{
    std::cout << '\n'
              << BOLD << CYAN << "=================================================================\n"
              << " LESSON " << number << "  [C++" << std_ << "]  " << title << '\n'
              << "=================================================================" << RESET << '\n'
              << "  " << YELLOW << "Not available with this compiler: " << why << RESET << '\n';
    return false;
}

// Prints the lesson result. Returns true when every check passed.
inline bool lesson_end(int number, int lastLesson)
{
    std::cout << '\n';
    if (failures() == 0) {
        std::cout << BOLD << GREEN << "*** Lesson " << number << " complete! ***" << RESET << '\n';
        if (number < lastLesson)
            std::cout << "Next: set  #define LESSON " << number + 1 << "  in CurrentLesson.h and build again.\n";
        else
            std::cout << "That was the last lesson so far - more are coming.\n";
        return true;
    }
    std::cout << BOLD << RED << "Lesson " << number << ": " << failures()
              << (failures() == 1 ? " exercise" : " exercises") << " still to do (the red TODO lines above)."
              << RESET << '\n';
    return false;
}

} // namespace tut
