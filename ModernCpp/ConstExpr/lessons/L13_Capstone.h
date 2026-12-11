// =============================================================================
// LESSON 13 [C++17]  capstone: lookup tables built by the compiler
// =============================================================================
// Programs often need fixed tables: frequencies, prime numbers, names. With
// constexpr the compiler builds them while compiling, so the running program
// gets them ready-made - no start-up time, and static_assert can check them.
//
// Three small, independent tables. Each uses what earlier lessons taught:
// constexpr variables (1), constexpr functions (2), loops (4), std::array and
// immediately invoked lambdas (6).
//
//   13.1  Music        the frequencies of the 88 piano keys
//   13.2  Mathematics  the prime numbers below 100
//   13.3  Tennis       the names of the points in a game
//
// YOUR TASKS: complete all three.
//
// Explanations and solutions: docs/Lesson13_Capstone.md
// =============================================================================
#pragma once

#include <array>
#include <cstddef>

#include "../Tutorial.h"

namespace l13 {

// -----------------------------------------------------------------------------
// EXERCISE 13.1  [complete the code]  Music: piano key frequencies
// -----------------------------------------------------------------------------
// Key 1 (A0) sounds at 27.5 Hz. Each next key is one semitone higher: its
// frequency is the previous key's multiplied by kSemitone. Fill all 88 keys.
constexpr double kSemitone = 1.0594630943592953;   // the 12th root of 2

constexpr std::array<double, 88> kKeys = [] {
    std::array<double, 88> keys{};
    // TODO: keys[0] = 27.5; then each key = previous key * kSemitone
    return keys;
}();

// -----------------------------------------------------------------------------
// EXERCISE 13.2  [complete the code]  Mathematics: primes below 100
// -----------------------------------------------------------------------------
// Sieve of Eratosthenes: start with every number from 2 marked prime. For
// each number that is still marked, un-mark all its multiples. What stays
// marked is prime.
constexpr std::array<bool, 100> kIsPrime = [] {
    std::array<bool, 100> prime{};   // all false
    // TODO: mark 2..99 true, then for each prime i, set prime[2i], prime[3i] ... to false
    return prime;
}();

constexpr int count_primes()
{
    int n = 0;
    for (bool p : kIsPrime)
        n += p ? 1 : 0;
    return n;
}

// -----------------------------------------------------------------------------
// EXERCISE 13.3  [complete the code]  Tennis: calling the points
// -----------------------------------------------------------------------------
// In a game of tennis, a player's points are called:
//     0 -> "love"   1 -> "15"   2 -> "30"   3 -> "40"   4 -> "game"
// Return the call with a switch statement (allowed since C++14).
constexpr const char* point_name(int points)
{
    return "?";   // TODO
}

constexpr int kPrimeCount = count_primes();
constexpr const char* kThirty = point_name(2);

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(13, 17, "capstone: compile-time lookup tables");

    tut::exercise("13.1", "Music: piano key frequencies");
    bool ok = tut::check_near("key 1  (A0) Hz", kKeys[0], 27.5);
    ok = tut::check_near("key 40 (C4, middle C) Hz", kKeys[39], 261.625565, 1e-5) && ok;
    ok = tut::check_near("key 49 (A4) Hz", kKeys[48], 440.0, 1e-6) && ok;
    ok = tut::check_near("key 88 (C8) Hz", kKeys[87], 4186.009045, 1e-5) && ok;
    if (!ok)
        tut::hint("for (std::size_t i = 1; i < keys.size(); ++i) keys[i] = keys[i - 1] * kSemitone;");

    tut::exercise("13.2", "Mathematics: primes below 100");
    ok = tut::check("number of primes below 100", kPrimeCount, 25);
    ok = tut::check("kIsPrime[97]", kIsPrime[97] ? "prime" : "not prime", "prime") && ok;
    ok = tut::check("kIsPrime[91] (7 x 13)", kIsPrime[91] ? "prime" : "not prime", "not prime") && ok;
    if (!ok)
        tut::hint("two loops: an outer one over i, an inner one over j = 2*i, 3*i ... below 100");

    tut::exercise("13.3", "Tennis: calling the points");
    ok = tut::check("constexpr kThirty = point_name(2)", kThirty, "30");
    const char* expected[] = {"love", "15", "30", "40", "game"};
    for (int p = 0; p <= 4; ++p)
        ok = tut::check("point_name(" + tut::str(p) + ")", point_name(p), expected[p]) && ok;
    if (!ok)
        tut::hint("switch (points) { case 0: return \"love\"; ... }");

    return tut::lesson_end(13, lastLesson);
}

} // namespace l13
