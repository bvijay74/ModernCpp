# Lesson 10 [C++20]: `std::vector` and `std::string` at compile time

> Try the exercises in `lessons/L10_Cpp20_ConstexprAllocation.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

C++20 allows dynamic memory allocation during constant evaluation: `new`,
`delete`, `std::allocator`, and so `std::vector` and `std::string`. Virtual
functions, `try` blocks and most of `<algorithm>` became `constexpr` too.

**The rule: "transient allocation".** Memory allocated at compile time must be
freed before that compile-time evaluation ends. It can't survive into the
running program. So:

```cpp
constexpr std::size_t n = make_vector().size();   // OK: vector freed after .size()
constexpr std::vector<int> v = make_vector();     // error: memory would leak out
```

To keep the *contents*, copy them into a `std::array` whose size you computed
first (two steps, or a helper that does both).

Library support: MSVC 2019 16.10+, libstdc++ (GCC) 12+, libc++ 15+. The lesson
checks `__cpp_lib_constexpr_vector` and `__cpp_lib_constexpr_string` and shows
"Not available" if the library lacks them.

## Exercise 10.1: a vector that outlives compile time

`kPrimes` tries to keep a `std::vector` built at compile time in the running
program. The program only needs the number of primes, not the vector itself.

**What you see:**

```
error: constexpr variable 'kPrimes' must be initialized by a constant expression
note: pointer to subobject of heap-allocated object is not a constant expression
note: heap allocation performed here
```

**Why:** `kPrimes` would hold memory allocated by the compiler in the running
program.

<details>
<summary><b>Solution</b></summary>

Only keep the number. Delete `kPrimes` and write:

```cpp
constexpr std::size_t kPrimeCount = first_primes().size();
```

</details>

## Exercise 10.2: a vector inside a `constexpr` function

Store the numbers 1 to n in a `std::vector` inside a `constexpr` function,
then add them up. The vector is created and destroyed during compilation.

**What you see:** red `TODO` lines, e.g. `sum_via_vector(10) = 0, expected 55`.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr int sum_via_vector(int n)
{
    std::vector<int> numbers;
    for (int i = 1; i <= n; ++i)
        numbers.push_back(i);
    int total = 0;
    for (int x : numbers)
        total += x;
    return total;
}
```

The vector is destroyed at the end of the function, so its memory is freed
before the evaluation ends. (`std::accumulate` from `<numeric>` is also
`constexpr` in C++20.)

</details>

## Exercise 10.3: a string

Append "20" to a `std::string` at compile time and return the length of the
result.

**What you see:** a red `TODO` line `joined_length() = 3, expected 5`.

<details>
<summary><b>Solution</b></summary>

```cpp
text += "20";
```

</details>

## Takeaways

- C++20 `constexpr` functions can use `std::vector`, `std::string` and `new`.
- Every compile-time allocation must be freed before the evaluation ends:
  return a value computed from the container, not the container.
