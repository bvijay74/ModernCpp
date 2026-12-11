# Lesson 13 [C++17]: capstone, compile-time lookup tables

> Try the exercises in `lessons/L13_Capstone.h` first.
> This page explains the ideas, then gives the solutions, hidden until you
> click **Solution**.

## The idea

Programs often need fixed tables: frequencies, prime numbers, names. With
`constexpr` the compiler builds them while compiling. The running program gets
them ready-made: no start-up cost, and `static_assert` can check them.

The capstone needs C++17 (`constexpr` lambdas, `std::array::operator[]`) and
uses lessons 1, 2, 4 and 6. The three parts are independent.

## 13.1 Music: piano key frequencies

A piano has 88 keys. Key 1 (A0) sounds at 27.5 Hz. Each key is one
**semitone** above the previous one, and 12 semitones make an octave, which
doubles the frequency. So one semitone multiplies the frequency by the 12th
root of 2 ≈ 1.059463. Key 49 is A4 = 440 Hz, the note orchestras tune to.

**Your task:** Fill `kKeys` with the frequencies of all 88 keys inside the
immediately invoked lambda: start at 27.5 Hz and multiply by `kSemitone` for
each next key. The test checks keys 1, 40 (middle C), 49 and 88.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr std::array<double, 88> kKeys = [] {
    std::array<double, 88> keys{};
    keys[0] = 27.5;
    for (std::size_t i = 1; i < keys.size(); ++i)
        keys[i] = keys[i - 1] * kSemitone;
    return keys;
}();
```

Why not `std::pow(2.0, n / 12.0)`? `std::pow` isn't guaranteed to be
`constexpr` before C++26.
Multiplying step by step only needs operations the compiler can evaluate.

</details>

## 13.2 Mathematics: the sieve of Eratosthenes

Mark every number from 2 as prime. Take the next number still marked, and
un-mark all its multiples. Repeat. What stays marked is prime. There are 25
primes below 100.

**Your task:** Fill `kIsPrime` with the sieve, so that `kIsPrime[n]` is `true`
exactly for the primes below 100 - all at compile time. The test counts the
primes and checks 97 and 91 (7 × 13).

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr std::array<bool, 100> kIsPrime = [] {
    std::array<bool, 100> prime{};
    for (std::size_t i = 2; i < prime.size(); ++i)
        prime[i] = true;
    for (std::size_t i = 2; i < prime.size(); ++i)
        if (prime[i])
            for (std::size_t j = 2 * i; j < prime.size(); j += i)
                prime[j] = false;
    return prime;
}();
```

</details>

## 13.3 Tennis: calling the points

A game of tennis counts 0, 1, 2, 3 points as "love", "15", "30", "40", and a
fourth point wins the game (ignoring deuce).

**Your task:** Write `point_name()` with a `switch`, so that it returns the
call for 0 to 4 points.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr const char* point_name(int points)
{
    switch (points) {
    case 0: return "love";
    case 1: return "15";
    case 2: return "30";
    case 3: return "40";
    default: return "game";
    }
}
```

`switch` and several `return`s inside a `constexpr` function need C++14
(lesson 4).

</details>

## Ideas to extend it

- Add a `static_assert` that `kKeys[48]` is within 0.001 of 440.
- Store the note names ("A0", "A#0", ... "C8") in a second table.
- C++20: build the prime list in a `std::vector`, then copy it into a
  `std::array` sized by a first pass (lesson 10).
