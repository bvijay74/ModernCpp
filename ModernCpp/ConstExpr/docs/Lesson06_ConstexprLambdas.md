# Lesson 6 [C++17]: `constexpr` lambdas, `std::array`, `std::string_view`

> Try the exercises in `lessons/L06_Cpp17_ConstexprLambdas.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

Since C++17 a lambda is `constexpr` automatically whenever its body allows it.
You can also write `[](int x) constexpr { ... }` to make the compiler check it.

A common pattern is an **immediately invoked lambda** that builds a table once,
at compile time:

```cpp
constexpr auto kTable = [] {
    std::array<int, 4> a{};
    for (std::size_t i = 0; i < a.size(); ++i)
        a[i] = static_cast<int>(i) * 10;
    return a;
}();   // <- the () calls it straight away
```

C++17 also made more of the standard library `constexpr`, including the
non-const `std::array::operator[]` and all of `std::string_view`. So text can be
processed at compile time too.

## Exercise 6.1: a lambda calling an ordinary function

The lambda `triple` is used in a `static_assert`. A lambda can only run at
compile time if everything it calls can too.

**What you see:**

```
error: static assertion expression is not an integral constant expression
note: non-constexpr function 'times_three' cannot be used in a constant expression
note: in call to 'triple.operator()(5)'
```

**Why:** the lambda would be `constexpr`, but it calls `times_three`, which
isn't. A lambda is just an object with an `operator()`: the same rules as for
functions apply.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr int times_three(int x) { return 3 * x; }
```

</details>

## Exercise 6.2: filling a table in a lambda

Fill a `std::array` with the squares 0, 1, 4, 9, 16 inside an immediately
invoked lambda, so that the compiler builds the table.

**What you see:** red `TODO` lines, e.g. `kSquares[3] = 0, expected 9`.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr std::array<int, 5> kSquares = [] {
    std::array<int, 5> a{};
    for (std::size_t i = 0; i < a.size(); ++i)
        a[i] = static_cast<int>(i * i);
    return a;
}();
```

</details>

## Exercise 6.3: text at compile time

Count the vowels in a `std::string_view` inside a `constexpr` function. The
tests use two words, one of them without any vowels.

**What you see:** red `TODO` lines, e.g. `count_vowels("education") = 0, expected 5`.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr std::size_t count_vowels(std::string_view text)
{
    std::size_t count = 0;
    for (char c : text)
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u')
            ++count;
    return count;
}
```

</details>

## Takeaways

- Lambdas are implicitly `constexpr` from C++17.
- An immediately invoked lambda is a neat way to build a `constexpr` table.
- `std::array` and `std::string_view` work at compile time.
