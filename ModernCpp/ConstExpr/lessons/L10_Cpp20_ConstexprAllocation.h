// =============================================================================
// LESSON 10 [C++20]  std::vector and std::string at compile time
// =============================================================================
// C++20 allows memory allocation during constant evaluation: new/delete, and
// so std::vector and std::string, work inside constexpr functions. Most of
// <algorithm> and <numeric> is constexpr too.
//
// THE RULE: memory allocated at compile time must be freed before the
// compile-time evaluation ends. It can never survive into the running
// program. So a constexpr function may build a vector, use it, and return a
// number (its size, a sum ...) - but a constexpr VARIABLE can't be a vector.
//
// Library support: MSVC 2019 16.10+, libstdc++ (GCC) 12+, libc++ 15+.
//
// YOUR TASKS
//   10.1       fix the compile error
//   10.2, 10.3 complete the code
//
// Explanations and solutions: docs/Lesson10_ConstexprAllocation.md
// =============================================================================
#pragma once

#include <string>
#include <vector>

#include "../Tutorial.h"

#if defined(__cpp_lib_constexpr_vector) && __cpp_lib_constexpr_vector >= 201907L && \
    defined(__cpp_lib_constexpr_string) && __cpp_lib_constexpr_string >= 201907L
#define L10_AVAILABLE 1
#else
#define L10_AVAILABLE 0
#endif

namespace l10 {

#if L10_AVAILABLE

constexpr std::vector<int> first_primes() { return {2, 3, 5, 7, 11}; }

// -----------------------------------------------------------------------------
// EXERCISE 10.1  [fix the compile error]
// -----------------------------------------------------------------------------
// The program only needs to know HOW MANY primes first_primes() returns, but
// kPrimes tries to keep the whole vector after compilation. Fix it so that
// kPrimeCount is computed without keeping a vector around.
constexpr std::vector<int> kPrimes = first_primes();
constexpr std::size_t kPrimeCount = kPrimes.size();

// -----------------------------------------------------------------------------
// EXERCISE 10.2  [complete the code]
// -----------------------------------------------------------------------------
// Return the sum 1 + 2 + ... + n by first storing the numbers in the vector,
// then adding them up.
constexpr int sum_via_vector(int n)
{
    std::vector<int> numbers;
    // TODO: push_back 1..n, then add up the elements
    return static_cast<int>(numbers.size()) + n * 0;
}

// -----------------------------------------------------------------------------
// EXERCISE 10.3  [complete the code]
// -----------------------------------------------------------------------------
// Build "C++" + "20" in a std::string at compile time and return its length.
constexpr std::size_t joined_length()
{
    std::string text = "C++";
    // TODO: append "20"
    return text.size();
}

constexpr int kSum = sum_via_vector(10);
constexpr std::size_t kLength = joined_length();

#endif

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
#if L10_AVAILABLE
    tut::lesson_start(10, 20, "std::vector and std::string at compile time");

    tut::exercise("10.1", "fix the compile error");
    tut::fixed("first_primes() has " + tut::str(int(kPrimeCount)) + " elements, counted by the compiler");

    tut::exercise("10.2", "complete the code");
    bool ok = tut::check("sum_via_vector(10)", kSum, 55);
    ok = tut::check("sum_via_vector(4)", sum_via_vector(4), 10) && ok;
    if (!ok)
        tut::hint("for (int i = 1; i <= n; ++i) numbers.push_back(i); then loop to add them");

    tut::exercise("10.3", "complete the code");
    if (!tut::check("joined_length()", int(kLength), 5))
        tut::hint("text += \"20\";");

    return tut::lesson_end(10, lastLesson);
#else
    (void)lastLesson;
    return tut::unavailable(10, 20, "std::vector and std::string at compile time",
                            "the standard library has no constexpr std::vector/std::string");
#endif
}

} // namespace l10
