# Lesson 9 [C++20]: `std::is_constant_evaluated()`

> Try the exercises in `lessons/L09_Cpp20_IsConstantEvaluated.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

`std::is_constant_evaluated()` (in `<type_traits>`) returns

- `true` while the compiler evaluates the function (compile time),
- `false` while the program runs it.

It lets one `constexpr` function have two paths: a portable one for compile
time, and a faster or richer one for runtime (CPU intrinsics, logging,
caches, `std::memcpy` ...).

Whether a call is "constant evaluated" depends on **where it is used**, not
on its arguments:

```cpp
constexpr int a = f();     // compile time
static_assert(f() == 1);   // compile time
int b = f();               // runtime (even though f() takes no arguments)
```

### Pitfall: `if constexpr (std::is_constant_evaluated())`

Don't. The condition of `if constexpr` is **always** evaluated at compile time,
so it is always `true`, and the runtime branch is thrown away. Clang and GCC
warn about it. Use a plain `if`, or `if consteval` in C++23 (lesson 11).

## Exercise 9.1: which path?

`where()` should report whether the compiler or the running program is
executing it. The test calls it once to initialise a `constexpr` variable and
once for an ordinary one.

**What you see:** red `TODO` lines, e.g.
`constexpr auto w = where() = "?", expected "compile time"`.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr const char* where()
{
    return std::is_constant_evaluated() ? "compile time" : "runtime";
}
```

</details>

## Exercise 9.2: runtime-only side effects

`add()` must keep working in a `static_assert`, and also count its runtime
calls in a global variable. A global can't be changed at compile time, so the
counting may only happen at runtime.

**What you see:** red `TODO` lines, e.g.
`runtime_calls after 2 runtime calls = 0, expected 2`.

**Why it can't just do `++runtime_calls`:** changing a global variable is not
allowed during constant evaluation. The `static_assert(add(2, 3) == 5)` would
stop compiling.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr int add(int a, int b)
{
    if (!std::is_constant_evaluated())
        ++runtime_calls;
    return a + b;
}
```

The compiler only evaluates the branch that runs, so the `++` is never
attempted at compile time.

</details>

## Takeaways

- `std::is_constant_evaluated()` tells a `constexpr` function which path it is
  on.
- Use it with a plain `if`, never `if constexpr`.
- Runtime-only work (globals, I/O, intrinsics) goes in the `false` branch.
