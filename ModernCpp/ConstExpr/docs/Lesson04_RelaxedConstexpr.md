# Lesson 4 [C++14]: relaxed `constexpr` functions

> Try the exercises in `lessons/L04_Cpp14_RelaxedConstexpr.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

C++11 allowed a single `return` statement. C++14 lets `constexpr` functions
look like ordinary code:

- local variables (initialised),
- `for`, `while`, `do`-`while`,
- `if`, `switch` and more than one `return`,
- changing objects created during the evaluation. So a `constexpr` member
  function may now modify its object: it is **no longer implicitly `const`**.

Still not allowed in C++14: `static` locals, `try` blocks, `goto`,
`new`/`delete`, virtual calls. Later standards lift some of these (lessons 10
and 12).

```cpp
constexpr int sum_to(int n)
{
    int total = 0;
    for (int i = 1; i <= n; ++i)
        total += i;
    return total;
}
static_assert(sum_to(100) == 5050, "");
```

## Exercise 4.1: a member function that changes the object

`count_even()` creates a `Counter` and calls `add()` on it while the compiler
evaluates a `static_assert`. C++14 allows changing objects at compile time,
but something in `Counter` is still missing.

**What you see:**

```
error: static assertion expression is not an integral constant expression
note: non-constexpr function 'add' cannot be used in a constant expression
note: in call to 'count_even(10)'
```

**Why:** `count_even` creates a `Counter` during the compile-time evaluation
and calls `add()` on it. Changing that object is fine in C++14, but `add()`
must be `constexpr`.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr void add() { ++count_; }
```

Note there is no `const`: `add()` changes the object. In C++11 this was
impossible, because `constexpr` member functions were implicitly `const` and a
`void` function had no `return` to make it useful.

</details>

## Exercise 4.2: a `for` loop

Add up the numbers 1 to n with a `for` loop and a local variable: code that a
C++11 `constexpr` function couldn't contain.

**What you see:** red `TODO` lines, e.g. `sum_to(100) = 100, expected 5050`.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr int sum_to(int n)
{
    int total = 0;
    for (int i = 1; i <= n; ++i)
        total += i;
    return total;
}
```

</details>

## Exercise 4.3: a `while` loop

Count the decimal digits of `n` with a `while` loop. Remember that 0 has one
digit.

**What you see:** red `TODO` lines, e.g. `count_digits(12345) = 12345, expected 5`.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr int count_digits(int n)
{
    int digits = 1;
    while (n >= 10) {
        n /= 10;
        ++digits;
    }
    return digits;
}
```

Changing the parameter `n` is fine: it is a local copy, created during the
evaluation.

</details>

## Takeaways

- C++14 `constexpr` functions use normal loops, branches and local variables.
  Recursion and `?:` are no longer needed.
- `constexpr` member functions are not implicitly `const` any more, so they can
  modify objects created during the evaluation.
