# Lesson 2 [C++11]: `constexpr` functions

> Try the exercises in `lessons/L02_Cpp11_ConstexprFunctions.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

A `constexpr` function **can** be run by the compiler. When all its arguments
are compile-time constants, its result is a compile-time constant too. When
the arguments are only known at runtime, it runs as a normal function.

```cpp
constexpr int square(int x) { return x * x; }

static_assert(square(12) == 144, "");   // computed while compiling
int n = read_number();
int s = square(n);                       // computed at runtime - same function
```

`constexpr` on a function means **may** run at compile time, not **must**.
`consteval` (C++20, a later lesson) covers functions that must.

### Everything it calls must be `constexpr`

During compile-time evaluation, the compiler can only run `constexpr`
functions. If a `constexpr` function calls an ordinary one, the call fails as
soon as the compiler actually tries to evaluate it.

### The C++11 body rule: one `return` statement

In C++11 the body of a `constexpr` function may contain only a single
`return` statement (plus things like `static_assert` and `using`). No local
variables, no loops, no `if` or `switch`. So:

| You want | C++11 `constexpr` way |
|---|---|
| a branch (`if`) | the conditional operator `cond ? a : b` |
| a loop | recursion: the function calls itself |

C++14 relaxed this: loops, `if` and local variables are allowed (lesson 4).
Visual Studio has no C++11 mode, so it accepts a loop here; build with
`-std=c++11` (GCC or Clang) to see the C++11 rule enforced.

## Exercise 2.1: an ordinary function in `static_assert`

`square()` is an ordinary function, but a `static_assert` calls it. Change the
function so that the compiler may call it while compiling.

**What you see:**

```
error: static assertion expression is not an integral constant expression
note: non-constexpr function 'square' cannot be used in a constant expression
```

**Why:** the compiler has to call `square(12)` while compiling, and it may
only call `constexpr` functions.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr int square(int x) { return x * x; }
```

The program then also calls `square(seven)` at runtime, with a value the
compiler can't see: the same function works both ways.

</details>

## Exercise 2.2: a `constexpr` function calling an ordinary one

`quadruple()` is already `constexpr`, but the build still fails when it is
used at compile time. Look at what it calls.

**What you see:**

```
error: constexpr variable 'sixteen' must be initialized by a constant expression
note: non-constexpr function 'twice' cannot be used in a constant expression
note: in call to 'quadruple(4)'
```

**Why:** `quadruple` is `constexpr`, but it calls `twice`, which isn't. The
"in call to" note shows the chain the compiler followed.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr int twice(int x) { return 2 * x; }
```

</details>

## Exercise 2.3: a branch with `?:`

Write `absolute()` as a single `return` statement, as C++11 requires for
`constexpr` functions. The compiler computes the result and the program prints
it.

**What you see:** red `TODO` lines, e.g. `absolute(-5) = -5, expected 5`.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr int absolute(int x)
{
    return x < 0 ? -x : x;
}
```

</details>

## Exercise 2.4: a loop with recursion

Write `factorial()` without a loop: a C++11 `constexpr` function can't contain
one. The function may call itself.

**What you see:** red `TODO` lines, e.g. `factorial(5) = 5, expected 120`.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr int factorial(int n)
{
    return n <= 1 ? 1 : n * factorial(n - 1);
}
```

`factorial(5)` becomes `5 * factorial(4)`, then `5 * 4 * factorial(3)`, and so
on until `factorial(1)` returns 1. The compiler does all of this while
building, because `fact5` is a `constexpr` variable.

</details>

## Takeaways

- A `constexpr` function runs at compile time when it can, and at runtime
  otherwise.
- Everything it calls during compile-time evaluation must be `constexpr`.
- C++11: one `return` statement, so `?:` for branches and recursion for loops.
